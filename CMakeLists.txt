cmake_minimum_required(VERSION 3.25)
cmake_path(IS_PREFIX CMAKE_SOURCE_DIR "${CMAKE_BINARY_DIR}" NORMALIZE in_source)
if(in_source)
    message(FATAL_ERROR "请使用工程外构建目录")
endif()

project(AsterServer VERSION 0.1.0 LANGUAGES CXX)
if(NOT WIN32 OR NOT MSVC OR NOT MSVC_TOOLSET_VERSION EQUAL 143
   OR NOT MSVC_CXX_ARCHITECTURE_ID STREQUAL "x64" OR NOT CMAKE_GENERATOR STREQUAL "Ninja")
    message(FATAL_ERROR "需要 Windows x64、MSVC v143 和 Ninja，当前架构 ${MSVC_CXX_ARCHITECTURE_ID}")
endif()
if(NOT CMAKE_BUILD_TYPE MATCHES "^(Debug|Release)$")
    message(FATAL_ERROR "请使用 Debug 或 Release 预设")
endif()

# 中文 MSVC 的 /showIncludes 输出可能被 CMake 按系统代码页二次转码。
# 直接采集编译器原始前缀，让 Ninja 能识别头文件依赖。
set(probe "${CMAKE_CURRENT_BINARY_DIR}/CMakeFiles/aster-includes")
file(MAKE_DIRECTORY "${probe}")
file(WRITE "${probe}/probe.h" "")
file(WRITE "${probe}/probe.cpp" "#include \"probe.h\"\n")
execute_process(COMMAND "${CMAKE_CXX_COMPILER}" /nologo /Zs /showIncludes probe.cpp
    WORKING_DIRECTORY "${probe}" OUTPUT_VARIABLE includes ERROR_VARIABLE diagnostics
    ENCODING NONE COMMAND_ERROR_IS_FATAL ANY)
string(REGEX MATCH "[^\r\n]+: +" prefix "${includes}${diagnostics}")
if(NOT prefix)
    message(FATAL_ERROR "无法识别 MSVC 头文件依赖前缀")
endif()
set(CMAKE_CL_SHOWINCLUDES_PREFIX "${prefix}")

option(BUILD_TESTING "构建离线测试" OFF)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/bin")

function(aster_configure_target target)
    set_target_properties(${target} PROPERTIES
        CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO
        MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>DLL")
    target_compile_options(${target} PRIVATE /utf-8 /W4 /permissive- /Zc:__cplusplus)
    target_compile_definitions(${target} PRIVATE NOMINMAX WIN32_LEAN_AND_MEAN)
    get_property(header_directories GLOBAL PROPERTY ASTER_INCLUDE_DIRECTORIES)
    list(REMOVE_DUPLICATES header_directories)
    target_include_directories(${target} PRIVATE "${PROJECT_SOURCE_DIR}/src" ${header_directories})
    target_link_libraries(${target} PRIVATE AsterDependency::drogon AsterDependency::ctpHeaders AsterDependency::ctpMd)
    add_dependencies(${target} AsterRuntime)
endfunction()

add_subdirectory(thirdparty)
add_subdirectory(src)
if(BUILD_TESTING)
    enable_testing()
    add_subdirectory(tests)
endif()
