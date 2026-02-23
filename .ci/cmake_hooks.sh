#!/bin/bash
CMAKE_HOOKS_SCRIPT_PATH="$( cd "$( dirname "${BASH_SOURCE[0]}" )" && pwd )"

SLEEP_GAP=${1:-3}
# echo $SLEEP_GAP

# install(SCRIPT CODE "EXECUTE_PROCESS(COMMAND ${PROJECT_SOURCE_DIR}/.ci/cmake_hooks.sh 5)")

sync_dist_flagfile="${CMAKE_HOOKS_SCRIPT_PATH}/sync_dist_flag"
function sync_dist() {
    if [ -e $sync_dist_flagfile ]; then
        # TODO: prevent overwrite original deps files
        # TODO: sync with build information
        echo "$(date) sync dist enabled"
        local APP_ROOT=$(realpath ${CMAKE_HOOKS_SCRIPT_PATH}/../)
        # echo "$APP_ROOT"
        # check deps exists 
        if [ ! -d $APP_ROOT/.deps ]; then
            echo "no .deps folder found, build first"
            exit 1
        fi
        # check dist folder has files
        if [ ! -e $APP_ROOT/.dist ]; then
            echo "no .dist folder found, build first"
            exit 1
        fi
        pushd $APP_ROOT > /dev/null
        # exclude h files by default, only sync when GAEA_SYNC_H_FILES is set
        if [ -z $GAEA_SYNC_H_FILES ]; then
            nohup bash -c " \
                echo \$(date \"+%Y-%m-%d %H:%M:%S\") sync assigned && \
                sleep ${SLEEP_GAP}s && \
                echo \$(date \"+%Y-%m-%d %H:%M:%S\") sync started && \
                rsync -aP --exclude '*.h' --exclude '*.hpp' --exclude 'include' .dist/* /rina/ && \
                echo \$(date \"+%Y-%m-%d %H:%M:%S\") sync finished \
                " >> .ci/sync_dist.log 2>&1 &
        else
            nohup bash -c " \
                echo \$(date \"+%Y-%m-%d %H:%M:%S\") sync assigned && \
                sleep ${SLEEP_GAP}s && \
                echo \$(date \"+%Y-%m-%d %H:%M:%S\") sync started && \
                rsync -aP .dist/* /rina/ && \
                echo \$(date \"+%Y-%m-%d %H:%M:%S\") sync finished \
                " >> .ci/sync_dist.log 2>&1 &
        fi
        # rsync -aP .dist/* /rina/
        popd > /dev/null
        echo "$(date) sync will started after ${SLEEP_GAP}s"
    fi
}

# check length of args
if [[ $0 = *cmake_hooks.sh ]]; then
    sync_dist
fi

