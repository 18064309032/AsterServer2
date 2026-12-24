add_library(AsterEvents STATIC
    asterevent.h
    asterevent.cpp
)

target_include_directories(AsterEvents PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}"
    "${PROJECT_SOURCE_DIR}/src"
)

add_subdirectory(md)
add_subdirectory(market)

target_link_libraries(AsterEvents PRIVATE
    AsterError AsterTick AsterPriceLevel AsterBar AsterInterval
    AsterDateTime AsterTimeZone AsterTime AsterDate
)

if(MSVC)
    target_compile_options(AsterEvents PRIVATE /W4 /utf-8 /permissive- /wd4828 /external:W0)
endif()

get_target_property(event_sources AsterEvents SOURCES)
source_group(TREE "${CMAKE_CURRENT_SOURCE_DIR}" FILES ${event_sources})
