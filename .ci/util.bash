#!/bin/bash
if [[ $0 = *util.bash ]]; then
    PATH_TOOLS_UTIL_BASH="$( cd "$(dirname "$0")" ; pwd -P)"
else
    PATH_TOOLS_UTIL_BASH="$( cd "$(dirname "$BASH_SOURCE")" ; pwd -P)"
fi


# ==============================================================================
# logging
# ==============================================================================

BOLD='\033[1m'
RED='\033[0;31m'
BLUE='\033[0;34m'
GREEN='\033[32m'
WHITE='\033[34m'
YELLOW='\033[33m'
PURPLE='\033[35m'
NO_COLOR='\033[0m'


#日志级别 debug-1, info-2, warn-3, error-4, fatal-5
if [ -z $GAEA_LOG_LEVEL ]; then
    # set default log level
    GAEA_LOG_LEVEL=2
fi

GAEA_LOG_OUTPUT="/dev/stderr"

function get_function_name(){
  if [ ${#FUNCNAME[@]} -ge 3 ]; then
    echo "${FUNCNAME[2]}"
  else
    echo "${FUNCNAME[1]}"
  fi
}

function log_debug(){
  content="[DEBUG][$0][$(get_function_name)]  $(date '+%Y-%m-%d %H:%M:%S') $@"
  [ $GAEA_LOG_LEVEL -le 1  ] || return
  echo -e "${WHITE}"  ${content}  "${NO_COLOR}" > $GAEA_LOG_OUTPUT
  [ ! -z $GEA_LOG_FILE ] && echo $content >> $GEA_LOG_FILE
  return 0
}

function log_info(){
  content="[INFO][$0][$(get_function_name)] $(date '+%Y-%m-%d %H:%M:%S') $@"
  [ $GAEA_LOG_LEVEL -le 2  ] || return
  echo -e "${GREEN}"  ${content} "${NO_COLOR}" > $GAEA_LOG_OUTPUT
  [ ! -z $GEA_LOG_FILE ] && echo $content >> $GEA_LOG_FILE
  return 0
}

function log_warn(){
  content="[WARN][$0][$(get_function_name)] $(date '+%Y-%m-%d %H:%M:%S') $@"
  [ $GAEA_LOG_LEVEL -le 3  ] || return
  echo -e "${YELLOW}" ${content} "${NO_COLOR}" > $GAEA_LOG_OUTPUT
  [ ! -z $GEA_LOG_FILE ] && echo $content >> $GEA_LOG_FILE
  return 0
}

function log_error(){
  content="[ERROR][$0][$(get_function_name)]  $(date '+%Y-%m-%d %H:%M:%S') $@"
  [ $GAEA_LOG_LEVEL -le 4  ] || return
  echo -e "${RED}" ${content} "${NO_COLOR}" > $GAEA_LOG_OUTPUT
  [ ! -z $GEA_LOG_FILE ] && echo $content >> $GEA_LOG_FILE
  return 0
}

function log_fatal(){
   content="[FATAL][$0][$(get_function_name)]  $(date '+%Y-%m-%d %H:%M:%S') $@"
   [ $GAEA_LOG_LEVEL -le 5  ] || return
   echo -e  "${PURPLE}" ${content} "${NO_COLOR}" > $GAEA_LOG_OUTPUT
   [ ! -z $GEA_LOG_FILE ] && echo $content >> $GEA_LOG_FILE
   return 0
}

function print_delim() {
  if [ -n "$TERM" ]; then
    local _COLUMNS=$(tput cols)
  else
    local _COLUMNS=${_COLUMNS:-40}
  fi
  declare i=1
  while [ $i -le ${_COLUMNS} ] ;do 
    echo -n "${delim_chr:-$1}"
    let i=$i+1
  done
  echo 
}

function check_env_var () {
    if [ -z "$1" ]; then
        log_error "need to provide a variable name"
        return 1
    fi

    if ! declare -p $1 1>/dev/null 2>&1; then
        log_error "$1 is not set"
        return 1
    fi
    return 0
}

# ==============================================================================
# enviroment(git related)
# ==============================================================================

function is_in_git_repo() {
  if [ -z $1 ]; then
    local _path=$(pwd)
  else
    local _path=$1
  fi
  [ -e $_path ] || return 1
  pushd $_path >/dev/null 
  git rev-parse --is-inside-work-tree >/dev/null 2>&1
  local ret=$?
  popd >/dev/null 
  return $ret
}

function get_git_commit() {
  # local _git_commit=$(git rev-parse --short HEAD)
  # echo "${_git_commit:0:7}"
  local _git_commit=$(${PATH_TOOLS_UTIL_BASH}/gaea_scm.py -c)
  # echo "${_git_commit:0:7}"
  echo "${_git_commit}"
}

function get_version() {
  local _version=$(${PATH_TOOLS_UTIL_BASH}/gaea_scm.py -v)
  echo $_version
}

function get_git_branch() {
  local _git_branch=$(git branch --show-current)
  echo $_git_branch
}

function get_git_tag() {
  # local _git_tag_=$(git describe --exact-match --tags $(git log -n1 --pretty='%h') 2>/dev/null )
  # echo $git_tag_
  local _git_tag=$(${PATH_TOOLS_UTIL_BASH}/gaea_scm.py -t)
  echo $_git_tag
}

function get_git_remote_group() {
  local _git_remote=$(git config --get remote.origin.url)
  # consider both http and ssh
  echo $_git_remote | awk -F'/' '{print $(NF-1)}' | awk -F':' '{print $NF}'  
}

function is_git_dirty() {
  # if [[ $(git status --porcelain) ]]; then
  #   return 1
  # else
  #   return 0
  # fi
  if ${PATH_TOOLS_UTIL_BASH}/gaea_scm.py -d ; then
    return 1
  else
    return 0
  fi
}

function guess_user_home(){
  if [ -z "$1" ]; then 
      # echo to stderr
      echo "error: need input a user name" >&2
      exit 1
  fi
  if [ "$1" == "root"  ]; then 
    echo "/root"
  else
    echo "/home/$1/"
  fi

}

function get_project_root(){
  if [ -z "$1" ]; then
    local _path=$(pwd)
  else
    local _path=$1
  fi

  if ! is_in_git_repo "$_path"; then
    log_fatal "Not in a Git repository"
    exit 1
  fi

  _APP_ROOT=$(git rev-parse --show-toplevel)
  echo "${_APP_ROOT}"
}

function get_project_name(){
  # APP_NAME=$(get_project_root "$1" | sed 's@.*/@@g')
  local _app_name=$( git remote -v | head -n 1 | awk '{print $2}' | sed 's@.*/@@g' | sed 's@.git$@@g' )
  echo "${_app_name}"
}

function get_project_url(){
  # APP_NAME=$(get_project_root "$1" | sed 's@.*/@@g')
  local _repo_url=$( git remote -v | head -n 1 | awk '{print $2}' )
  echo "${_repo_url}"
}

function current_is_worktree(){
  local app_root="$(get_project_root "$PWD")"
  if [ -f "$app_root/.git" ]; then 
    return 0
  else
    return 1
  fi
}

function get_worktree_name(){
  local git_dir="$(git rev-parse --git-dir)"
  if [[ "$git_dir" =~ .git$ ]]; then 
    worktree_name="$(basename "$(realpath "$(dirname "$git_dir")" )")"
  else
    worktree_name="$(basename "$git_dir")"
  fi
  echo $worktree_name
}

function get_worktree_root(){
  local git_dir="$(git rev-parse --git-dir)"
  local worktree_root="$(realpath "$git_dir")"
  worktree_root=${worktree_root%.git*}
  echo $worktree_root
}

# ==============================================================================
# tools
# ==============================================================================

function show_manifest_info(){
    log_info "======> app info:"
    log_info "name:         \t${APP_NAME}"
    log_info "version:      \t${PACKAGE_VERSION}"
    log_info "tag:          \t${PACKAGE_TAG}"
    log_info "commit:       \t${PACKAGE_COMMIT}"
    log_info "rank:         \t${PACKAGE_RANK}"
    log_info "is_dirty:     \t${PACKAGE_IS_DIRTY}"
    if [ "${PACKAGE_IS_DIRTY}" = "true" ]; then
        git status
    fi
    log_info "arch:         \t${PACKAGE_ARCH}"
    log_info "build time:   \t${PACKAGE_BUILD_TIME}"
    log_info "<====== app info"
}

function get_md5(){
  local _file=$1
  if [ ! -f $_file ]; then
    log_fatal "file not exist: $_file"
    exit 1
  fi
  if [ -z "$(which md5sum)" ]; then
    log_fatal "md5sum not found"
    exit 1
  fi
  local _md5=$(md5sum $_file | awk '{print $1}')
  echo $_md5
}

function determin_compile_cpus() {
  # shellcheck disable=SC2164
  pushd "$PATH_TOOLS_UTIL_BASH" >/dev/null
  local _env_file=".env.compile_cpu_cores"
  PYTHONWARNINGS="ignore" python3 -c "from util import get_cpu_cores; get_cpu_cores('${_env_file}', 'GAEA_COMPILE_CPU_CORES')"
  if [ $? -ne 0 ]; then
    log_error "determin compile cpus failed"
    exit 1
  fi
  # shellcheck disable=SC1090
  source "${_env_file}"
  export GAEA_COMPILE_CPU_CORES
  log_info "compile cpus: $GAEA_COMPILE_CPU_CORES"
  # shellcheck disable=SC2164
  popd >/dev/null
}
# export -f log_debug log_info log_warn log_error log_fatal print_delim is_in_git_repo get_project_root get_project_name
