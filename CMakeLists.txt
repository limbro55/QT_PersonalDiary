cmake_minimum_required(VERSION 3.16)

project(PersonalDiary VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Подключаем Qt (Widgets + Sql)
find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets Sql)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets Sql)

set(PROJECT_SOURCES
    main.cpp

    # MainWindow
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui

    # LoginWindow
    loginwindow.cpp
    loginwindow.h
    loginwindow.ui

    # EntryDialog
    EntryDialog.cpp
    EntryDialog.h
    EntryDialog.ui

    # Database
    DatabaseManager.cpp
    DatabaseManager.h

    # Models
    User.h
    Entry.h
    EntryFactory.h

    # Patterns
    IObserver.h
    ISearchStrategy.h
    SearchByTextStrategy.h
    SearchManager.h
)

if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(PersonalDiary
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
    )
else()
    if(ANDROID)
        add_library(PersonalDiary SHARED
            ${PROJECT_SOURCES}
        )
    else()
        add_executable(PersonalDiary
            ${PROJECT_SOURCES}
        )
    endif()
endif()

# 🔥 ВАЖНО — добавили Sql
target_link_libraries(PersonalDiary
    PRIVATE
    Qt${QT_VERSION_MAJOR}::Widgets
    Qt${QT_VERSION_MAJOR}::Sql
)

# Для macOS / iOS
if(${QT_VERSION} VERSION_LESS 6.1.0)
    set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.PersonalDiary)
endif()

set_target_properties(PersonalDiary PROPERTIES
    ${BUNDLE_ID_OPTION}
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS PersonalDiary
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(PersonalDiary)
endif()
