#!/bin/bash
if [[ $0 = *config.bash ]]; then
    PATH_TOOLS_CONFIG_BASH="$( cd "$(dirname "$0")" ; pwd -P)"
else
    PATH_TOOLS_CONFIG_BASH="$( cd "$(dirname "$BASH_SOURCE")" ; pwd -P)"
fi

. ${PATH_TOOLS_CONFIG_BASH}/util.bash


export APP_ROOT=$(get_project_root)
export APP_NAME="$(get_project_name)"

export PACKAGE_ARCH="${TARGET_ARCH:-$(uname -m)}"

export CI_DIR="${APP_ROOT}/.ci"
export DEPENDENCY_DIR="${APP_ROOT}/.deps"
export DIST_DIR="${APP_ROOT}/.dist"
export PACKAGE_DIR="${APP_ROOT}/.package"
export BUILD_DIR="${APP_ROOT}/build"


function determin_hx_artifacts_version () {
    local older_version="<1.3.0,>=1.2.0"
    local newer_version="<1.4.0,>=1.3.0"
    if [ -n "$GAEA_OS_PLATFORM" ]; then
        echo $newer_version
    else
        echo $older_version
    fi
}
DEFAULT_HX_ARTIFACTS_VERSION=$(determin_hx_artifacts_version)

export HX_ARTIFACTS_VERSION="${HX_ARTIFACTS_VERSION:-$DEFAULT_HX_ARTIFACTS_VERSION}"

export DEPENDENCY_FILE_PATH="${APP_ROOT}/dependency.yaml"
export DEPENDENCY_STORED_DIR="${DEPENDENCY_DIR}/.artifact"
export DEPENDENCY_STORED_FILE_PATH="${DEPENDENCY_DIR}/.artifact/dependency.yaml"

# check whether GITLAB_GROUP exist in env
# if not -> get local git remote group 
if [ -z "$GITLAB_GROUP" ]; then
    export GITLAB_GROUP=$(get_git_remote_group)
fi

export GITLAB_GROUP=${GITLAB_GROUP,,}
if [ "$GITLAB_GROUP" = "hh" ]; then
    export ARTIFACTS_BIN="hh_artifacts"
    export ARTIFACTS_BIN_ALTERNATE="hx_artifacts"
else
    export ARTIFACTS_BIN="hx_artifacts"
    export ARTIFACTS_BIN_ALTERNATE="hh_artifacts"
fi

CUSTOMIZ_FILE_PATH="${APP_ROOT}/scripts/customiz_ci/config.bash"
if [[ -e "$CUSTOMIZ_FILE_PATH" && ! -d "$CUSTOMIZ_FILE_PATH" ]]; then
    source "${CUSTOMIZ_FILE_PATH}"
fi