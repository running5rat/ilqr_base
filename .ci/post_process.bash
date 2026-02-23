#!/bin/bash
if [[ $0 = *post_process.bash ]]; then
    PATH_TOOLS_POST_PROCESS_BASH="$( cd "$(dirname "$0")" ; pwd -P)"
else
    PATH_TOOLS_POST_PROCESS_BASH="$( cd "$(dirname "$BASH_SOURCE")" ; pwd -P)"
fi
. ${PATH_TOOLS_POST_PROCESS_BASH}/util.bash
. ${PATH_TOOLS_POST_PROCESS_BASH}/config.bash

function upload_artifacts() {

    log_info "uploading..."

    local SOURCE_TYPE_OPTION
    [ -n "$CI_JOB_ID" ] && SOURCE_TYPE_OPTION="-s CI"
    local extra_upload_args=""
    [ -n "$GAEA_OS_PLATFORM" ] && extra_upload_args="-p $GAEA_OS_PLATFORM"
    # export GAEA_env=dev
    $ARTIFACTS_BIN upload -l $DIST_DIR -n $APP_NAME -a $PACKAGE_ARCH $extra_upload_args -t binary -r ${REPO_URL} -scm ${PATH_TOOLS_POST_PROCESS_BASH}/gaea_scm.py  -d ${APP_ROOT}/dependency.yaml ${SOURCE_TYPE_OPTION}
    
    # if branch name is start from hh-dev-hx or hh-dev-hr,
    # then use ARTIFACTS_BIN_ALTERNATE to upload the artifacts
    local branch_name=$(git rev-parse --abbrev-ref HEAD)
    if [[ -n "$ENABLE_SYNC_ARTIFACTS" || $branch_name == "hh-dev-hx*" || $branch_name == "hh-dev-hr*" ]]; then
        log_info "Current branch is $branch_name. Sync artifacts using $ARTIFACTS_BIN_ALTERNATE"
        $ARTIFACTS_BIN_ALTERNATE upload -l $DIST_DIR -n $APP_NAME -a $PACKAGE_ARCH $extra_upload_args -t binary -r ${REPO_URL} -scm ${PATH_TOOLS_POST_PROCESS_BASH}/gaea_scm.py  -d ${APP_ROOT}/dependency.yaml ${SOURCE_TYPE_OPTION} 
    fi
}

function pack_packages() {
    log_info "packaging..."
    PACKAGE_NAME="${APP_NAME}_${PACKAGE_VERSION}_${PACKAGE_ARCH}_${PACKAGE_BUILD_TIME}.tgz"
    log_info "$PACKAGE_NAME"
    cd "$DIST_DIR"
    tar czf $PACKAGE_DIR/$PACKAGE_NAME *
}


function validate_pack_env() {
    CHECK_RET=0
    if [ -z "$PACKAGE_DIR" ] || [ ! -d "$PACKAGE_DIR" ]; then
     log_error "not exists PACKAGE_DIR: $PACKAGE_DIR"
     CHECK_RET=1
    fi

    if [ $CHECK_RET -gt 0 ]; then
        log_error "validate_build_env failed, stop build" 
        return 1
    else
        return 0
    fi
}

function post_process() {
    print_delim "="
    log_info "post_process"
    set -e
    validate_pack_env

    
    REPO_URL=$(get_project_url)

    show_manifest_info
    log_info "URL:          ${REPO_URL}"

    # cd $PATH_TOOLS_POST_PROCESS_BASH
    if [ -z "$ENABLE_UPLOAD" ] ; then
        pack_packages
    else
        upload_artifacts
    fi
}

if [ -n "$ENABLE_BINARY_BUILD" ]; then
    log_info "ENABLE_BINARY_BUILD is set, do binary build"
    . $(get_project_root)/.ci/binary_post_process.bash
fi

if [ -e "$(get_project_root)/scripts/customiz_ci/post_process.bash" ]; then
    . $(get_project_root)/scripts/customiz_ci/post_process.bash
fi