add_executable(AsterTests)
get_property(shared GLOBAL PROPERTY ASTER_SOURCES)
target_sources(AsterTests PRIVATE main.cpp ${shared})
aster_configure_target(AsterTests)

set(run_dir "${PROJECT_BINARY_DIR}/test-run")
target_compile_definitions(AsterTests PRIVATE ASTER_TEST_CONFIG_FILE="${run_dir}/asterserver.json")
configure_file(config/asterserver.json "${run_dir}/asterserver.json" COPYONLY)
