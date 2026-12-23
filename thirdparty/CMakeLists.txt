# 预编译 Drogon 及其公开依赖。
foreach(name IN ITEMS drogon trantor jsoncpp)
    add_library(AsterDependency::${name} SHARED IMPORTED GLOBAL)
    set_target_properties(AsterDependency::${name} PROPERTIES
        IMPORTED_CONFIGURATIONS "DEBUG;RELEASE"
        IMPORTED_IMPLIB_DEBUG "${CMAKE_CURRENT_SOURCE_DIR}/drogon/lib/${name}d.lib"
        IMPORTED_LOCATION_DEBUG "${CMAKE_CURRENT_SOURCE_DIR}/drogon/bin/${name}d.dll"
        IMPORTED_IMPLIB_RELEASE "${CMAKE_CURRENT_SOURCE_DIR}/drogon/lib/${name}.lib"
        IMPORTED_LOCATION_RELEASE "${CMAKE_CURRENT_SOURCE_DIR}/drogon/bin/${name}.dll"
        MAP_IMPORTED_CONFIG_RELWITHDEBINFO Release
        MAP_IMPORTED_CONFIG_MINSIZEREL Release
        INTERFACE_INCLUDE_DIRECTORIES "${CMAKE_CURRENT_SOURCE_DIR}/drogon/include")
endforeach()

target_link_libraries(AsterDependency::drogon INTERFACE
    AsterDependency::trantor AsterDependency::jsoncpp)
target_link_libraries(AsterDependency::trantor INTERFACE ws2_32 bcrypt)

# CTP SDK 不区分 Debug 和 Release。
foreach(name IN ITEMS thostmduserapi_se thosttraderapi_se)
    add_library(CTP::${name} SHARED IMPORTED GLOBAL)
    set_target_properties(CTP::${name} PROPERTIES
        IMPORTED_IMPLIB "${CMAKE_CURRENT_SOURCE_DIR}/ctp/${name}.lib"
        IMPORTED_LOCATION "${CMAKE_CURRENT_SOURCE_DIR}/ctp/${name}.dll"
        INTERFACE_INCLUDE_DIRECTORIES "${CMAKE_CURRENT_SOURCE_DIR}/ctp")
endforeach()
