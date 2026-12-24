target_sources(AsterEvents PRIVATE
    astertickevent.h astertickevent.cpp
    asterbarevent.h asterbarevent.cpp
)

target_include_directories(AsterEvents PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
