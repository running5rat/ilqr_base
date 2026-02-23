#!/bin/bash
# NOTE: 
#       Do not use command.bash in another script that may be sourced!!!
#       command.bash can only be used in scripts that are directly executed.

if [[ $0 = *command.bash ]]; then
    PATH_TOOLS_COMMAND_BASH="$( cd "$(dirname "$0")" ; pwd -P)"
else
    PATH_TOOLS_COMMAND_BASH="$( cd "$(dirname "$BASH_SOURCE")" ; pwd -P)"
fi

. ${PATH_TOOLS_COMMAND_BASH}/util.bash
. ${PATH_TOOLS_COMMAND_BASH}/config.bash
. ${PATH_TOOLS_COMMAND_BASH}/docker/docker.bash


function update_ci_tool () {
    # echo "$1" # arguments are accessible through $1, $2,...
    log_info "update ci-tool tools"
    log_warn "not implement yet"
}

function load_module () {
    usage_text_load_module="
${RED}Usage${NO_COLOR}:
    ${BOLD}$0${NO_COLOR} load_module [options]
mannual load single module from hx_artifacts
${RED}Options${NO_COLOR}:
    ${BLUE}-m, --module ${NO_COLOR} :       module name
    ${BLUE}-v, --version ${NO_COLOR}:       module version
    ${BLUE}--arch ${NO_COLOR}       :       module arch(default use PACKAGE_ARCH)
    ${BLUE}--path ${NO_COLOR}       :       load path(default use /rina)
    ${BLUE}-h, --help ${NO_COLOR}   :       show this help message and exit
"
    log_info "load module"
    while [ $# -ge 1 ]; do
        # local opt="$2"
        # shift
        case $1 in
            --module|-m)
                local module_name=$2
                shift 2
                ;;
            --version|-v)
                local module_version=$2
                shift 2
                ;;
            --arch)
                local target_arch=$2
                shift 2
                ;;
            --path)
                local module_path=$2
                shift 2
                ;;
            -h|--help)
                echo -e "${usage_text_load_module}"
                return 0
                ;;
            *)
                log_error "unknown args: $1"
                echo -e "${usage_text_load_module}"
                return 1
                ;;
        esac
    done # End while loop

    target_arch=${target_arch:-${PACKAGE_ARCH}}
    module_path=${module_path:-/rina}

    echo -e "\nload module:
    ${GREEN}module_name${NO_COLOR}:     ${module_name}
    ${GREEN}module_version${NO_COLOR}:  ${module_version}
    ${GREEN}arch${NO_COLOR}:            ${target_arch}
    ${GREEN}load path${NO_COLOR}:       ${module_path}
"

    export PATH=$PATH:/home/${USER}/.local/bin
    $ARTIFACTS_BIN download --name ${module_name} --version ${module_version} --arch ${target_arch} -o ${module_path} 
}

function clean() {
    local do_clean=false
    while true; do
        read -s -n1 -p "confirm to clean build procedure files(.deps build) and rm current docker contianer y/N
" CONFIRM_FLAG
        if [ "y" == "$CONFIRM_FLAG" ] || [ "Y" == "$CONFIRM_FLAG" ]; then
            do_clean=true
            break
        elif [ "n" == "$CONFIRM_FLAG" ] || [ "N" == "$CONFIRM_FLAG" ]; then
            break
        fi
    done
    [ $do_clean == false ] && return
    pushd $APP_ROOT > /dev/null
    rm -r .deps build
    popd > /dev/null
    # TODO: close docker
    local _docker_name=${GITLAB_GROUP}_${APP_NAME}_${DOCKER_USER}
    echo "rm docker: ${_docker_name}"
    # FIXME: in case excute inside docker
    if is_inside_docker; then
        log_warn "can not rm docker with inside the docker, you can exit docker and call clean outside"
    else
        gaea_docker_rm ${_docker_name}
    fi
}

function deps_ops() {
    log_warn "not implement yet"
}

function sync_dist() {
    sync_dist_flagfile="${PATH_TOOLS_COMMAND_BASH}/sync_dist_flag"
    case $1 in
        -e|--enable)
            log_info "enable sync build result(.dist) to /rina(symlink of .deps) for debuging"
            touch $sync_dist_flagfile
            shift 2
            ;;
        -d|--disable)
            log_info "disable sync build result(.dist) to /rina(symlink of .deps) for debuging"
            rm $sync_dist_flagfile
            shift 2
            ;;
        *)
            log_error "unknown option: $1"
            ;;
    esac
}

function only_make() {
    pushd $APP_ROOT/build
    make $@
    popd
}

function _usage() {
    echo -e "\n${RED}Usage${NO_COLOR}:
    ${BOLD}$0${NO_COLOR} [options]"
    echo -e "\n${RED}Options${NO_COLOR}:
    ${BLUE}update_ci_tool ${NO_COLOR}:      update build tools
    ${BLUE}load_module ${NO_COLOR}:         load single module
    ${BLUE}sync_dist ${NO_COLOR}:           sync build outputs(.dist) to /rina
    ${BLUE}docker ${NO_COLOR}:              docker related commands
    ${BLUE}clean ${NO_COLOR}:               clean build procedure files
    ${BLUE}deps ${NO_COLOR}:                deps related commands
"
}

function excute_indocker() {
    is_inside_docker
    # TODO: may need setup docker env like install hx_artifacts
    if [ $? -ne 0 ]; then
        docker_tool_main into -a -- ./build.sh $@
        exit 0
    fi
}

function command_entrypoint() {
    local cmd=$1
    case $cmd in
        update-ci-tool|update_ci_tool)
            update_ci_tool
            exit 0
            ;;
        load-module|load_module)
            excute_indocker $@
            load_module ${*:2:15}
            exit 0
            ;;
        sync-dist|sync_dist)
            excute_indocker $@
            sync_dist ${*:2:15}
            exit 0 
            ;;
        docker)
            ${PATH_TOOLS_COMMAND_BASH}/docker/docker.bash ${*:2:15}
            exit 0
            ;;
        clean)
            clean
            exit 0
            ;;
        deps)
            deps_ops ${*:2:15}
            exit 0
            ;;
        make)
            excute_indocker $@
            only_make ${*:2:15}
            exit 0
            ;;
        -h|--help)
            _usage
            exit 0
            ;;
        *)
            # default action: build project
            if [ -n "$1" ]; then
                _usage
                log_error "unknown command: $1, pls refer to usage"
                exit 1
            fi
            ;;
    esac

}

[ -z "$DISABLE_COMMAND_ENTRYPOINT" ] && command_entrypoint "$@"