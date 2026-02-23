# Install script for directory: /project/hnoa/src/planning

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
  if(EXISTS "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/liblocalization_planning_on_refestimate_planning.so" AND
     NOT IS_SYMLINK "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/liblocalization_planning_on_refestimate_planning.so")
    file(RPATH_CHECK
         FILE "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/liblocalization_planning_on_refestimate_planning.so"
         RPATH "")
  endif()
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib" TYPE SHARED_LIBRARY FILES "/project/hnoa/lxl_ws/src/planning/liblocalization_planning_on_refestimate_planning.so")
  if(EXISTS "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/liblocalization_planning_on_refestimate_planning.so" AND
     NOT IS_SYMLINK "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/liblocalization_planning_on_refestimate_planning.so")
    file(RPATH_CHANGE
         FILE "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/liblocalization_planning_on_refestimate_planning.so"
         OLD_RPATH "/opt/gaea/deps/lib:/usr/local/cuda/lib64:/project/hnoa/lxl_ws/src/planning/planner:/project/hnoa/lxl_ws/src/planning/tasks:/project/hnoa/lxl_ws/src/planning/reference_line:/project/hnoa/lxl_ws/src/planning/scenarios:/project/hnoa/lxl_ws/src/planning/lane_mapping/algo:/project/hnoa/lxl_ws/src/planning/common/lane_change_decision:/project/hnoa/lxl_ws/src/planning/routing:/project/hnoa/lxl_ws/src/planning/decision_planner:/project/hnoa/lxl_ws/src/localization/hx_slam_core/semantic_local_mapping/slm_interface:/project/hnoa/lxl_ws/src/localization/hx_slam_core/wm_postprocess:/project/hnoa/lxl_ws/src/localization/hx_slam_core/semantic_local_mapping/algo:/project/hnoa/lxl_ws/src/planning/routing/association:/project/hnoa/lxl_ws/src/planning/semantic_map_manager:/project/hnoa/lxl_ws/src/planning/traffic_rules:/project/hnoa/lxl_ws/src/planning/common:/project/hnoa/lxl_ws/src/planning/math:/project/hnoa/lxl_ws/src/world_model:/project/hnoa/lxl_ws/src/planning/common/visualization:/project/hnoa/lxl_ws/src/localization/map_service:/project/hnoa/lxl_ws/src/localization/hx_slam_core/pose_service:/project/hnoa/lxl_ws/src/localization/hx_slam_common/slam_common:/project/hnoa/lxl_ws/src/localization/proto:/project/hnoa/lxl_ws/src/localization/hx_slam_core/proto:/project/hnoa/src/localization/map_service/libs/nerd_v2/x86_64:/project/hnoa/lxl_ws/src/planning/common/bp_common:/project/hnoa/lxl_ws/src/planning/proto:/project/hnoa/lxl_ws/src/planning/common/bp_common/thirdparty/ooqp:/project/hnoa/.deps/lib:"
         NEW_RPATH "")
    if(CMAKE_INSTALL_DO_STRIP)
      execute_process(COMMAND "/usr/bin/strip" "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/liblocalization_planning_on_refestimate_planning.so")
    endif()
  endif()
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  if(EXISTS "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/liblocalization_planning_component.so" AND
     NOT IS_SYMLINK "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/liblocalization_planning_component.so")
    file(RPATH_CHECK
         FILE "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/liblocalization_planning_component.so"
         RPATH "")
  endif()
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib" TYPE SHARED_LIBRARY FILES "/project/hnoa/lxl_ws/src/planning/liblocalization_planning_component.so")
  if(EXISTS "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/liblocalization_planning_component.so" AND
     NOT IS_SYMLINK "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/liblocalization_planning_component.so")
    file(RPATH_CHANGE
         FILE "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/liblocalization_planning_component.so"
         OLD_RPATH "/opt/gaea/deps/lib:/usr/local/cuda/lib64:/project/hnoa/lxl_ws/src/navi_websocket/proto:/project/hnoa/lxl_ws/src/planning/directorate:/project/hnoa/lxl_ws/src/planning/directorate/functions:/project/hnoa/lxl_ws/src/planning:/project/hnoa/lxl_ws/src/planning/planner:/project/hnoa/lxl_ws/src/planning/tasks:/project/hnoa/lxl_ws/src/planning/reference_line:/project/hnoa/lxl_ws/src/planning/scenarios:/project/hnoa/lxl_ws/src/planning/lane_mapping/algo:/project/hnoa/lxl_ws/src/localization/hx_slam_core/semantic_local_mapping/slm_interface:/project/hnoa/lxl_ws/src/localization/hx_slam_core/wm_postprocess:/project/hnoa/lxl_ws/src/localization/hx_slam_core/semantic_local_mapping/algo:/project/hnoa/lxl_ws/src/planning/common/lane_change_decision:/project/hnoa/lxl_ws/src/planning/routing:/project/hnoa/lxl_ws/src/planning/routing/association:/project/hnoa/lxl_ws/src/planning/decision_planner:/project/hnoa/lxl_ws/src/planning/semantic_map_manager:/project/hnoa/lxl_ws/src/planning/traffic_rules:/project/hnoa/lxl_ws/src/planning/common/visualization:/project/hnoa/lxl_ws/src/planning/common/bp_common:/project/hnoa/lxl_ws/src/planning/common/bp_common/thirdparty/ooqp:/project/hnoa/lxl_ws/src/planning/directorate/state_machine:/project/hnoa/lxl_ws/src/planning/common:/project/hnoa/lxl_ws/src/world_model:/project/hnoa/lxl_ws/src/localization/map_service:/project/hnoa/lxl_ws/src/localization/hx_slam_core/pose_service:/project/hnoa/lxl_ws/src/localization/hx_slam_common/slam_common:/project/hnoa/lxl_ws/src/localization/proto:/project/hnoa/lxl_ws/src/localization/hx_slam_core/proto:/project/hnoa/src/localization/map_service/libs/nerd_v2/x86_64:/project/hnoa/lxl_ws/src/planning/math:/project/hnoa/lxl_ws/src/planning/proto:/project/hnoa/.deps/lib:"
         NEW_RPATH "")
    if(CMAKE_INSTALL_DO_STRIP)
      execute_process(COMMAND "/usr/bin/strip" "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/lib/liblocalization_planning_component.so")
    endif()
  endif()
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/./dag" TYPE FILE FILES
    "/project/hnoa/src/planning/dag/manual_trigger.dag"
    "/project/hnoa/src/planning/dag/planning.dag"
    "/project/hnoa/src/planning/dag/refactored_noa.dag"
    )
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/./launch" TYPE FILE FILES
    "/project/hnoa/src/planning/launch/carla_sim.launch"
    "/project/hnoa/src/planning/launch/planning.launch"
    )
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/./conf/pnc/planning" TYPE DIRECTORY FILES "/project/hnoa/src/planning/conf/")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for each subdirectory.
  include("/project/hnoa/lxl_ws/src/planning/proto/cmake_install.cmake")
  include("/project/hnoa/lxl_ws/src/planning/common/cmake_install.cmake")
  include("/project/hnoa/lxl_ws/src/planning/constraint_checker/cmake_install.cmake")
  include("/project/hnoa/lxl_ws/src/planning/math/cmake_install.cmake")
  include("/project/hnoa/lxl_ws/src/planning/planner/cmake_install.cmake")
  include("/project/hnoa/lxl_ws/src/planning/reference_line/cmake_install.cmake")
  include("/project/hnoa/lxl_ws/src/planning/scenarios/cmake_install.cmake")
  include("/project/hnoa/lxl_ws/src/planning/tasks/cmake_install.cmake")
  include("/project/hnoa/lxl_ws/src/planning/traffic_rules/cmake_install.cmake")
  include("/project/hnoa/lxl_ws/src/planning/routing/cmake_install.cmake")
  include("/project/hnoa/lxl_ws/src/planning/lane_mapping/cmake_install.cmake")
  include("/project/hnoa/lxl_ws/src/planning/common/bp_common/cmake_install.cmake")
  include("/project/hnoa/lxl_ws/src/planning/common/lane_change_decision/cmake_install.cmake")
  include("/project/hnoa/lxl_ws/src/planning/common/visualization/cmake_install.cmake")
  include("/project/hnoa/lxl_ws/src/planning/semantic_map_manager/cmake_install.cmake")
  include("/project/hnoa/lxl_ws/src/planning/decision_planner/cmake_install.cmake")
  include("/project/hnoa/lxl_ws/src/planning/directorate/cmake_install.cmake")

endif()

