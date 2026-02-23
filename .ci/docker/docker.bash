#!/bin/bash

if [[ $0 = *docker.bash ]]; then
    PATH_TOOLS_DOCKER_DOCKER_BASH="$( cd "$(dirname "$0")" ; pwd -P)"
else
    PATH_TOOLS_DOCKER_DOCKER_BASH="$( cd "$(dirname "$BASH_SOURCE")" ; pwd -P)"
fi


. ${PATH_TOOLS_DOCKER_DOCKER_BASH}/../util.bash


# ===========================================================================================
# static variables
DOCKER_REPO="hxrepoee-registry.cn-beijing.cr.aliyuncs.com/rhino_kit/os"

HX_ARTIFACTS_CACHE_DIR="${HX_ARTIFACTS_CACHE_DIR:-$(realpath ~)/.gaea}"

DEFAULT_GAEA_DOCKER_VERSION="cmake_0.0.5-ubuntu2004"

CONTAINER_NAME_PREFIX=${GITLAB_GROUP:-"ads"}
SHM_SIZE="2G"

export HOST_ARCH="$(uname -m)"

# ===========================================================================================
# contianer system related variables
DOCKER_USER="${DOCKER_USER:-${USER}}"
CONTIANER_MACHINE_NAME="DOCKER-$(hostname)"
CONTIANER_NET_INTERFACE="host"
CONTAINER_ARCH="${CONTAINER_ARCH:-${HOST_ARCH}}"

DOCKER_RUN_CMD="docker run"


# ===========================================================================================
# arguments
USER_VERSION_OPT=
USE_LOCAL_IMAGE=0
CI_DOCKER=0
AUTO_CREATE=0
USE_GPU_HOST=0

# disable duplicate check by default due to performance reason
DISABLE_DUPLICATE_CHECK=1

# ===========================================================================================
# project related variables
# work dir in container
WORK_DIR=
CURRENT_PROJECT_NAME=
PROJECT_VOLUME=
if is_in_git_repo; then
    WORK_DIR="/project/$(get_project_name)"
    PROJECT_VOLUME="-v $(get_project_root):$WORK_DIR"
    if current_is_worktree; then
        CURRENT_PROJECT_NAME="$(get_project_name)_$(get_worktree_name)"
        logger "mount worktree: $(get_worktree_name)"
        PROJECT_VOLUME="${PROJECT_VOLUME} -v $(get_worktree_root):$(get_worktree_root)"
    else
        CURRENT_PROJECT_NAME="$(get_project_name)"
    fi
else
    # use current directory name as project name
    log_warn "Not in a git repo."
    log_warn "Use current directory name as project name."
    DIR_NAME="$(basename $(pwd))"
    WORK_DIR="/project/${DIR_NAME}"
    CURRENT_PROJECT_NAME=${CONTAINER_NAME:-${DIR_NAME}}
    PROJECT_VOLUME="-v $(pwd):$WORK_DIR"
fi

#===========================================================================================
# functions
# check or determine methods: determine_gpu_use_host, determine_dev_image, check_similar_container_exists

function is_inside_docker() {
    if [ -f /.dockerenv ]; then
        export GAEA_IN_DOCKER=true
        return 0
    else
        export GAEA_IN_DOCKER=false
        return 1
    fi
}


function determine_contianer_name(){
    local _DOCKER_USER="${1:-$DOCKER_USER}"
    local _DOCKER_CONTAINER="${CONTAINER_NAME_PREFIX}_${CURRENT_PROJECT_NAME}_${_DOCKER_USER}"
    echo "${_DOCKER_CONTAINER}"
}

function determine_gpu_use_host() {
    if [[ "${HOST_ARCH}" == "aarch64" ]]; then
        if lsmod | grep -q "^nvgpu"; then
            USE_GPU_HOST=1
        fi
    elif [[ "${HOST_ARCH}" == "x86_64" ]]; then
        if [[ ! -x "$(command -v nvidia-smi)" ]]; then
            log_warn "No nvidia-smi found. CPU will be used"
        elif [[ -z "$(nvidia-smi)" ]]; then
            log_warn "No GPU device found. CPU will be used."
        else
            USE_GPU_HOST=1
        fi
    else
        log_log_error "Unsupported CPU architecture: ${HOST_ARCH}"
        exit 1
    fi

    local nv_docker_doc="https://github.com/NVIDIA/nvidia-docker/blob/master/README.md"
    if [[ "${USE_GPU_HOST}" -eq 1 ]]; then
        if [[ -x "$(which nvidia-container-toolkit)" ]]; then
            local docker_version
            docker_version="$(docker version --format '{{.Server.Version}}')"
            if dpkg --compare-versions "${docker_version}" "ge" "19.03"; then
                DOCKER_RUN_CMD="docker run --gpus all"
            else
                log_warn "Please upgrade to docker-ce 19.03+ to access GPU from container."
                USE_GPU_HOST=0
            fi
        elif [[ -x "$(which nvidia-docker)" ]]; then
            DOCKER_RUN_CMD="nvidia-docker run"
        else
            USE_GPU_HOST=0
            log_warn "Cannot access GPU from within container. Please install latest Docker" \
                "and NVIDIA Container Toolkit as described by: "
            log_warn "  ${nv_docker_doc}"
        fi
    fi
}

# TODO: adjust the strategy of image layers
function determine_dev_image() {
    local TAG="$1"
    # If no custom version specified
    if [[ -z "${TAG}" ]]; then
        local _GAEA_DOCKER_VERSION=${GAEA_DOCKER_VERSION:-$DEFAULT_GAEA_DOCKER_VERSION}
        if [[ "${CONTAINER_ARCH}" == "x86_64" ]]; then
            if [[ -z "$GAEA_DOCKER_LAYER" ]]; then
                GAEA_DOCKER_LAYER="devel"
            fi
        elif [[ "${CONTAINER_ARCH}" == "aarch64" ]]; then
            if [[ -z "$GAEA_DOCKER_LAYER" ]]; then
                GAEA_DOCKER_LAYER="orin-devel"
            fi
            if [[ "${CI_DOCKER}" -gt 0 ]]; then
                GAEA_DOCKER_LAYER="orin-ci-devel"
                

            fi
        else
            log_error "Logic can't reach here! Please report this issue to Gaea@GitLab."
            exit 3
        fi

        TAG="gaea-os-${CONTAINER_ARCH}-${GAEA_DOCKER_LAYER}_${_GAEA_DOCKER_VERSION}"
        DEV_IMAGE="${DOCKER_REPO}:${TAG}"
        
    else
        DEV_IMAGE="${TAG}"
    fi
    log_info "Using Image: ${DEV_IMAGE}"
}

function check_container_exists() {
    # only check running container:
    # CHECK_EXITED_CONTIANER=1 check_similar_container_exists

    local _CONTAINER_NAME="${1}"
    if [ -z "${_CONTAINER_NAME}" ]; then
        log_log_error "need specific a container name to check"
        exit 1
    fi

    local DOCKER_CMD="docker ps"
    if [ -n "$CHECK_EXITED_CONTIANER" ]; then
        DOCKER_CMD="docker ps -a"
    fi

    local check_result=$(${DOCKER_CMD} --format '{{.Names}}' | grep "^$1$" )

    if [ -z "$check_result" ]; then
        return 1
    else
        return 0
    fi
}

function check_similar_container_exists() {
    # only check running container:
    # CHECK_EXITED_CONTIANER=1 check_similar_container_exists

    local DOCKER_CMD="docker ps"

    if [ -n "$CHECK_EXITED_CONTIANER" ]; then
        DOCKER_CMD="docker ps -a"
    fi

    if [ -z "$1" ]; then 
        local check_result=$(${DOCKER_CMD} --format '{{.Names}}' | grep "^${CONTAINER_NAME_PREFIX}")
    else
        local check_result=$(${DOCKER_CMD} --format '{{.Names}}' | grep -v "^$1$"  | grep "^${CONTAINER_NAME_PREFIX}")
    fi
    if [ ! -z "$check_result" ]; then
        print_delim "-"
        log_warn "detected similar container exist, be careful with use"
        ${DOCKER_CMD} --format '{{.Names}}\t {{.Status}}\t {{.Image}}\t {{.Size}}' | grep  "^${CONTAINER_NAME_PREFIX}"
        print_delim "-"
        return 1
    fi
    return 0
}


#===========================================================================================
# container related methods: remove_container_if_exists, stop_all_containers, remove_all_containers

function remove_container_if_exists() {
    if [ -z "$1" ]; then
        log_log_error "need specific a container name to remove"
        return
    fi

    local container="$1"
    if docker ps -a --format '{{.Names}}' | grep -q "${container}$"; then
        log_info "Removing existing ads container: ${container}"
        docker stop "${container}" >/dev/null
        docker rm -v -f "${container}" >/dev/null
    fi

}

function stop_all_containers() {
    local delete=$1
    local all_docker_list=$( docker ps -a --format '{{.Names}}' | grep -E "^${CONTAINER_NAME_PREFIX}" | sort)
    for container_name in $all_docker_list; do
        log_info "stop existing container: $container_name"
        if docker stop "${container_name}" >/dev/null; then
            if [[ "${delete}" == "-d" || "${delete}" == "--delete" ]]; then
                log_info "remove container: $container_name"
                docker rm -f "${container_name}" 2>/dev/null
            fi
            log_info "Done."
        else
            log_warn "Failed."
        fi
    done
}

function remove_all_containers() {
    stop_all_containers "-d"
}

#===========================================================================================
# setup and startup methods: setup_devices_and_mount_local_volumes, docker_pull, docker_restart_volume, postrun_start_user
# parse_arguments, show_usage

function setup_devices_and_mount_local_volumes() {
    local __retval="$1"

    local volumes
    volumes="${PROJECT_VOLUME}"

    local os_release="$(lsb_release -rs)"
    case "${os_release}" in
        16.04)
            warning "[Deprecated] Support for Ubuntu 16.04 will be removed" \
                "in the near future. Please upgrade to ubuntu 18.04+."
            volumes="${volumes} -v /dev:/dev"
            ;;
        18.04 | 20.04 | *)
            volumes="${volumes} -v /dev:/dev"
            ;;
    esac

    volumes="${volumes} -v /media:/media \
                        -v /tmp/.X11-unix:/tmp/.X11-unix:rw \
                        -v /etc/localtime:/etc/localtime:ro \
                        -v /usr/src:/usr/src \
                        -v /lib/modules:/lib/modules"
    if [[ "${CONTAINER_ARCH}" == "aarch64" && ${CI_DOCKER} -eq 0 ]]; then
       volumes="${volumes} -v /var/nvidia/nvcam/settings:/var/nvidia/nvcam/settings"
       volumes="${volumes} -v /opt/nvidia:/opt/nvidia"

    fi
    
    if [ -d "/etc/gaea" ]; then
        volumes="${volumes} -v /etc/gaea:/etc/gaea"
    fi
    
    [ -d "${HX_ARTIFACTS_CACHE_DIR}" ] || mkdir -p "${HX_ARTIFACTS_CACHE_DIR}"
    local user_home_="$(guess_user_home ${DOCKER_USER})"
    volumes="${volumes} -v ${HX_ARTIFACTS_CACHE_DIR}:${user_home_}/.gaea"
    
    if [ -e "${HOME}/.tmux.conf" ]; then
        volumes="${volumes} -v ${HOME}/.tmux.conf:${user_home_}/.tmux.conf"
    else
        ls -l ~/.tmux.conf
    fi
    if [ -d "${HOME}/.tmux" ]; then
        volumes="${volumes} -v ${HOME}/.tmux:${user_home_}/.tmux"
    fi

    if [ -n "${GAEA_CUSTOMIZED_DOCKER_VOLUMES}" ]; then
        log_info "detect customized docker volumes: ${GAEA_CUSTOMIZED_DOCKER_VOLUMES}"
        volumes="${volumes} ${GAEA_CUSTOMIZED_DOCKER_VOLUMES}"
    fi

    volumes="$(tr -s " " <<<"${volumes}")"
    eval "${__retval}='${volumes}'"
}

function setup_envrionment_variables() {
    local __retval="$1"

    local host_env_vals

    [ -n "$ENABLE_UPLOAD" ] && host_env_vals="${host_env_vals} -e ENABLE_UPLOAD=${ENABLE_UPLOAD}"
    [ -n "$PACKAGE_VERSION" ] && host_env_vals="${host_env_vals} -e PACKAGE_VERSION=${PACKAGE_VERSION}"
    [ -n "$ENABLE_SYNC_ARTIFACTS" ] && host_env_vals="${host_env_vals} -e ENABLE_SYNC_ARTIFACTS=${ENABLE_SYNC_ARTIFACTS}"
    
    for env_var in $(env | grep '^GAEA' | awk -F '=' '{print $1}'); do
        if [ "$env_var" == "GAEA_CUSTOMIZED_DOCKER_VOLUMES" ]; then
            continue
        fi
        host_env_vals="${host_env_vals} -e $env_var='${!env_var}'"
    done

    for env_var in $(env | grep 'ARTIFACTS_ENCRYPTED_KEY' | awk -F '=' '{print $1}'); do
        host_env_vals="${host_env_vals} -e $env_var='${!env_var}'"
    done

    host_env_vals="$(tr -s " " <<<"${host_env_vals}")"
    log_debug "host env vals: ${host_env_vals}"
    eval "${__retval}='${host_env_vals}'"

}

function docker_pull() {
    local img="$1"
    if [[ "${USE_LOCAL_IMAGE}" -gt 0 ]]; then
        if docker images --format "{{.Repository}}:{{.Tag}}" | grep -q "${img}"; then
            log_info "Local image ${img} found and will be used."
            return
        fi
        warning "Image ${img} not found locally although local mode enabled. Trying to pull from remote registry."
    fi
    if [[ -n "${GEO_REGISTRY}" ]]; then
        img="${GEO_REGISTRY}/${img}"
    fi

    log_info "Start pulling docker image ${img} ..."
    if ! docker pull "${img}"; then
        log_error "Failed to pull docker image : ${img}"
        exit 1
    fi
}

function docker_restart_volume() {
    local volume="$1"
    local image="$2"
    local path="$3"
    log_info "Create volume ${volume} from image: ${image}"
    docker_pull "${image}"
    docker volume rm "${volume}" >/dev/null 2>&1
    docker run -v "${volume}":"${path}" --rm "${image}" true
}


function postrun_start_user() {
    local container="$1"
    if [ "${DOCKER_USER}" != "root" ]; then
        log_debug "post run start user"
        # TODO: setup contianer for none root user
        docker exec -u root "${container}" \
            bash -c '.ci/docker/docker_start_user.sh'
    fi
    docker exec -u root "${container}" \
            bash -c "touch /.dockerenv && chmod a+r /.dockerenv"
    

}

function optarg_check_for_opt() {
  local opt="$1"
  local optarg="$2"
  if [[ -z "${optarg}" || "${optarg}" =~ ^-.* ]]; then
      log_error "Missing parameter for ${opt}. Exiting..."
      exit 3
  fi
}

function show_usage() {
    # valid entrypoint: into, start, rm, info
    local entrypoint=${1:-"start"}
    usage_text_start="Usage: $0 ${entrypoint} [options] ...
OPTIONS:
    -h, --help              Display this help and exit.
    -l, --local             Use local docker image.
    -u, --user <name>       Specify docker USER name.
    --net <name>            Specify docker NET name.
    -L, --layer <layer>     Specify docker layer.
    -V, --version <commit>  Specify docker image version  to start.          
    --shm-size <bytes>      Size of /dev/shm . Passed directly to 'docker run'
    -c, --ci                Run As CI Mode (without nvidia runtime)
"
    usage_text_into="Usage: $0 into [options] ...
OPTIONS:
    -u, --user <name>        Specify docker USER name.
    -a, --auto-create        Auto create container if not exists
    --privilege              Login as root
    -- <commands to docker>  commands to excute in docker
"
    usage_text_rm="Usage: $0 rm [options] ...
    all                      Remove all gaea container
    <container_name_surfix>  Specify container name to remove
"
    usage_text_info="Usage: $0 info [options] ...
OPTIONS:
    <container_name_surfix>         Specify container name to show info(optional)
"   
    case "${entrypoint}" in
        start)
            echo -e "${usage_text_start}"
            ;;
        into)
            echo -e "${usage_text_into}"
            ;;
        rm)
            echo -e "${usage_text_rm}"
            ;;
        info)
            echo -e "${usage_text_info}"
            ;;
        *)
            log_error "invalid entrypoint: ${entrypoint}"
            exit 1
            ;;
    esac
}

function parse_arguments() {
    local entrypoint=$1
    log_debug "$entrypoint parse arguments: $2"

    if [[ "${entrypoint}" != "start" && "${entrypoint}" != "into" && "${entrypoint}" != "rm" && "${entrypoint}" != "info" ]]; then
        if [ "${entrypoint}" == "-h" ] || [ "${entrypoint}" == "--help" ]; then
            show_usage into
            exit 1
        fi
        log_error "invalid entrypoint: ${entrypoint}"
        exit 1
    fi
    
    local custom_version=""
    local shm_size=""
    while [ $# -gt 1 ]; do
        local opt="$2"
        shift
        case "${opt}" in
            -h | --help)
                show_usage "$entrypoint"
                exit 1
                ;;
            -u | --user)
                DOCKER_USER="${2}"
                log_info "use specific docker user name ${DOCKER_USER}"
                shift
                ;;
            --net)
                CONTIANER_NET_INTERFACE="${2}"
                log_info "use specific docker net ${CONTIANER_NET_INTERFACE}"
                shift
                ;;
            --privilege)
                log_info "into docker as root"
                DOCKER_LOGIN_AS_ROOT=1
                ;;
            -l | --local)
                USE_LOCAL_IMAGE=1
                ;;
            -c | --ci)
                CI_DOCKER=1
                ;;
            --shm-size)
                shm_size="$2"
                shift
                optarg_check_for_opt "${opt}" "${shm_size}"
                ;;
            -a | --auto-create)
                AUTO_CREATE=1
                ;;
            --)
                COMMANDS_INTO="${*:2:15}"
                log_debug "transfer to docker: ${COMMANDS_INTO}"
                break
                ;;
            *)
                if [[ "${entrypoint}" == "start" || "${entrypoint}" == "into" ]]; then
                    log_warn "Unknown option: ${opt}"
                    exit 2
                fi
                ;;
        esac
    done # End while loop
    
    if [ "${entrypoint}" == "start" ]; then
        if [[ -n "${custom_version}" ]] && [[ -n "${GAEA_DOCKER_LAYER}" || -n "${GAEA_DOCKER_VERSION}" ]]; then
            log_error "conflict option specified: --tag and --layer/--verison "
            exit 1
        fi

        [[ -n "${custom_version}" ]] && USER_VERSION_OPT="${custom_version}"
        [[ -n "${shm_size}" ]] && SHM_SIZE="${shm_size}"
    fi
}


#===========================================================================================
# entrypoint: gaea_docker_start, gaea_docker_rm, gaea_docker_into, gaea_docker_info
function gaea_docker_info() {
    if [ -z $1 ]; then
        local all_docker_list=$( docker ps -a --format '{{.Names}}' | grep -E '^ads_' | sort)
    else
        local all_docker_list=$( docker ps -a --format '{{.Names}}' -f name=$1 | sort)
    fi
    echo -e "CONTAINER_ID\tIMAGE\tNAMES\tMOUNT_SOURCE"
    for container_name in $all_docker_list; do
        local docker_ps_log_info=$(docker ps -a -f name="^$container_name$" | tail -n1)
        local container_id=$(echo "${docker_ps_log_info}" | awk '{print $1}')
        local image_name=$(echo "${docker_ps_log_info}" | awk '{print $2}' | grep -oE "gaea-os.*" )
        local mount_source=$(docker inspect $container_name | grep "\"Destination\": \"/project" -B 1 | head -n1 | awk -F ":"  '{print $2}')
        echo -e "$container_id\t$image_name\t$container_name\t$mount_source"
    done
}

function gaea_docker_into() {

    local _DOCKER_USER="${DOCKER_USER:-$USER}"

    local _DOCKER_CONTAINER=$(determine_contianer_name "${DOCKER_USER}")


    [ -z "$DISABLE_DUPLICATE_CHECK" ] && check_similar_container_exists "${_DOCKER_CONTAINER}"
    
    if [ $AUTO_CREATE -gt 0 ]; then
        if ! check_container_exists "${_DOCKER_CONTAINER}"; then
            log_info "container ${_DOCKER_CONTAINER} not exist, auto create"
            gaea_docker_start -u "${_DOCKER_USER}"
        fi
    fi
    log_info "into container: ${_DOCKER_CONTAINER}"

    local env_vals=
    setup_envrionment_variables env_vals
    log_info "env vals: ${env_vals}"
    xhost +local:root 1>/dev/null 2>&1

    if [ -n "$DOCKER_LOGIN_AS_ROOT" ]; then
        _DOCKER_USER="root"
    fi

    local docker_tty_option="-t"
    if [ -n "$DOCKER_DISABLE_TTY" ]; then
        docker_tty_option=""
    fi
    docker exec \
        -u "${_DOCKER_USER}" \
        -e HISTFILE=${WORK_DIR}/.dev_bash_hist \
        ${env_vals} \
        -i ${docker_tty_option} "${_DOCKER_CONTAINER}" \
        ${COMMANDS_INTO:-/bin/bash}

    xhost -local:root 1>/dev/null 2>&1
}


function gaea_docker_rm(){
    if [[ "$1" == "all" || -z "$1" ]]; then
        read -s -n1 -p "confirm to rm all gaea container y/N" CONFIRM_FLAG
        if [ "y" != "$CONFIRM_FLAG" ]; then 
            echo -e "\n$CONFIRM_FLAG exit without rm"
            return
        fi
        echo ""
        remove_all_containers ${*:2:10}
    else
        remove_container_if_exists $1
    fi

}


function gaea_docker_start() {

    determine_dev_image "${USER_VERSION_OPT}"

    if [[ "${USE_LOCAL_IMAGE}" -gt 0 ]]; then
        log_info "Start docker container based on local image : ${DEV_IMAGE}"
    fi

    # if ! docker_pull "${DEV_IMAGE}"; then
    #     log_error "Failed to pull docker image ${DEV_IMAGE}"
    #     exit 1
    # fi
    DOCKER_CONTAINER=$(determine_contianer_name "${DOCKER_USER}")

    log_info "container name: ${DOCKER_CONTAINER}"
    remove_container_if_exists "${DOCKER_CONTAINER}"

    [ -z "$DISABLE_DUPLICATE_CHECK" ] && check_similar_container_exists

    log_info "Determine whether host GPU is available ..."
    determine_gpu_use_host
    log_info "USE_GPU_HOST: ${USE_GPU_HOST}"

    local local_volumes=
    setup_devices_and_mount_local_volumes local_volumes


    log_info "Starting Docker container \"${DOCKER_CONTAINER}\" ..."

    local local_host="$(hostname)"
    local display="${DISPLAY:-:0}"
    local user="${DOCKER_USER}"
    local uid="$(id -u)"
    local group="$(id -g -n)"
    local gid="$(id -g)"


    local RUNTIME=""
    if [[ "${CONTAINER_ARCH}" == "aarch64" ]]; then
      if [[ "${CI_DOCKER}" -eq 0 ]]; then
          RUNTIME="--runtime nvidia"
      fi
    fi
    
    set -x
    ${DOCKER_RUN_CMD} -itd \
        --privileged \
        ${RUNTIME} \
        --name "${DOCKER_CONTAINER}" \
        -e DISPLAY="${display}" \
        -e DOCKER_USER="${user}" \
        -e USER="${user}" \
        -e DOCKER_USER_ID="${uid}" \
        -e DOCKER_GRP="${group}" \
        -e DOCKER_GRP_ID="${gid}" \
        -e DOCKER_IMG="${DEV_IMAGE}" \
        -e USE_GPU_HOST="${USE_GPU_HOST}" \
        -e NVIDIA_VISIBLE_DEVICES=all \
        -e NVIDIA_DRIVER_CAPABILITIES=compute,video,graphics,utility \
        -e WORK_DIR="${WORK_DIR}" \
        ${local_volumes} \
        --net ${CONTIANER_NET_INTERFACE} \
        -w "$WORK_DIR" \
        --add-host "${CONTIANER_MACHINE_NAME}:127.0.0.1" \
        --add-host "${local_host}:127.0.0.1" \
        --hostname "${CONTIANER_MACHINE_NAME}" \
        --shm-size "${SHM_SIZE}" \
        --pid=host \
        -v /dev/null:/dev/raw1394 \
        "${DEV_IMAGE}" \
        /bin/bash

    if [ $? -ne 0 ]; then
        log_error "Failed to start docker container \"${DOCKER_CONTAINER}\" based on image: ${DEV_IMAGE}"
        exit 1
    fi
    set +x

    postrun_start_user "${DOCKER_CONTAINER}"

    log_info "Rhino Docker Setup Complete......"
}


# overall functions:
# check or determine methods: is_inside_docker determine_gpu_use_host, determine_dev_image, check_similar_container_exists
# container related methods: remove_container_if_exists, stop_all_containers, remove_all_containers
# setup and startup methods: setup_devices_and_mount_local_volumes, docker_pull, docker_restart_volume, postrun_start_user
# parse_arguments, show_usage

# entrypoint: gaea_docker_start, gaea_docker_rm, gaea_docker_into, gaea_docker_info
export -f gaea_docker_start gaea_docker_rm gaea_docker_into gaea_docker_info

function docker_tool_main() {
    if [ -n "$1" ]; then
        parse_arguments "$@"
        gaea_docker_$1 ${*:2:10}
    fi
}

if [[ $0 = *docker.bash ]]; then
    docker_tool_main "$@"
fi