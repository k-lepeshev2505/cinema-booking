add_library(cinema_console STATIC ConsoleMenu.cpp)

target_include_directories(cinema_console PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(cinema_console PUBLIC cinema_core)

