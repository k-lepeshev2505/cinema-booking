find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

add_executable(cinema_gui
    gui_main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
)

target_link_libraries(cinema_gui PRIVATE
    Qt${QT_VERSION_MAJOR}::Widgets
    cinema_core
    cinema_storage
)

if(MSVC)
    target_compile_options(cinema_gui PRIVATE /utf-8)
endif()
