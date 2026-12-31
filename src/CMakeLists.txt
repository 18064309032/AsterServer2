function(aster_register_sources)
    foreach(file IN LISTS ARGN)
        file(REAL_PATH "${file}" path BASE_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}")
        cmake_path(IS_PREFIX PROJECT_SOURCE_DIR "${path}" NORMALIZE in_project)
        file(RELATIVE_PATH relative "${PROJECT_SOURCE_DIR}/src" "${path}")
        string(TOLOWER "${relative}" key)
        if(NOT in_project OR NOT EXISTS "${path}" OR IS_DIRECTORY "${path}"
           OR key MATCHES "^\\.\\./|(^|/)main\\.cpp$|test\\.cpp$" OR NOT key MATCHES "\\.(h|cpp)$")
            message(FATAL_ERROR "共享生产源码路径无效 ${path}")
        endif()
        get_property(keys GLOBAL PROPERTY ASTER_SOURCE_KEYS)
        if(key IN_LIST keys)
            message(FATAL_ERROR "重复登记生产源码 ${path}")
        endif()
        set_property(GLOBAL APPEND PROPERTY ASTER_SOURCE_KEYS "${key}")
        set_property(GLOBAL APPEND PROPERTY ASTER_SOURCES "${path}")
        if(key MATCHES "\\.h$")
            cmake_path(GET path PARENT_PATH header_directory)
            set_property(GLOBAL APPEND PROPERTY ASTER_INCLUDE_DIRECTORIES "${header_directory}")
        endif()
    endforeach()
endfunction()

add_executable(AsterServer)
aster_register_sources(
    astertypedef.h
    asterdate.h asterdate.cpp
    astertime.h astertime.cpp
    asterdatetime.h asterdatetime.cpp
    astererror.h astererror.cpp
    asterserverconfig.h asterserverconfig.cpp
    asterthreaddata.h asterthreaddata.cpp
    asterobject.h asterobject.cpp
    astereventdispatcher.h astereventdispatcher.cpp
    astereventloop.h astereventloop.cpp
    asterapplication.h asterapplication.cpp
    asterapplifecycle.h asterapplifecycle.cpp
)
add_subdirectory(calendar)
add_subdirectory(events)
add_subdirectory(engines)
add_subdirectory(ctp)
add_subdirectory(market)
add_subdirectory(instrument)
add_subdirectory(user)
add_subdirectory(account)
add_subdirectory(trade)
add_subdirectory(position)

get_property(shared GLOBAL PROPERTY ASTER_SOURCES)
target_sources(AsterServer PRIVATE main.cpp ${shared})
aster_configure_target(AsterServer)

set(template "${PROJECT_SOURCE_DIR}/config/asterserver.json")
set(config "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/config/asterserver.json")
if(NOT EXISTS "${config}")
    configure_file("${template}" "${config}" COPYONLY)
else()
    file(SHA256 "${template}" template_hash)
    file(SHA256 "${config}" config_hash)
    if(NOT template_hash STREQUAL config_hash)
        message(STATUS "已有运行配置与模板不同，已保留 ${config}")
    endif()
endif()
