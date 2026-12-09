include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/5376968f6948923e2411081fd9372e71a59d8e77.zip
)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(googletest)

add_executable(cinema_tests 
    SeatTests.cpp
    HallTests.cpp
    DateTimeTests.cpp
    SessionTests.cpp
    TicketTests.cpp
)

add_subdirectory(integration)

target_link_libraries(cinema_tests PRIVATE cinema_core GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(cinema_tests )

