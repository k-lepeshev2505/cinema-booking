find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

set(CINEMA_GUI_SOURCES
    mainwindow.cpp mainwindow.h mainwindow.ui
    guihelpers.cpp guihelpers.h
    dialogs/selectiondialog.cpp dialogs/selectiondialog.h dialogs/selectiondialog.ui
    dialogs/ticketsearchdialog.cpp dialogs/ticketsearchdialog.h dialogs/ticketsearchdialog.ui
    dialogs/halllistdialog.cpp dialogs/halllistdialog.h dialogs/halllistdialog.ui
    dialogs/addhalldialog.cpp dialogs/addhalldialog.h dialogs/addhalldialog.ui
    dialogs/halllayoutdialog.cpp dialogs/halllayoutdialog.h dialogs/halllayoutdialog.ui
    dialogs/sessionlistdialog.cpp dialogs/sessionlistdialog.h dialogs/sessionlistdialog.ui
    dialogs/addsessiondialog.cpp dialogs/addsessiondialog.h dialogs/addsessiondialog.ui
    dialogs/sessiondialog.cpp dialogs/sessiondialog.h dialogs/sessiondialog.ui
    dialogs/ticketdialog.cpp dialogs/ticketdialog.h dialogs/ticketdialog.ui
    dialogs/sessionticketsdialog.cpp dialogs/sessionticketsdialog.h dialogs/sessionticketsdialog.ui
)

add_executable(cinema_gui gui_main.cpp ${CINEMA_GUI_SOURCES})
target_include_directories(cinema_gui PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(cinema_gui PRIVATE Qt${QT_VERSION_MAJOR}::Widgets cinema_core cinema_storage)
if(MSVC)
    target_compile_options(cinema_gui PRIVATE /utf-8)
endif()
