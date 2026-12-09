cmake_minimum_required(VERSION 3.14)
project(cinema_booking LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(PostgreSQL REQUIRED)

add_subdirectory(src/cinema)

add_subdirectory(src/storage)

add_subdirectory(src/console)

add_executable(cinema_app src/main.cpp)
target_link_libraries(cinema_app PRIVATE cinema_storage cinema_console)

enable_testing()
add_subdirectory(tests)

option(BUILD_GUI "Build the Qt graphical application" OFF)
if(BUILD_GUI)
    add_subdirectory(src/gui)
endif()
