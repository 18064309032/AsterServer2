cmake_minimum_required(VERSION 3.25)

project(AsterServer VERSION 0.1.0 LANGUAGES CXX)

if(NOT WIN32 OR NOT CMAKE_SIZEOF_VOID_P EQUAL 8)
    message(FATAL_ERROR "第三方 SDK 要求 Windows x64。")
endif()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(BUILD_TESTING "Build AsterServer unit tests" OFF)
if(BUILD_TESTING)
    enable_testing()
endif()

add_subdirectory(thirdparty)
add_subdirectory(src)

if(BUILD_TESTING)
    add_subdirectory(tests)
endif()
