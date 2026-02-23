set(CMAKE_PREFIX_PATH /opt/gaea/deps/cmake ${CMAKE_PREFIX_PATH})
set(CMAKE_MODULE_PATH /opt/gaea/deps/cmake ${CMAKE_MODULE_PATH})

list(APPEND CMAKE_PREFIX_PATH ${BUILD_DIR}/share/cmake)
list(APPEND CMAKE_MODULE_PATH ${BUILD_DIR}/share/cmake)

# set(CMAKE_CXX_STANDARD 11)
# set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -std=c++11")

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -std=c++17")

set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -g -fPIC -fno-omit-frame-pointer")
add_compile_options(-Wno-unused-value -Wno-unused-parameter -Wno-unused-function -Wno-unused-variable -Wno-reorder)
add_compile_options(-Wno-dev)
message(STATUS "CMAKE_CXX_FLAGS=${CMAKE_CXX_FLAGS}")

if (EXISTS /opt/gaea/deps)
  include_directories(SYSTEM /opt/gaea/deps/include)
  link_directories(/opt/gaea/deps/lib)
endif()

execute_process(
    COMMAND uname -m
    OUTPUT_VARIABLE ARCHITECTURE
    OUTPUT_STRIP_TRAILING_WHITESPACE
)

# see here: https://github.com/PointCloudLibrary/pcl/issues/3680
# when this is fixed, we can remove the following 3 lines.
if(NOT DEFINED CMAKE_SUPPRESS_DEVELOPER_WARNINGS)
  set(CMAKE_SUPPRESS_DEVELOPER_WARNINGS 1 CACHE INTERNAL "No dev warnings")
endif()

message(STATUS "========================================================")

find_package(Python3 COMPONENTS Development)
if (Python3_INCLUDE_DIRS)
  set(GAEA_PYTHON3_VERSION python${Python3_VERSION_MAJOR}.${Python3_VERSION_MINOR})
endif()
set(PYTHON3_LIBRARIES ${Python3_LIBRARIES})
set(PYTHON3_INCLUDE_DIRS ${Python3_INCLUDE_DIRS})

## ad-rss-lib
find_package(ad-rss-lib REQUIRED)
get_target_property(ad-rss-lib_LIBRARIES ad-rss-lib LOCATION)
get_target_property(ad-rss-lib_INCLUDE_DIR ad-rss-lib INTERFACE_INCLUDE_DIRECTORIES)
include_directories(BEFORE SYSTEM ${ad-rss-lib_INCLUDE_DIR})
message(STATUS "Found ad-rss-lib: ${ad-rss-lib_FOUND}, include: ${ad-rss-lib_INCLUDE_DIR}, lib: ${ad-rss-lib_LIBRARIES}")


## gflags
find_package(gflags REQUIRED)
include_directories(BEFORE SYSTEM ${GFLAGS_INCLUDE_DIRS})
link_directories(${GFLAGS_LIBRARY_DIR})
message(STATUS "Found gflags: ${gflags_FOUND}, include: ${gflags_INCLUDE_DIR}, lib: ${gflags_LIBRARIES}")

## glog
find_package(glog REQUIRED)
include_directories(BEFORE SYSTEM ${GLOG_INCLUDE_DIRS})
message(STATUS "Found glog: ${glog_FOUND}. use glog::glog")

# google benchmark
find_package(benchmark REQUIRED)
message(STATUS "Found benchmark: ${benchmark_FOUND}. try benchmark::benchmark")

# google test
find_package(GTest REQUIRED)
message(STATUS "Found GTest: ${GTest_FOUND}. try GTest::gtest")

message(STATUS "========================================================")

# boost
find_package(Boost COMPONENTS thread REQUIRED )
include_directories(BEFORE SYSTEM ${Boost_INCLUDE_DIRS})
message(STATUS "Found Boost: ${Boost_FOUND}, include: ${Boost_INCLUDE_DIRS}")

# openssl
find_package(OpenSSL REQUIRED)
message(STATUS "Found OpenSSL:${OPENSSL_FOUND}. include: ${OPENSSL_INCLUDE_DIR}, lib: ${OPENSSL_LIBRARIES}")

# OSQP
find_package(OSQP REQUIRED)
message(STATUS "Found OSQP:${OSQP_FOUND}. try use osqp::osqp")

# proj
find_package(PROJ 7.1 REQUIRED)
message(STATUS "Found PROJ:${PROJ_FOUND}. include: ${PROJ_INCLUDE_DIR}, lib: ${PROJ_LIBRARIES}")

# protobuf
find_package(Protobuf REQUIRED)
message(STATUS "Found Protobuf:${Protobuf_FOUND}. include: ${Protobuf_INCLUDE_DIR}, lib: ${Protobuf_LIBRARIES}")

# OpenCV 
find_package(OpenCV REQUIRED)
message(STATUS "Found OpenCV:${OpenCV_FOUND}. include: ${OpenCV_INCLUDE_DIRS}, lib: ${OpenCV_LIBS}")

# nlohmann json is header only
set(NLOHMANN_JSON_FOUND 1)
set(NLOHMANN_JSON_INCLUDE_DIR "/opt/gaea/deps/include/")

# eigen3
find_package(Eigen3 REQUIRED)
include_directories(BEFORE SYSTEM ${EIGEN3_INCLUDE_DIRS})
message(STATUS "Found Eigen3 ${Eigen3_FOUND}. include:${EIGEN3_INCLUDE_DIR} : ${EIGEN3_INCLUDE_DIRS}")

# ceres
# set(EIGEN_INCLUDE_DIR ${EIGEN3_INCLUDE_DIRS})
find_package(Ceres REQUIRED)
message(STATUS "Found Ceres: ${Ceres_FOUND}. include: ${CERES_INCLUDE_DIRS}, lib: ${CERES_LIBRARIES}")

# yaml-cpp
find_package(yaml-cpp REQUIRED)
message(STATUS "Found yaml-cpp:${yaml-cpp_FOUND}.")

# absl
find_package(absl REQUIRED)
message(STATUS "Found absl:${absl_FOUND}. try absl::strings")

# FastRTPS
find_package(FastRTPS REQUIRED)
message(STATUS "Found FastRTPS:${FastRTPS_FOUND}. include: ${FASTRTPS_INCLUDE_DIRS}, lib: ${FASTRTPS_LIBRARIES}")

message(STATUS "========================================================")

# adolc
set(ADOLC_FOUND 1)
set(ADOLC_INCLUDE_DIRS "/usr/include/adolc")
set(ADOLC_LIBRARIES "/usr/lib/${ARCHITECTURE}-linux-gnu/libadolc.so")
message(STATUS "Found ADOLC: ${ADOLC_FOUND}. include: ${ADOLC_INCLUDE_DIRS}, lib: ${ADOLC_LIBRARIES}")

# tinyxml2
# find_package(TinyXML2 REQUIRED)
set(TINYXML2_FOUND 1)
set(TINYXML2_INCLUDE_DIRS "/usr/include")
set(TINYXML2_LIBRARIES "/usr/lib/${ARCHITECTURE}-linux-gnu/libtinyxml2.so")
message(STATUS "Found TinyXML2: ${TINYXML2_FOUND}. include: ${TINYXML2_INCLUDE_DIRS}, lib: ${TINYXML2_LIBRARIES}")

# uuid
# find_package(uuid REQUIRED)
set(UUID_FOUND 1)
set(UUID_INCLUDE_DIRS "/usr/include")
set(UUID_LIBRARIES "/lib/${ARCHITECTURE}-linux-gnu/libuuid.so.1")
message(STATUS "Found uuid: ${UUID_FOUND}. include: ${UUID_INCLUDE_DIRS}, lib: ${UUID_LIBRARIES}")

# ncurses
find_package(Curses REQUIRED)
message(STATUS "Found ncurses:${CURSES_FOUND}. include: ${CURSES_INCLUDE_DIR}, lib: ${CURSES_LIBRARIES}")

# ipopt
# find_package(ipopt REQUIRED)
set(IPOPT_FOUND 1)
set(IPOPT_INCLUDE_DIRS "/usr/include")
set(IPOPT_LIBRARIES "/usr/lib/libipopt.so")
message(STATUS "Found ipopt: ${IPOPT_FOUND}. include: ${IPOPT_INCLUDE_DIRS}, lib: ${IPOPT_LIBRARIES}")

# pcl
find_package(PCL 1.10 QUIET REQUIRED)
message(STATUS "Found PCL: ${PCL_FOUND}. include: ${PCL_INCLUDE_DIRS}, lib: ${PCL_LIBRARIES}")

message(STATUS "========================================================")

message(STATUS "Gaea base find deps done")



# =========================================
# special install file
function(special_install_file SEARCH_PATH FILE_POSTFIX DESTINATION RECURSE)
  if (NOT SEARCH_PATH)
    message(FATAL_ERROR "SEARCH_PATH must be specified.")
  endif()

  if (NOT DESTINATION)
    message(FATAL_ERROR "DESTINATION must be specified.")
  endif()

  if (NOT FILE_POSTFIX)
    message(FATAL_ERROR "FILE_POSTFIX must be specified.")
  endif()

  if (NOT RECURSE)
    file(GLOB SPECIAL_FILES LIST_DIRECTORIES false "${SEARCH_PATH}/*${FILE_POSTFIX}")
  else()
    file(GLOB_RECURSE SPECIAL_FILES LIST_DIRECTORIES false "${SEARCH_PATH}/*${FILE_POSTFIX}")
  endif()

  message(DEBUG " FILES: ${SPECIAL_FILES}")
  foreach(SPECIAL_FILE ${SPECIAL_FILES})
    get_filename_component(FILENAME ${SPECIAL_FILE} NAME)
    install(FILES ${SPECIAL_FILE} DESTINATION ${DESTINATION})
    message(DEBUG "Installing ${FILENAME} to ${DESTINATION}")
  endforeach()
endfunction()

function(load_special_install_args)

  set(OPTIONS RECURSE)
  set(ONE_VALUE_ARGS SEARCH_PATH DESTINATION)
  set(MULTI_VALUE_ARGS)
  
  cmake_parse_arguments(PARSE_ARG
    "${OPTIONS}"
    "${ONE_VALUE_ARGS}"
    "${MULTI_VALUE_ARGS}"
    ${ARGN}
  )

  message(DEBUG "PARSE_ARG_SEARCH_PATH: ${PARSE_ARG_SEARCH_PATH}")
  message(DEBUG "PARSE_ARG_DESTINATION: ${PARSE_ARG_DESTINATION}")
  message(DEBUG "PARSE_ARG_RECURSE: ${PARSE_ARG_RECURSE}")

  set(PARSE_ARG_SEARCH_PATH "${PARSE_ARG_SEARCH_PATH}" PARENT_SCOPE)
  set(PARSE_ARG_DESTINATION "${PARSE_ARG_DESTINATION}" PARENT_SCOPE)
  set(PARSE_ARG_RECURSE "${PARSE_ARG_RECURSE}" PARENT_SCOPE)

endfunction(load_special_install_args)

function(clear_special_install_args)

  unset(PARSE_ARG_SEARCH_PATH CACHE)
  unset(PARSE_ARG_DESTINATION CACHE)
  unset(PARSE_ARG_RECURSE CACHE)
  
endfunction(clear_special_install_args)

# install dag
function(install_dag)
  load_special_install_args(${ARGN})
  set(PARSE_ARG_DESTINATION "dag" CACHE STRING "destination for dag install")

  special_install_file(${PARSE_ARG_SEARCH_PATH} "dag" ${PARSE_ARG_DESTINATION} ${PARSE_ARG_RECURSE})

  clear_special_install_args()
endfunction(install_dag)

# install launch
function(install_launch)
  load_special_install_args(${ARGN})
  set(PARSE_ARG_DESTINATION "launch" CACHE STRING "destination for launch install")

  special_install_file(${PARSE_ARG_SEARCH_PATH} "launch" ${PARSE_ARG_DESTINATION} ${PARSE_ARG_RECURSE})

  clear_special_install_args()
endfunction(install_launch)

# install pb_conf
function(install_pb_conf)
  load_special_install_args(${ARGN})
  set(PARSE_ARG_DESTINATION "conf/${PROJECT_NAME}" CACHE STRING "destination for pb_conf install")

  special_install_file(${PARSE_ARG_SEARCH_PATH} "pb.txt" ${PARSE_ARG_DESTINATION} ${PARSE_ARG_RECURSE})

  clear_special_install_args()
endfunction(install_pb_conf)

# install flagfile
function(install_flagfile)
  load_special_install_args(${ARGN})
  set(PARSE_ARG_DESTINATION "conf/${PROJECT_NAME}" CACHE STRING "destination for flagfile install")

  special_install_file(${PARSE_ARG_SEARCH_PATH} "flagfile.conf" ${PARSE_ARG_DESTINATION} ${PARSE_ARG_RECURSE})
  special_install_file(${PARSE_ARG_SEARCH_PATH} "flagfile.txt" ${PARSE_ARG_DESTINATION} ${PARSE_ARG_RECURSE})

  clear_special_install_args()
endfunction(install_flagfile)