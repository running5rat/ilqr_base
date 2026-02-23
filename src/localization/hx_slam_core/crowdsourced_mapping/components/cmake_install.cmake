# Install script for directory: /project/hnoa/src/localization/hx_slam_core/crowdsourced_mapping/components

# Set the install prefix
if(NOT DEFINED CMAKE_INSTALL_PREFIX)
  set(CMAKE_INSTALL_PREFIX "/project/hnoa/.dist")
endif()
string(REGEX REPLACE "/$" "" CMAKE_INSTALL_PREFIX "${CMAKE_INSTALL_PREFIX}")

# Set the install configuration name.
if(NOT DEFINED CMAKE_INSTALL_CONFIG_NAME)
  if(BUILD_TYPE)
    string(REGEX REPLACE "^[^A-Za-z0-9_]+" ""
           CMAKE_INSTALL_CONFIG_NAME "${BUILD_TYPE}")
  else()
    set(CMAKE_INSTALL_CONFIG_NAME "Release")
  endif()
  message(STATUS "Install configuration: \"${CMAKE_INSTALL_CONFIG_NAME}\"")
endif()

# Set the component getting installed.
if(NOT CMAKE_INSTALL_COMPONENT)
  if(COMPONENT)
    message(STATUS "Install component: \"${COMPONENT}\"")
    set(CMAKE_INSTALL_COMPONENT "${COMPONENT}")
  else()
    set(CMAKE_INSTALL_COMPONENT)
  endif()
endif()

# Install shared libraries without execute permission?
if(NOT DEFINED CMAKE_INSTALL_SO_NO_EXE)
  set(CMAKE_INSTALL_SO_NO_EXE "1")
endif()

# Is this installation the result of a crosscompile?
if(NOT DEFINED CMAKE_CROSSCOMPILING)
  set(CMAKE_CROSSCOMPILING "FALSE")
endif()

# Set default install directory permissions.
if(NOT DEFINED CMAKE_OBJDUMP)
  set(CMAKE_OBJDUMP "/usr/bin/objdump")
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  if(EXISTS "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/liblocalization_crowdsourced_mapping_component.so" AND
     NOT IS_SYMLINK "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/liblocalization_crowdsourced_mapping_component.so")
    file(RPATH_CHECK
         FILE "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/liblocalization_crowdsourced_mapping_component.so"
         RPATH "")
  endif()
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib" TYPE SHARED_LIBRARY FILES "/project/hnoa/lxl_ws/src/localization/hx_slam_core/crowdsourced_mapping/components/liblocalization_crowdsourced_mapping_component.so")
  if(EXISTS "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/liblocalization_crowdsourced_mapping_component.so" AND
     NOT IS_SYMLINK "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/liblocalization_crowdsourced_mapping_component.so")
    file(RPATH_CHANGE
         FILE "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/liblocalization_crowdsourced_mapping_component.so"
         OLD_RPATH "/opt/gaea/deps/lib:/usr/local/cuda/lib64:/project/hnoa/lxl_ws/src/localization/hx_slam_core/crowdsourced_mapping/interface_util:/project/hnoa/lxl_ws/src/localization/hx_slam_core/crowdsourced_mapping/algo:/project/hnoa/lxl_ws/src/localization/hx_slam_core/semantic_local_mapping/slm_interface:/project/hnoa/lxl_ws/src/localization/hx_slam_core/wm_postprocess:/project/hnoa/lxl_ws/src/localization/hx_slam_core/semantic_local_mapping/algo:/project/hnoa/lxl_ws/src/localization/map_service:/project/hnoa/src/localization/map_service/libs/nerd_v2/x86_64:/project/hnoa/lxl_ws/src/localization/hx_slam_core/pose_service:/project/hnoa/lxl_ws/src/localization/proto:/project/hnoa/lxl_ws/src/localization/hx_slam_common/slam_common:/project/hnoa/lxl_ws/src/localization/hx_slam_core/proto:/project/hnoa/.deps/lib:"
         NEW_RPATH "")
    if(CMAKE_INSTALL_DO_STRIP)
      execute_process(COMMAND "/usr/bin/strip" "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/liblocalization_crowdsourced_mapping_component.so")
    endif()
  endif()
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  if(EXISTS "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/liblocalization_crowdsourced_mapping_test_component.so" AND
     NOT IS_SYMLINK "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/liblocalization_crowdsourced_mapping_test_component.so")
    file(RPATH_CHECK
         FILE "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/liblocalization_crowdsourced_mapping_test_component.so"
         RPATH "")
  endif()
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib" TYPE SHARED_LIBRARY FILES "/project/hnoa/lxl_ws/src/localization/hx_slam_core/crowdsourced_mapping/components/liblocalization_crowdsourced_mapping_test_component.so")
  if(EXISTS "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/liblocalization_crowdsourced_mapping_test_component.so" AND
     NOT IS_SYMLINK "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/liblocalization_crowdsourced_mapping_test_component.so")
    file(RPATH_CHANGE
         FILE "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/liblocalization_crowdsourced_mapping_test_component.so"
         OLD_RPATH "/opt/gaea/deps/lib:/usr/local/cuda/lib64:/project/hnoa/lxl_ws/src/localization/hx_slam_core/crowdsourced_mapping/interface_util:/project/hnoa/lxl_ws/src/localization/hx_slam_core/crowdsourced_mapping/algo:/project/hnoa/lxl_ws/src/localization/hx_slam_core/semantic_local_mapping/slm_interface:/project/hnoa/lxl_ws/src/localization/hx_slam_core/wm_postprocess:/project/hnoa/lxl_ws/src/localization/hx_slam_core/semantic_local_mapping/algo:/project/hnoa/lxl_ws/src/localization/map_service:/project/hnoa/src/localization/map_service/libs/nerd_v2/x86_64:/project/hnoa/lxl_ws/src/localization/hx_slam_core/pose_service:/project/hnoa/lxl_ws/src/localization/proto:/project/hnoa/lxl_ws/src/localization/hx_slam_common/slam_common:/project/hnoa/lxl_ws/src/localization/hx_slam_core/proto:/project/hnoa/.deps/lib:"
         NEW_RPATH "")
    if(CMAKE_INSTALL_DO_STRIP)
      execute_process(COMMAND "/usr/bin/strip" "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/liblocalization_crowdsourced_mapping_test_component.so")
    endif()
  endif()
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/dag" TYPE FILE FILES "/project/hnoa/src/localization/hx_slam_core/crowdsourced_mapping/components//crowdsourced_mapping_component.dag")
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/dag" TYPE FILE FILES "/project/hnoa/src/localization/hx_slam_core/crowdsourced_mapping/components//crowdsourced_mapping_test.dag")
endif()

