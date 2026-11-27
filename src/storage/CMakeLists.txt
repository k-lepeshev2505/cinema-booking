add_library(cinema_storage STATIC PostgresStorage.cpp)

target_include_directories(cinema_storage PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(cinema_storage PUBLIC
    cinema_core
    PostgreSQL::PostgreSQL
)