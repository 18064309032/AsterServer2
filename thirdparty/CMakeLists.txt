# 预编译包的 C 接口依赖由两个配置共用，C++ 库按配置选择。
set(package "${CMAKE_CURRENT_SOURCE_DIR}/drogon")
set(runtime_files "")
function(aster_check_dependency path)
    if(NOT EXISTS "${path}")
        message(FATAL_ERROR "AsterServer ${CMAKE_BUILD_TYPE} 缺少依赖 ${path}")
    endif()
endfunction()

foreach(header IN ITEMS drogon/drogon.h trantor/utils/Logger.h json/json.h)
    aster_check_dependency("${package}/include/${header}")
endforeach()

foreach(name IN ITEMS drogon trantor jsoncpp)
    add_library(AsterDependency::${name} SHARED IMPORTED GLOBAL)
    set_target_properties(AsterDependency::${name} PROPERTIES
        INTERFACE_INCLUDE_DIRECTORIES "${package}/include"
        IMPORTED_CONFIGURATIONS "DEBUG;RELEASE"
        IMPORTED_IMPLIB_DEBUG "${package}/lib/${name}d.lib"
        IMPORTED_LOCATION_DEBUG "${package}/bin/${name}d.dll"
        IMPORTED_IMPLIB_RELEASE "${package}/lib/${name}.lib"
        IMPORTED_LOCATION_RELEASE "${package}/bin/${name}.dll")
    string(TOUPPER "${CMAKE_BUILD_TYPE}" config)
    get_target_property(implib AsterDependency::${name} IMPORTED_IMPLIB_${config})
    get_target_property(dll AsterDependency::${name} IMPORTED_LOCATION_${config})
    aster_check_dependency("${implib}")
    list(APPEND runtime_files "${dll}")
endforeach()
target_link_libraries(AsterDependency::drogon INTERFACE AsterDependency::trantor AsterDependency::jsoncpp)
target_link_libraries(AsterDependency::trantor INTERFACE ws2_32 bcrypt)

foreach(name IN ITEMS brotlicommon brotlidec brotlienc cares libcrypto-3-x64 libssl-3-x64
                      libmariadb LIBPQ sqlite3 zlib1)
    list(APPEND runtime_files "${package}/bin/${name}.dll")
endforeach()

set(md_api "${CMAKE_CURRENT_SOURCE_DIR}/ctp/thostmduserapi_se")
aster_check_dependency("${md_api}.lib")
add_library(AsterDependency::ctpMd SHARED IMPORTED GLOBAL)
set_target_properties(AsterDependency::ctpMd PROPERTIES
    IMPORTED_IMPLIB "${md_api}.lib"
    IMPORTED_LOCATION "${md_api}.dll")
list(APPEND runtime_files "${md_api}.dll")

foreach(dll IN LISTS runtime_files)
    aster_check_dependency("${dll}")
    file(READ "${dll}" offset_hex OFFSET 60 LIMIT 4 HEX)
    string(REGEX REPLACE "^(..)(..)(..)(..)$" "\\4\\3\\2\\1" offset "${offset_hex}")
    math(EXPR pe_offset "0x${offset}")
    file(READ "${dll}" signature OFFSET ${pe_offset} LIMIT 6 HEX)
    if(NOT signature STREQUAL "504500006486")
        message(FATAL_ERROR "AsterServer ${CMAKE_BUILD_TYPE} 需要 x64 DLL，文件不匹配 ${dll}")
    endif()
endforeach()

add_custom_target(AsterRuntime
    COMMAND "${CMAKE_COMMAND}" -E make_directory "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}"
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different ${runtime_files} "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}"
    VERBATIM)

# 行情与交易共用 SDK 头文件，当前仅链接行情库。
foreach(header IN ITEMS ThostFtdcMdApi.h ThostFtdcTraderApi.h
                        ThostFtdcUserApiStruct.h ThostFtdcUserApiDataType.h)
    aster_check_dependency("${CMAKE_CURRENT_SOURCE_DIR}/ctp/${header}")
endforeach()
add_library(AsterDependency::ctpHeaders INTERFACE IMPORTED GLOBAL)
set_target_properties(AsterDependency::ctpHeaders PROPERTIES
    INTERFACE_INCLUDE_DIRECTORIES "${CMAKE_CURRENT_SOURCE_DIR}/ctp")
