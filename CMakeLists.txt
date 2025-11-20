cmake_minimum_required(VERSION 3.16)

project(BankGUI VERSION 0.1 LANGUAGES CXX)

# MySQL include + library locations
set(MYSQL_INCLUDE_DIR "C:/Program Files/MySQL/MySQL Server 8.0/include")
set(MYSQL_LIB_FILE   "C:/Program Files/MySQL/MySQL Server 8.0/lib/libmysql.lib")

include_directories(${MYSQL_INCLUDE_DIR})
link_directories("C:/Program Files/MySQL/MySQL Server 8.0/lib")

# Qt setup
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find Qt Widgets
find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

# Project sources
set(PROJECT_SOURCES
    main.cpp

    mainwindow.cpp
    mainwindow.h
    mainwindow.ui


    db.hpp
    db.cpp

    loginwindow.cpp
    loginwindow.h
    loginwindow.ui

    depositdialog.cpp
    depositdialog.h
    depositdialog.ui

    withdrawdialog.cpp
    withdrawdialog.h
    withdrawdialog.ui

    transferdialog.cpp
    transferdialog.h
    transferdialog.ui

    transactionsdialog.cpp
    transactionsdialog.h
    transactionsdialog.ui

    updateinfodialog.cpp
    updateinfodialog.h
    updateinfodialog.ui

    createaccountdialog.cpp
    createaccountdialog.h
    createaccountdialog.ui

    validators.hpp

    movefundsdialog.h
    movefundsdialog.cpp
    movefundsdialog.ui

    totp.hpp
    totp.cpp

    app.qrc
)

# Executable target
if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)

    qt_add_executable(BankGUI
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
        depositdialog.h depositdialog.cpp depositdialog.ui
        withdrawdialog.h withdrawdialog.cpp withdrawdialog.ui
        transferdialog.h transferdialog.cpp transferdialog.ui
        updateinfodialog.h updateinfodialog.cpp updateinfodialog.ui
        validators.hpp
        movefundsdialog.h movefundsdialog.cpp movefundsdialog.ui
        totp.hpp
        totp.cpp
        statementdialog.h statementdialog.cpp statementdialog.ui
        style/app.qss
        app.qrc

    )

else()

    add_executable(BankGUI
        ${PROJECT_SOURCES}
    )

endif()

# Link libraries:
target_link_libraries(BankGUI
    PRIVATE
    Qt${QT_VERSION_MAJOR}::Widgets
    "${MYSQL_LIB_FILE}"
)

# Windows/macOS bundle properties etc.
if(${QT_VERSION} VERSION_LESS 6.1.0)
    set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.BankGUI)
endif()

set_target_properties(BankGUI PROPERTIES
    ${BUNDLE_ID_OPTION}
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

# Install rules
include(GNUInstallDirs)
install(TARGETS BankGUI
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

# Finalize executable for Qt6
if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(BankGUI)
endif()
