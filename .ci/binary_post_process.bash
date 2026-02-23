#!/bin/bash
if [[ $0 = *post_process.bash ]]; then
    PATH_SCRIPTS_CUSTOMIZ_CI_POST_PROCESS_BASH="$( cd "$(dirname "$0")" ; pwd -P)"
else
    PATH_SCRIPTS_CUSTOMIZ_CI_POST_PROCESS_BASH="$( cd "$(dirname "$BASH_SOURCE")" ; pwd -P)"
fi

. ${PATH_TOOLS_POST_PROCESS_BASH}/util.bash
. ${PATH_TOOLS_POST_PROCESS_BASH}/config.bash



function upload_artifacts() {
    for arch in "${ENABLED_ARCH_LIST[@]}"; do
        local _map_var_name="ARCH_PLATFORM_MAP_${arch}[@]"
        log_info "${!_map_var_name}"
        check_env_var "ARCH_PLATFORM_MAP_${arch}" || log_error "${_map_var_name} is not set, skip" || continue
        for platform in ${!_map_var_name}; do
            log_info "uploading $APP_NAME $arch $platform artifacts"
            $ARTIFACTS_BIN upload -l $DIST_DIR/${arch}/${platform} -n ${APP_NAME} -a ${arch} -p ${platform} -t model -r ${REPO_URL} -scm ${PATH_TOOLS_POST_PROCESS_BASH}/gaea_scm.py 
            
            local branch_name=$(git rev-parse --abbrev-ref HEAD)
            if [[ -n "$ENABLE_SYNC_ARTIFACTS" || $branch_name == "hh-dev-hx*" || $branch_name == "hh-dev-hr*" ]]; then
                log_info "Current branch is $branch_name. Sync artifacts using $ARTIFACTS_BIN_ALTERNATE"
                $ARTIFACTS_BIN_ALTERNATE upload -l $DIST_DIR/${arch}/${platform} -n ${APP_NAME} -a ${arch} -p ${platform} -t model -r ${REPO_URL} -scm ${PATH_TOOLS_POST_PROCESS_BASH}/gaea_scm.py 
            fi
        done
    done
}



function pack_packages() {
    pushd $DIST_DIR > /dev/null

    for arch in "${ENABLED_ARCH_LIST[@]}"; do
        local _map_var_name="ARCH_PLATFORM_MAP_${arch}[@]"
        log_info "${!_map_var_name}"
        check_env_var "ARCH_PLATFORM_MAP_${arch}" || log_error "${_map_var_name} is not set, skip" || continue
        pushd $arch > /dev/null
        for platform in ${!_map_var_name}; do
            log_info "packaging ${arch} ${platform} ${APP_NAME} artifacts"
            pushd $platform > /dev/null
            PACKAGE_NAME="${APP_NAME}_${PACKAGE_VERSION}_${arch}_${platform}_${PACKAGE_BUILD_TIME}.tgz"
            tar czvf $PACKAGE_DIR/$PACKAGE_NAME ./*
            popd > /dev/null
        done
        popd > /dev/null
    done
    popd > /dev/null
}

