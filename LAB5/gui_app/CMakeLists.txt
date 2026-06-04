cmake_minimum_required(VERSION 3.19)
project(gui_app LANGUAGES CXX)

set(CMAKE_MSVC_RUNTIME_LIBRARY
    "MultiThreaded")

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets)

qt_standard_project_setup()

qt_add_executable(gui_app
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    loginwindow.h loginwindow.cpp loginwindow.ui
    registerwindow.h registerwindow.cpp registerwindow.ui
    hello.h hello.cpp hello.ui
    resources.qrc
)

target_link_libraries(gui_app
    PRIVATE
        Qt::Core
        Qt::Widgets
        mylib
)

include(GNUInstallDirs)

install(TARGETS gui_app
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET gui_app
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
