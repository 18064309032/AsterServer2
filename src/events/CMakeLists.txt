aster_register_sources(
    asterevent.h asterevent.cpp
    astertimerevent.h astertimerevent.cpp
    asterchildevent.h asterchildevent.cpp
)

add_subdirectory(system)
add_subdirectory(app)
add_subdirectory(engine)
add_subdirectory(account)
add_subdirectory(market)
