add_executable(cinema_storage_checks
    StorageChecks.cpp
    TestDatabase.cpp
    TestDatabase.h
)

target_link_libraries(cinema_storage_checks PRIVATE cinema_storage)

configure_file(
    ${PROJECT_SOURCE_DIR}/sql/schema.sql
    ${CMAKE_CURRENT_BINARY_DIR}/cinema_test_schema.sql
    COPYONLY
)

target_compile_definitions(cinema_storage_checks PRIVATE
    CINEMA_TEST_SCHEMA_FILE="${CMAKE_CURRENT_BINARY_DIR}/cinema_test_schema.sql"
)

option(ENABLE_INTEGRATION_TESTS "Enable integration checks that reset cinema_booking_test" OFF)

if(ENABLE_INTEGRATION_TESTS)
    add_test(NAME cinema_storage_checks COMMAND cinema_storage_checks)

    set_tests_properties(cinema_storage_checks PROPERTIES LABELS "integration" RUN_SERIAL TRUE)
endif()