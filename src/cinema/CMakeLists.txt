add_library(cinema_core STATIC 
    Seat.cpp 
    Hall.cpp 
    DateTime.cpp
    Session.cpp
    Ticket.cpp
    Cinema.cpp
)

target_include_directories(cinema_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})