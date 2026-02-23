#!/bin/bash
if [[ $0 = *pre_process.bash ]]; then
    PATH_TOOLS_PRE_PROCESS_BASH="$( cd "$(dirname "$0")" ; pwd -P)"
else
    PATH_TOOLS_PRE_PROCESS_BASH="$( cd "$(dirname "$BASH_SOURCE")" ; pwd -P)"
fi

. ${PATH_TOOLS_PRE_PROCESS_BASH}/util.bash
. ${PATH_TOOLS_PRE_PROCESS_BASH}/config.bash


function install_python_package() {
    export PIP_INDEX_URL=https://pypi.tuna.tsinghua.edu.cn/simple
    pip3 install setuptools_scm==7.1.0 psutil -q --no-warn-script-location
}

function get_hx_artifacts_version() {
    pip3 show hx_artifacts | grep Version | awk  '{print $2}'
}

function install_hx_artifacts() {
    export PIP_EXTRA_INDEX_URL=${PIP_EXTRA_INDEX_URL:-http://hxpipy:HXat2022pipy@103.177.28.191:30724/simple}
    export PIP_TRUSTED_HOST=${PIP_TRUSTED_HOST:-103.177.28.191}
    export PIP_INDEX_URL=${PIP_INDEX_URL:-https://pypi.tuna.tsinghua.edu.cn/simple}
    log_info "installing hx_artifacts"
    pip3 install hx_artifacts${HX_ARTIFACTS_VERSION} -U -q --no-warn-script-location
    log_info "hx_artifacts version $(get_hx_artifacts_version)"
    log_info "GITLAB_GROUP is $GITLAB_GROUP and ARTIFACTS_BIN is $ARTIFACTS_BIN"
    return $?
}

function install_git_lfs() {
    git config --get filter.lfs.process &> /dev/null
    if [ $? -ne 0 ]; then
        log_info "installing git-lfs"
        command -v git-lfs &> /dev/null
        if [ $? -ne 0 ]; then
            log_warn "git-lfs not found, try to manually install it if needed"
            return 
        fi
        git lfs install > /dev/null
        if [ $? -ne 0 ]; then
            log_error "git-lfs install failed"
            return 1
        fi
    fi
    
}

function prepare_cmd_hx_artifacts() {
    install_hx_artifacts 
    if ! command -v $ARTIFACTS_BIN &> /dev/null ; then
        export PATH=$PATH:~/.local/bin
        if ! command -v $ARTIFACTS_BIN &> /dev/null ; then
            log_info "hx_artifacts could not be found, try to install it"
            if [ $? -ne 0 ]; then
                log_error "hx_artifacts could not be installed"
                return 1
            fi
            
            if ! command -v $ARTIFACTS_BIN &> /dev/null ; then
                log_error "hx_artifacts could not be found"
                return 1
            fi
        fi
    fi
    return 0
}

function check_deps_changes(){
    # 0: deps not exists; deps changed;
    # 1: not changed
    # 2: dependency not defined
    log_info "check dependency changes"
    if [ ! -e "${DEPENDENCY_FILE_PATH}" ]; then
        log_warn "${DEPENDENCY_FILE_PATH} not found, skip downloading dependency"
        return 2
    fi

    # folder or file not exists
    [ ! -e "$DEPENDENCY_DIR" ] && return 0
    [ ! -e "$DEPENDENCY_STORED_FILE_PATH" ] && return 0

    if [ "$(get_md5 "$DEPENDENCY_FILE_PATH")" == "$(get_md5 "$DEPENDENCY_STORED_FILE_PATH")" ]; then
        log_info "dependency not changed, skip downloading dependency"
        return 1
    else
        log_warn "dependency changed, downloading dependency"
        log_warn "recommond to clear all .deps folder"
        return 0
    fi


    return 0
}

function download_deps() {
    log_info "download_deps"
    local proto_dependency_dir="${DEPENDENCY_DIR}/proto"
    
    # TODO: clear ${DEPENDENCY_DIR}/.artifacts

    mkdir -p "$DEPENDENCY_DIR"
    mkdir -p "${proto_dependency_dir}"
    
    $ARTIFACTS_BIN download -deps "${DEPENDENCY_FILE_PATH}" -o "${DEPENDENCY_DIR}"
    if [ $? -ne 0 ]; then
        log_error "download deps failed"
        exit 1
    fi
    # store dependency to deps dir
    mkdir -p ${DEPENDENCY_STORED_DIR}
    cp ${DEPENDENCY_FILE_PATH} ${DEPENDENCY_STORED_DIR}/

}

function build_clean() {
    log_info "build_clean"
    # TODO: clear build/generated
}

function post_pre_process() {
    # preserve hook for overriding function
    # log_info "post_pre_process"
    return 0
}

function pre_process() {
    print_delim "="

    log_info "pre_process"
    # preserve hook for overriding function

    # evironment check
    if ! is_in_git_repo ; then
        log_fatal "Not in a Git repository" 
        exit 1
    fi
    install_git_lfs

    # loading/configuring evironment variables
    install_python_package || exit 1

    PACKAGE_COMMIT=$(get_git_commit)
    PACKAGE_IS_DIRTY="false"
    PACKAGE_IS_DIRTY=$(is_git_dirty && echo "true")
    PACKAGE_COMMIT="${PACKAGE_COMMIT}"
    PACKAGE_VERSION="$(get_version)"
    PACKAGE_TAG="$(get_git_tag)"
    PACKAGE_RANK="${PACKAGE_RANK-devel}"
    PACKAGE_BUILD_TIME=$(date +%Y%m%d%H%M%S)

    show_manifest_info

    [ -e ${DIST_DIR} ] && rm -r ${DIST_DIR}
    [ -e ${BUILD_DIR}/generated ] && rm -r ${BUILD_DIR}/generated

    mkdir -p ${BUILD_DIR}
    mkdir -p ${DIST_DIR}
    mkdir -p ${PACKAGE_DIR}

    prepare_cmd_hx_artifacts || exit 1

    GAEA_INTERGRATION=${GAEA_INTERGRATION:-0}
    log_info "GAEA_INTERGRATION : ${GAEA_INTERGRATION}"
    if [ "$GAEA_INTERGRATION" -ne 1 ] && check_deps_changes ; then 
        download_deps
    fi
    post_pre_process
}

export -f pre_process build_clean



if [ -e "$(get_project_root)/scripts/customiz_ci/pre_process.bash" ]; then
    . $(get_project_root)/scripts/customiz_ci/pre_process.bash
fi