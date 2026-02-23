cmake_minimum_required(VERSION 3.10)

project(slt_plan VERSION 0.1.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_BUILD_TYPE "Release")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O3")
message(STATUS "C++ Standard: ${CMAKE_CXX_STANDARD}")
# loading third party
include(${CMAKE_CURRENT_SOURCE_DIR}/.ci/cmake/GaeaConfig.cmake)
# loading gaea messages
include(${CMAKE_CURRENT_SOURCE_DIR}/.deps/cmake/FindRinaMessages.cmake)
# loading gaeart
include(${CMAKE_CURRENT_SOURCE_DIR}/.deps/cmake/FindGaeaRT.cmake)
# loading ads_common
include(${CMAKE_CURRENT_SOURCE_DIR}/.deps/cmake/FindAdsCommon.cmake)
# loading protoc methods
include(${CMAKE_CURRENT_SOURCE_DIR}/.ci/cmake/GenerateProtoFile.cmake)
find_package(yaml-cpp REQUIRED)
message(STATUS "C++ Standard2: ${CMAKE_CXX_STANDARD}")
message(STATUS "C++ Compiler: ${CMAKE_CXX_COMPILER}")
message(STATUS "C++ Compiler Version: ${CMAKE_CXX_COMPILER_VERSION}")
aux_source_directory(${CMAKE_CURRENT_SOURCE_DIR}/src SRC_LIST1)
aux_source_directory(${CMAKE_CURRENT_SOURCE_DIR}/src/foxglove SRC_LIST2)

add_library(SLTPlan SHARED ${SRC_LIST1} ${SRC_LIST2})
# message(STATUS "C++ Standard3: ${CMAKE_CXX_STANDARD}")
# message(STATUS "C++ Compiler: ${CMAKE_CXX_COMPILER}")
# message(STATUS "C++ Compiler Version: ${CMAKE_CXX_COMPILER_VERSION}")
target_include_directories(SLTPlan PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${GAEA_INCLUDE_DIR}
    ${OpenCV_INCLUDE_DIRS}
    ${rina_messages_common_INCLUDE_DIR}
    ${rina_messages_foxglove_INCLUDE_DIR}
    
)
target_link_libraries(SLTPlan PUBLIC
    ${GAEA_LIBRARIES}
    ${OpenCV_LIBS}
    ${rina_messages_common_LIBRARIES}
    ${rina_messages_foxglove_LIBRARIES}
    ${ads_common_configs_LIBRARIES}
    yaml-cpp
)
target_compile_definitions(SLTPlan PUBLIC USE_BOOST_ASIO BRIEF_LOG=0)

file(GLOB_RECURSE DAG_FILES "${CMAKE_CURRENT_SOURCE_DIR}/dag/*.dag")
install(FILES ${DAG_FILES} DESTINATION ./dag)
install(TARGETS SLTPlan DESTINATION lib)
install(DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/conf/" DESTINATION ./conf/pnc/planning)
# set(
#     SUBMODULES
#     # pncsim
#     # camera_kit
#     foxglove_websocket
#     # edr
#     # sys_mon
#     # sys_check
# )

# # check whether camera_kit in SUBMODULES
# # list(FIND SUBMODULES "camera_kit" INDEX)

# # if(${INDEX} GREATER -1)
# #     if( ${ARCHITECTURE} STREQUAL "x86_64")
# #         list(FILTER SUBMODULES EXCLUDE REGEX "camera_kit")
# #     else()
# #         # loading multimedia
# #         include(${PROJECT_SOURCE_DIR}/.deps/cmake/FindGaeaMultimedia.cmake)
# #     endif()
# # endif()

# # # single submodule
# foreach(submodule ${SUBMODULES})
#     add_subdirectory(src/ads_tools/${submodule})
# endforeach()

# # # multi submodules
# # set(
# #     SUBMODULES
# #     xxx
# #     yyy
# # )

# # foreach(submodule ${SUBMODULES})
# #     add_subdirectory(src/{CMAKE_PROJECT_NAME}/${submodule})
# # endforeach()

# # packing header files
# file (GLOB_RECURSE HEADER_FILES "${CMAKE_SOURCE_DIR}/src/${CMAKE_PROJECT_NAME}/*.h")

# foreach(header_file ${HEADER_FILES})
#     file(RELATIVE_PATH relative_header ${CMAKE_SOURCE_DIR}/src/ ${header_file})
#     get_filename_component(relative_dir ${relative_header} DIRECTORY)
#     install(FILES ${header_file} DESTINATION ./include/${relative_dir})
# endforeach()

# install(SCRIPT CODE "EXECUTE_PROCESS(COMMAND ${PROJECT_SOURCE_DIR}/.ci/cmake_hooks.sh)")
