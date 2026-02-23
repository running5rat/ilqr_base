#!/bin/bash
if [[ $0 = *do_build.bash ]]; then
    PATH_SCRIPTS_CUSTOMIZ_CI_DO_BUILD_BASH="$( cd "$(dirname "$0")" ; pwd -P)"
else
    PATH_SCRIPTS_CUSTOMIZ_CI_DO_BUILD_BASH="$( cd "$(dirname "$BASH_SOURCE")" ; pwd -P)"
fi

. ${PATH_TOOLS_DO_BUILD_BASH}/util.bash
. ${PATH_TOOLS_DO_BUILD_BASH}/config.bash

function do_build() {
    set -e
    log_info "do binary build"

    check_env_var "ENABLED_ARCH_LIST" || exit 1

    pushd "$(get_project_root)"  > /dev/null
    for arch in "${ENABLED_ARCH_LIST[@]}"; do
        local _map_var_name="ARCH_PLATFORM_MAP_${arch}[@]"
        log_info "${!_map_var_name}"
        check_env_var "ARCH_PLATFORM_MAP_${arch}" || log_error "${_map_var_name} is not set, skip" || continue
        for platform in ${!_map_var_name}; do
            log_info "start to build ${arch}/${platform}"
            local original_path="${APP_ROOT}/src/${APP_NAME}/${arch}/${platform}"
            local model_path="${DIST_DIR}/${arch}/${platform}/${INSTALL_DIR}"
            mkdir -p $model_path
            # check if the original folder is empty
            if [ ! "$(ls -A ${original_path})" ]; then
                log_error "empty folder, skip"
                continue
            fi
            cp -rv ${original_path}/* ${model_path}/
        done
    done

    set +e
    popd > /dev/null
}