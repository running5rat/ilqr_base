DOCKER_DEFAULT_USER_NAME="rhino"

function _create_user_account_if_needed() {
  local user_name="$1"
  local uid="$2"
  local group_name="$3"
  local gid="$4"

  id -g "${group_name}" || addgroup --gid "${gid}" "${group_name}"  --force-badname # 2>/dev/null

  id -u "${user_name}"  || adduser --disabled-password --force-badname --gecos '' \
    "${user_name}" --uid "${uid}" --gid "${gid}" # 2>/dev/null

  usermod -aG sudo "${user_name}"
  usermod -aG video "${user_name}"
}

function _update_user_id_if_needed() {
  local user_name="$1"
  local uid="$2"
  local group_name="$3"
  local gid="$4"

  if [ "$uid" != "$(id -u ${user_name})" ]; then
    echo "Warning: uid(${uid}) mismatch username(${user_name}) from host"
    usermod -u $uid ${user_name}
  fi

  if [ "$gid" != "$(id -g ${group_name})" ]; then
    echo "Warning: gid(${gid}) mismatch group_name(${group_name}) from host"
    groupmod -g ${gid} ${group_name}
  fi

}

function _update_user_name_if_needed() {
  # return 1 is update is needed
  local user_name="$1"
  local uid="$2"
  local group_name="$3"
  local gid="$4"

  local _return_code=0

  if [[ "$(uname -m)" == "x86_64" ]]; then
    # Don't need to update user name for x86_64
    return $_return_code
  fi

  if [[ "${user_name}" != "${DOCKER_DEFAULT_USER_NAME}" && "${uid}" == "1000" ]]; then
    echo "update user name ${DOCKER_DEFAULT_USER_NAME} => ${user_name}"
    usermod -l ${user_name} -d /home/${user_name} -m ${DOCKER_DEFAULT_USER_NAME}
    _return_code=1
  fi
  if [[ "${group_name}" != "${DOCKER_DEFAULT_USER_NAME}" && "${gid}" == "1000" ]]; then
    echo "update group name ${DOCKER_DEFAULT_USER_NAME} => ${group_name}"
    sudo groupmod -n ${user_name} ${DOCKER_DEFAULT_USER_NAME}
    _return_code=1
  fi
  return $_return_code
}

function setup_rina_dir() {
  local user_name="$1"
  local uid="$2"
  local group_name="$3"
  local gid="$4"

  local rina_dir="/rina"
  if [ -z "$WORK_DIR" ]; then
    echo "Error: WORK_DIR is not set"
    exit 1
  fi
  [ -e $rina_dir ] && echo "rina dir already exist" && return
  if [ -e "$WORK_DIR/.git" ]; then 
    ln -sf $WORK_DIR/.deps $rina_dir
  else
    ln -sf $WORK_DIR $rina_dir
  fi 

}

function setup_user_bashrc() {
  local uid="$1"
  local gid="$2"
  local user_home="/home/$3"
  # cp -rf /etc/skel/.{profile,bash*} "${user_home}"
  # local RCFILES_DIR="/opt/gaea/rcfiles"
  # local rc
  # if [[ -d "${RCFILES_DIR}" ]]; then
  #   for entry in ${RCFILES_DIR}/*; do
  #     rc=$(basename "${entry}")
  #     if [[ "${rc}" = user.* ]]; then
  #       cp -rf "${entry}" "${user_home}/${rc##user}"
  #     fi
  #   done
  # fi
  # Set user files ownership to current user, such as .bashrc, .profile, etc.
  # chown -R "${uid}:${gid}" "${user_home}"
  chown -R "${uid}:${gid}" ${user_home}/.*
}

function setup_git_safe_dir() {
  local user_name="$1"
  local uid="$2"
  local group_name="$3"
  local gid="$4"

  local cur_dir=$(su "$user_name" -c "git config --global --get safe.directory")
  if [ "${cur_dir}" != "$WORK_DIR" ]; then
    echo "Setup git safe dir"
    su "$user_name" -c "git config --global --add safe.directory $WORK_DIR"
  fi
}

function setup_user_account_if_not_exist() {
  local user_name="$1"
  local uid="$2"
  local group_name="$3"
  local gid="$4"
  _update_user_id_if_needed "$@"
  if grep -q "^${user_name}:" /etc/passwd; then
    echo "User ${user_name} already exist. Skip setting user account."
    return
  fi

  if  _update_user_name_if_needed "$@" ; then 
    _create_user_account_if_needed "$@"
  fi
  setup_user_bashrc "${uid}" "${gid}" "${user_name}"
  
}

# FIXME(infra): This will change core pattern on the host also,
# where the `/gaea` directory may not exist.
# function setup_core_pattern() {
#   if [[ -w /proc/sys/kernel/core_pattern ]]; then
#     echo "/gaea/data/core/core_%e.%p" > /proc/sys/kernel/core_pattern
#   fi
# }

##===================== Main ==============================##
function main() {
  local user_name="$1"
  local uid="$2"
  local group_name="$3"
  local gid="$4"

  if [ "${user_name}" == "root" ]; then
    echo "Error: should not run $0 for root user"
    exit 1
  fi
  
  if [ "${uid}" != "${gid}" ]; then
    echo "Warning: uid(${uid}) != gid(${gid}) found."
  fi
  if [ "${user_name}" != "${group_name}" ]; then
    echo "Warning: user_name(${user_name}) != group_name(${group_name}) found."
  fi
  setup_user_account_if_not_exist "$@"
  setup_git_safe_dir "$@"
  setup_rina_dir "$@"
  # setup_core_pattern
}

main "${DOCKER_USER}" "${DOCKER_USER_ID}" "${DOCKER_GRP}" "${DOCKER_GRP_ID}"
