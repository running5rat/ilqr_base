# Install script for directory: /project/hnoa/src/localization/hx_slam_core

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
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/conf/localization" TYPE FILE FILES "/project/hnoa/src/localization/hx_slam_core/conf//crowdsourced_mapping_cfg.pb.txt")
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/conf/localization" TYPE FILE FILES "/project/hnoa/src/localization/hx_slam_core/conf//fusion_loc_conf.pb.txt")
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/conf/localization" TYPE FILE FILES "/project/hnoa/src/localization/hx_slam_core/conf//inno_compensator_conf.pb.txt")
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/conf/localization" TYPE FILE FILES "/project/hnoa/src/localization/hx_slam_core/conf//lane_mapping_cfg.pb.txt")
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/conf/localization" TYPE FILE FILES "/project/hnoa/src/localization/hx_slam_core/conf//pose_service_conf.pb.txt")
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/conf/localization" TYPE FILE FILES "/project/hnoa/src/localization/hx_slam_core/conf//pose_srv_test_conf.pb.txt")
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/conf/localization" TYPE FILE FILES "/project/hnoa/src/localization/hx_slam_core/conf//semantic_local_mapping_cfg.pb.txt")
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/conf/localization" TYPE FILE FILES "/project/hnoa/src/localization/hx_slam_core/conf//slm_output_test_cfg.pb.txt")
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/conf/localization" TYPE FILE FILES "/project/hnoa/src/localization/hx_slam_core/conf//world_model_cfg.pb.txt")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for each subdirectory.
  include("/project/hnoa/lxl_ws/src/localization/hx_slam_core/proto/cmake_install.cmake")
  include("/project/hnoa/lxl_ws/src/localization/hx_slam_core/lidar_undistort/cmake_install.cmake")
  include("/project/hnoa/lxl_ws/src/localization/hx_slam_core/pose_service/cmake_install.cmake")
  include("/project/hnoa/lxl_ws/src/localization/hx_slam_core/motion_model/cmake_install.cmake")
  include("/project/hnoa/lxl_ws/src/localization/hx_slam_core/lidar_odometry/cmake_install.cmake")
  include("/project/hnoa/lxl_ws/src/localization/hx_slam_core/fusion_localization/cmake_install.cmake")
  include("/project/hnoa/lxl_ws/src/localization/hx_slam_core/semantic_local_mapping/cmake_install.cmake")
  include("/project/hnoa/lxl_ws/src/localization/hx_slam_core/wm_postprocess/cmake_install.cmake")
  include("/project/hnoa/lxl_ws/src/localization/hx_slam_core/world_model/cmake_install.cmake")
  include("/project/hnoa/lxl_ws/src/localization/hx_slam_core/crowdsourced_mapping/cmake_install.cmake")

endif()

