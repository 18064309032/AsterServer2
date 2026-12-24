target_sources(AsterEvents PRIVATE
    astermdconnectedevent.h astermdconnectedevent.cpp
    astermddisconnectedevent.h astermddisconnectedevent.cpp
    astermdheartbeatevent.h astermdheartbeatevent.cpp
    astermdloginevent.h astermdloginevent.cpp
    astermdsubscribeevent.h astermdsubscribeevent.cpp
    astermdquoteevent.h astermdquoteevent.cpp
    astermderrorevent.h astermderrorevent.cpp
)

target_include_directories(AsterEvents PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
