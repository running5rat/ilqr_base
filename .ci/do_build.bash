#!/bin/bash
if [[ $0 = *do_build.bash ]]; then
    PATH_TOOLS_DO_BUILD_BASH="$( cd "$(dirname "$0")" ; pwd -P)"
else
    PATH_TOOLS_DO_BUILD_BASH="$( cd "$(dirname "$BASH_SOURCE")" ; pwd -P)"
fi

. ${PATH_TOOLS_DO_BUILD_BASH}/util.bash
. ${PATH_TOOLS_DO_BUILD_BASH}/config.bash

function validate_build_env() {
    CHECK_RET=0
    if [ -z "$APP_NAME" ]; then
     log_error "not exists APP_NAME: $APP_NAME"
     CHECK_RET=1
    fi

    if [ -z "$BUILD_DIR" ] || [ ! -d "$BUILD_DIR" ]; then
     log_error "not exists BUILD_DIR: $BUILD_DIR"
     CHECK_RET=1
    fi
    
    if [ -z "$DIST_DIR" ] || [ ! -d "$DIST_DIR" ]; then
     log_error "not exists DIST_DIR: $DIST_DIR"
     CHECK_RET=1
    fi

    if [ $CHECK_RET -gt 0 ]; then
        log_error "validate_build_env failed, stop build" 
        return 1
    else
        return 0
    fi
}


function do_build() {
    print_delim "="
    log_info "do build"

    validate_build_env ||  exit 1 

    set -e
    cd "$(get_project_root)" 
    cd "$BUILD_DIR"
    cmake ..  -DCMAKE_INSTALL_PREFIX="$DIST_DIR"
    determin_compile_cpus || exit 1
    local _cpu_cores=$GAEA_COMPILE_CPU_CORES
    make -j "${_cpu_cores}"
    make install
    cd "$(get_project_root)" 
    set +e
}

if [ -n "$ENABLE_BINARY_BUILD" ]; then
    log_info "ENABLE_BINARY_BUILD is set, use binary build"
    . $(get_project_root)/.ci/binary_do_build.bash
fi

if [ -e "$(get_project_root)/scripts/customiz_ci/do_build.bash" ]; then
    log_info "detect customiz do_build.bash, loading method"
    . $(get_project_root)/scripts/customiz_ci/do_build.bash
fi