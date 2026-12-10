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

option(ENABLE_COVERAGE "Enable coverage measurement" OFF)

if(ENABLE_COVERAGE)
    if(NOT CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
        message(FATAL_ERROR "Coverage measurement requires GCC")
    endif()

    foreach(target IN ITEMS cinema_core cinema_storage)
        target_compile_options(${target} PRIVATE -O0 -g --coverage -fprofile-abs-path)
        target_link_options(${target} INTERFACE --coverage)
    endforeach()

    foreach(target IN ITEMS cinema_tests cinema_storage_checks)
        target_compile_options(${target} PRIVATE -O0 -g --coverage -fprofile-abs-path)
    endforeach()
endif()
