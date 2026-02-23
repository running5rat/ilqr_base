# CMake generated Testfile for 
# Source directory: /project/hnoa/src/localization/hx_slam_common/slam_common/unit_test
# Build directory: /project/hnoa/lxl_ws/src/localization/hx_slam_common/slam_common/unit_test
# 
# This file includes the relevant testing commands required for 
# testing this directory and lists subdirectories to be tested as well.
add_test(common_math_test "/math_test")
set_tests_properties(common_math_test PROPERTIES  _BACKTRACE_TRIPLES "/project/hnoa/src/localization/hx_slam_common/slam_common/unit_test/CMakeLists.txt;3;add_test;/project/hnoa/src/localization/hx_slam_common/slam_common/unit_test/CMakeLists.txt;0;")
add_test(common_common_test "/common_test")
set_tests_properties(common_common_test PROPERTIES  _BACKTRACE_TRIPLES "/project/hnoa/src/localization/hx_slam_common/slam_common/unit_test/CMakeLists.txt;9;add_test;/project/hnoa/src/localization/hx_slam_common/slam_common/unit_test/CMakeLists.txt;0;")
add_test(common_algebra_test "/algebra_test")
set_tests_properties(common_algebra_test PROPERTIES  _BACKTRACE_TRIPLES "/project/hnoa/src/localization/hx_slam_common/slam_common/unit_test/CMakeLists.txt;14;add_test;/project/hnoa/src/localization/hx_slam_common/slam_common/unit_test/CMakeLists.txt;0;")
add_test(common_geometry_test "/geometry_test")
set_tests_properties(common_geometry_test PROPERTIES  _BACKTRACE_TRIPLES "/project/hnoa/src/localization/hx_slam_common/slam_common/unit_test/CMakeLists.txt;18;add_test;/project/hnoa/src/localization/hx_slam_common/slam_common/unit_test/CMakeLists.txt;0;")
add_test(common_evaluation_test "/evaluation_test")
set_tests_properties(common_evaluation_test PROPERTIES  _BACKTRACE_TRIPLES "/project/hnoa/src/localization/hx_slam_common/slam_common/unit_test/CMakeLists.txt;22;add_test;/project/hnoa/src/localization/hx_slam_common/slam_common/unit_test/CMakeLists.txt;0;")
add_test(common_eigen_test "/eigen_test")
set_tests_properties(common_eigen_test PROPERTIES  _BACKTRACE_TRIPLES "/project/hnoa/src/localization/hx_slam_common/slam_common/unit_test/CMakeLists.txt;26;add_test;/project/hnoa/src/localization/hx_slam_common/slam_common/unit_test/CMakeLists.txt;0;")
add_test(common_kinematics_test "/kinematics_test")
set_tests_properties(common_kinematics_test PROPERTIES  _BACKTRACE_TRIPLES "/project/hnoa/src/localization/hx_slam_common/slam_common/unit_test/CMakeLists.txt;40;add_test;/project/hnoa/src/localization/hx_slam_common/slam_common/unit_test/CMakeLists.txt;0;")
add_test(common_thread_test "/thread_test")
set_tests_properties(common_thread_test PROPERTIES  _BACKTRACE_TRIPLES "/project/hnoa/src/localization/hx_slam_common/slam_common/unit_test/CMakeLists.txt;45;add_test;/project/hnoa/src/localization/hx_slam_common/slam_common/unit_test/CMakeLists.txt;0;")
add_test(gnss_util_test "/gnss_util_test")
set_tests_properties(gnss_util_test PROPERTIES  _BACKTRACE_TRIPLES "/project/hnoa/src/localization/hx_slam_common/slam_common/unit_test/CMakeLists.txt;52;add_test;/project/hnoa/src/localization/hx_slam_common/slam_common/unit_test/CMakeLists.txt;0;")
add_test(enu_transformater_test "/enu_transformater_test")
set_tests_properties(enu_transformater_test PROPERTIES  _BACKTRACE_TRIPLES "/project/hnoa/src/localization/hx_slam_common/slam_common/unit_test/CMakeLists.txt;59;add_test;/project/hnoa/src/localization/hx_slam_common/slam_common/unit_test/CMakeLists.txt;0;")
add_test(coordinate_test "/coordinate_test")
set_tests_properties(coordinate_test PROPERTIES  _BACKTRACE_TRIPLES "/project/hnoa/src/localization/hx_slam_common/slam_common/unit_test/CMakeLists.txt;63;add_test;/project/hnoa/src/localization/hx_slam_common/slam_common/unit_test/CMakeLists.txt;0;")
add_test(foxglove_test "/foxglove_test")
set_tests_properties(foxglove_test PROPERTIES  _BACKTRACE_TRIPLES "/project/hnoa/src/localization/hx_slam_common/slam_common/unit_test/CMakeLists.txt;69;add_test;/project/hnoa/src/localization/hx_slam_common/slam_common/unit_test/CMakeLists.txt;0;")
add_test(yaml_test "/yaml_test")
set_tests_properties(yaml_test PROPERTIES  _BACKTRACE_TRIPLES "/project/hnoa/src/localization/hx_slam_common/slam_common/unit_test/CMakeLists.txt;75;add_test;/project/hnoa/src/localization/hx_slam_common/slam_common/unit_test/CMakeLists.txt;0;")
subdirs("io_test")
