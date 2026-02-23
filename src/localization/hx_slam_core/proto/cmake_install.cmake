# Install script for directory: /project/hnoa/src/localization/hx_slam_core/proto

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
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/./include/localization/hx_slam_core/proto" TYPE FILE FILES "/project/hnoa/lxl_ws/generated/cpp/localization/hx_slam_core/proto/crowdsourced_mapping_cfg.pb.h")
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/./include/localization/hx_slam_core/proto" TYPE FILE FILES "/project/hnoa/lxl_ws/generated/cpp/localization/hx_slam_core/proto/fusion_loc_conf.pb.h")
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/./include/localization/hx_slam_core/proto" TYPE FILE FILES "/project/hnoa/lxl_ws/generated/cpp/localization/hx_slam_core/proto/inno_compensator_conf.pb.h")
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/./include/localization/hx_slam_core/proto" TYPE FILE FILES "/project/hnoa/lxl_ws/generated/cpp/localization/hx_slam_core/proto/lane_mapping_cfg.pb.h")
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/./include/localization/hx_slam_core/proto" TYPE FILE FILES "/project/hnoa/lxl_ws/generated/cpp/localization/hx_slam_core/proto/pose_service_conf.pb.h")
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/./include/localization/hx_slam_core/proto" TYPE FILE FILES "/project/hnoa/lxl_ws/generated/cpp/localization/hx_slam_core/proto/pose_srv_test_conf.pb.h")
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/./include/localization/hx_slam_core/proto" TYPE FILE FILES "/project/hnoa/lxl_ws/generated/cpp/localization/hx_slam_core/proto/semantic_local_mapping_cfg.pb.h")
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/./include/localization/hx_slam_core/proto" TYPE FILE FILES "/project/hnoa/lxl_ws/generated/cpp/localization/hx_slam_core/proto/slm_output_test_cfg.pb.h")
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/./include/localization/hx_slam_core/proto" TYPE FILE FILES "/project/hnoa/lxl_ws/generated/cpp/localization/hx_slam_core/proto/world_model_cfg.pb.h")
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/./python/localization/hx_slam_core/proto" TYPE FILE FILES "/project/hnoa/lxl_ws/generated/python/localization/hx_slam_core/proto/crowdsourced_mapping_cfg_pb2.py")
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/./python/localization/hx_slam_core/proto" TYPE FILE FILES "/project/hnoa/lxl_ws/generated/python/localization/hx_slam_core/proto/fusion_loc_conf_pb2.py")
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/./python/localization/hx_slam_core/proto" TYPE FILE FILES "/project/hnoa/lxl_ws/generated/python/localization/hx_slam_core/proto/inno_compensator_conf_pb2.py")
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/./python/localization/hx_slam_core/proto" TYPE FILE FILES "/project/hnoa/lxl_ws/generated/python/localization/hx_slam_core/proto/lane_mapping_cfg_pb2.py")
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/./python/localization/hx_slam_core/proto" TYPE FILE FILES "/project/hnoa/lxl_ws/generated/python/localization/hx_slam_core/proto/pose_service_conf_pb2.py")
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/./python/localization/hx_slam_core/proto" TYPE FILE FILES "/project/hnoa/lxl_ws/generated/python/localization/hx_slam_core/proto/pose_srv_test_conf_pb2.py")
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/./python/localization/hx_slam_core/proto" TYPE FILE FILES "/project/hnoa/lxl_ws/generated/python/localization/hx_slam_core/proto/semantic_local_mapping_cfg_pb2.py")
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/./python/localization/hx_slam_core/proto" TYPE FILE FILES "/project/hnoa/lxl_ws/generated/python/localization/hx_slam_core/proto/slm_output_test_cfg_pb2.py")
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/./python/localization/hx_slam_core/proto" TYPE FILE FILES "/project/hnoa/lxl_ws/generated/python/localization/hx_slam_core/proto/world_model_cfg_pb2.py")
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/./proto/localization/hx_slam_core/proto" TYPE FILE FILES "/project/hnoa/src/localization/hx_slam_core/proto/crowdsourced_mapping_cfg.proto")
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/./proto/localization/hx_slam_core/proto" TYPE FILE FILES "/project/hnoa/src/localization/hx_slam_core/proto/fusion_loc_conf.proto")
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/./proto/localization/hx_slam_core/proto" TYPE FILE FILES "/project/hnoa/src/localization/hx_slam_core/proto/inno_compensator_conf.proto")
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/./proto/localization/hx_slam_core/proto" TYPE FILE FILES "/project/hnoa/src/localization/hx_slam_core/proto/lane_mapping_cfg.proto")
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/./proto/localization/hx_slam_core/proto" TYPE FILE FILES "/project/hnoa/src/localization/hx_slam_core/proto/pose_service_conf.proto")
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/./proto/localization/hx_slam_core/proto" TYPE FILE FILES "/project/hnoa/src/localization/hx_slam_core/proto/pose_srv_test_conf.proto")
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/./proto/localization/hx_slam_core/proto" TYPE FILE FILES "/project/hnoa/src/localization/hx_slam_core/proto/semantic_local_mapping_cfg.proto")
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/./proto/localization/hx_slam_core/proto" TYPE FILE FILES "/project/hnoa/src/localization/hx_slam_core/proto/slm_output_test_cfg.proto")
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/./proto/localization/hx_slam_core/proto" TYPE FILE FILES "/project/hnoa/src/localization/hx_slam_core/proto/world_model_cfg.proto")
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  if(EXISTS "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/liblocalization_hx_slam_core_proto.so" AND
     NOT IS_SYMLINK "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/liblocalization_hx_slam_core_proto.so")
    file(RPATH_CHECK
         FILE "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/liblocalization_hx_slam_core_proto.so"
         RPATH "")
  endif()
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib" TYPE SHARED_LIBRARY FILES "/project/hnoa/lxl_ws/src/localization/hx_slam_core/proto/liblocalization_hx_slam_core_proto.so")
  if(EXISTS "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/liblocalization_hx_slam_core_proto.so" AND
     NOT IS_SYMLINK "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/liblocalization_hx_slam_core_proto.so")
    file(RPATH_CHANGE
         FILE "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/liblocalization_hx_slam_core_proto.so"
         OLD_RPATH "/opt/gaea/deps/lib:/usr/local/cuda/lib64:"
         NEW_RPATH "")
    if(CMAKE_INSTALL_DO_STRIP)
      execute_process(COMMAND "/usr/bin/strip" "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/liblocalization_hx_slam_core_proto.so")
    endif()
  endif()
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
endif()

