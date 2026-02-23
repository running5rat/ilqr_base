find_package(Protobuf REQUIRED)
message(STATUS "Using protobuf ${Protobuf_VERSION}")
if(NOT PROTO_OUT_DIR_ROOT)
    set(PROTO_OUT_DIR_ROOT "${CMAKE_BINARY_DIR}/generated")
    message(STATUS "use default protoc out path: ${PROTO_OUT_DIR_ROOT}" )
endif()
execute_process(COMMAND mkdir -p ${PROTO_OUT_DIR_ROOT})

set(PROTO_OUT_DIR_ROOT_CPP "${PROTO_OUT_DIR_ROOT}/cpp")
set(PROTO_OUT_DIR_ROOT_PYTHON "${PROTO_OUT_DIR_ROOT}/python")

execute_process(COMMAND mkdir -p ${PROTO_OUT_DIR_ROOT_CPP} RESULT_VARIABLE result)
if(result)
message(ERROR " faild create cpp folder for protoc: ${result}")
endif()

execute_process(COMMAND mkdir -p ${PROTO_OUT_DIR_ROOT_PYTHON} RESULT_VARIABLE result)
if(result)
message(ERROR " faild create python folder for protoc: ${result}")
endif()

if(NOT EXTERNAL_PB_FILE_ROOT)
    set(EXTERNAL_PB_FILE_ROOT "${PROJECT_SOURCE_DIR}/.deps/proto")
    message(STATUS "use default proto external path: ${EXTERNAL_PB_FILE_ROOT}" )
endif()


function(generate_cpp_pb_file proto_root_dir proto_dir_rel pb_out_file_var)
    set(pb_dir_abs ${proto_root_dir}/${proto_dir_rel})
    set(pb_out_files)

    foreach(external_pb_file_dir ${EXTERNAL_PB_FILE_DIRS})
        file(RELATIVE_PATH relative_path ${external_pb_file_dir}/../ ${EXTERNAL_PB_FILE_ROOT})
        message(INFO " external_pb_file_dir ${external_pb_file_dir}")
        message(INFO " relative_path ${relative_path}")
        if ("${relative_path}" STREQUAL ".." OR "${relative_path}" MATCHES "^\\.\\.")
            get_filename_component(dir_name ${external_pb_file_dir} NAME_WE)
            execute_process(COMMAND ln -sf ${external_pb_file_dir} ./ WORKING_DIRECTORY ${EXTERNAL_PB_FILE_ROOT})
        endif ()
    endforeach()
        
    file(GLOB proto_files ${pb_dir_abs}/*.proto)
    foreach(proto_file ${proto_files})
        message(INFO " protoc process " ${proto_file})

        get_filename_component(pb_file_name ${proto_file} NAME_WE)
        set(cur_out_file ${PROTO_OUT_DIR_ROOT_CPP}/${proto_dir_rel}/${pb_file_name}.pb.cc)
        # set(pb_out_files ${pb_out_files} ${cur_out_file})
        list(APPEND pb_out_files ${cur_out_file})

        execute_process(COMMAND ${PROTOBUF_PROTOC_EXECUTABLE}  --proto_path "${proto_root_dir}"  --proto_path "${PROJECT_SOURCE_DIR}/.deps/proto"  --cpp_out ${PROTO_OUT_DIR_ROOT_CPP} ${proto_file} RESULT_VARIABLE result )
        if(result)
        message(ERROR " faild generate proto to cpp: ${result}")
        endif()
        
        execute_process(COMMAND ${PROTOBUF_PROTOC_EXECUTABLE}  --proto_path "${proto_root_dir}"  --proto_path "${PROJECT_SOURCE_DIR}/.deps/proto"  --python_out ${PROTO_OUT_DIR_ROOT_PYTHON} ${proto_file} RESULT_VARIABLE result )
        if(result)
            message(ERROR " faild generate proto to python: ${result}")
        endif()
    endforeach(proto_file ${proto_files})

  set_source_files_properties(${pb_out_files} PROPERTIES GENERATED TRUE)
  set(${pb_out_file_var} ${pb_out_files} PARENT_SCOPE)
endfunction()

function(generate_cpp_pb_for_dirs proto_root_dir proto_dirs_rel proto_out_list_var)
    set(proto_out_list)
    foreach(proto_dir_rel ${${proto_dirs_rel}})
        generate_cpp_pb_file(${proto_root_dir} ${proto_dir_rel} out_files)
        list(APPEND proto_out_list ${out_files})
    endforeach()
    message(DEBUG " proto_out_list ${proto_out_list}")
    set(${proto_out_list_var} ${proto_out_list} PARENT_SCOPE)
endfunction()



function(traverse_install_with_path file_root install_distination file_list)    
    foreach(target_file ${file_list})
        file(RELATIVE_PATH relative_path ${file_root} ${target_file})
        get_filename_component(relative_dir ${relative_path} DIRECTORY)
        string(REPLACE "cyber/" "" adjusted_path ${relative_dir})
        message(INFO " install " ${target_file} " to " ./${install_distination}/${adjusted_path})
        install(FILES ${target_file} DESTINATION ./${install_distination}/${adjusted_path})
    endforeach()

endfunction()

function(install_proto_outs)

    set(OPTIONS )
    set(ONE_VALUE_ARGS PROTO_DIR_REF)
    set(MULTI_VALUE_ARGS)

    cmake_parse_arguments(PARSE_ARG
    "${OPTIONS}"
    "${ONE_VALUE_ARGS}"
    "${MULTI_VALUE_ARGS}"
    ${ARGN}
    )
    set(proto_dir_ref ${PARSE_ARG_PROTO_DIR_REF})

    file (GLOB_RECURSE ${PROJECT_NAME}_HEADER_FILES "${PROTO_OUT_DIR_ROOT_CPP}/${proto_dir_ref}/*.h")
    file (GLOB_RECURSE ${PROJECT_NAME}_PYTHON_FILES "${PROTO_OUT_DIR_ROOT_PYTHON}/${proto_dir_ref}/*.py")
    file (GLOB_RECURSE ${PROJECT_NAME}_PROTO_FILES "${PROJECT_SOURCE_DIR}/src/${proto_dir_ref}/*.proto")

    # message(INFO " files " ${${PROJECT_NAME}_PROTO_FILES})

    # set(${PROJECT_NAME}_HEADERS ${${PROJECT_NAME}_HEADER_FILES} PARENT_SCOPE)
    # set(${PROJECT_NAME}_PYTHONS ${${PROJECT_NAME}_PYTHON_FILES} PARENT_SCOPE)
    # set(${PROJECT_NAME}_PROTOS ${${PROJECT_NAME}_PROTO_FILES} PARENT_SCOPE)


    traverse_install_with_path(
        ${PROTO_OUT_DIR_ROOT_CPP}
        "include/"
        "${${PROJECT_NAME}_HEADER_FILES}"
    )
    traverse_install_with_path(
        ${PROTO_OUT_DIR_ROOT_PYTHON}
        "python"
        "${${PROJECT_NAME}_PYTHON_FILES}"
    )
    traverse_install_with_path(
        ${PROJECT_SOURCE_DIR}/src/
        "proto"
        "${${PROJECT_NAME}_PROTO_FILES}"
    )

endfunction()


message(STATUS "${CMAKE_CURRENT_LIST_FILE} loaded (PROTO_OUT_DIR_ROOT=${PROTO_OUT_DIR_ROOT})")