find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

set(CINEMA_GUI_SOURCES
    mainwindow.cpp mainwindow.h mainwindow.ui
    guihelpers.cpp guihelpers.h
    resources.qrc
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

add_executable(cinema_app WIN32 "${PROJECT_SOURCE_DIR}/src/main.cpp" ${CINEMA_GUI_SOURCES})

set_target_properties(cinema_app PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}")

target_include_directories(cinema_app PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(cinema_app PRIVATE Qt${QT_VERSION_MAJOR}::Widgets cinema_core cinema_storage)

if(MSVC)
    target_compile_options(cinema_app PRIVATE /utf-8)
endif()

if(WIN32)
    enable_language(RC)
    configure_file(appicon.rc.in ${CMAKE_CURRENT_BINARY_DIR}/appicon.rc @ONLY)
    if(MINGW)
        # Compile resources separately: windres mishandles C++ include paths with spaces.
        set(ICON_OBJECT "${CMAKE_CURRENT_BINARY_DIR}/appicon.o")
        add_custom_command(OUTPUT "${ICON_OBJECT}"
            COMMAND "${CMAKE_RC_COMPILER}" --use-temp-file -O coff
                -i appicon.rc -o appicon.o
            WORKING_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}"
            DEPENDS "${CMAKE_CURRENT_BINARY_DIR}/appicon.rc" "${CMAKE_CURRENT_SOURCE_DIR}/assets/cinema.ico"
            VERBATIM)
        set_source_files_properties("${ICON_OBJECT}" PROPERTIES EXTERNAL_OBJECT TRUE GENERATED TRUE)
        target_sources(cinema_app PRIVATE "${ICON_OBJECT}")
    else()
        target_sources(cinema_app PRIVATE "${CMAKE_CURRENT_BINARY_DIR}/appicon.rc")
    endif()
endif()
