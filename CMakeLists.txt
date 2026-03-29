cmake_minimum_required(VERSION 3.16)

project(MP3-Tag-Editor VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(TAGLIB_INCLUDE_DIR /usr/local/include)
set(TAGLIB_LIB /usr/local/lib/libtag.a)
set(ZLIB_ROOT /opt/homebrew/opt/zlib)
set(CMAKE_PREFIX_PATH ${CMAKE_PREFIX_PATH} /opt/homebrew/opt/zlib)
find_package(ZLIB REQUIRED)

include_directories(${TAGLIB_INCLUDE_DIR})

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets Multimedia)

set(PROJECT_SOURCES
        main.cpp
        mainwindow.cpp
        mainwindow.h
        mainwindow.ui
)

if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(MP3-Tag-Editor
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
        tagreader.cpp
        tagreader.h
        systemmessages.h
        systemmessages.cpp
        filemanager.h
        filemanager.cpp
        mediaplayer.h
        mediaplayer.cpp
        welcomewindow.h welcomewindow.cpp welcomewindow.ui
        resources.qrc
        resources.qrc
    )
    set(APP_ICON_SOURCE ${CMAKE_CURRENT_SOURCE_DIR}/Resources/MP3-Tag-Editor.icns)
    set_source_files_properties(${APP_ICON_SOURCE} PROPERTIES
        MACOSX_PACKAGE_LOCATION "Resources"
    )
    if(TARGET MP3-Tag-Editor)
        target_sources(MP3-Tag-Editor PRIVATE ${APP_ICON_SOURCE})
    endif()
    set_target_properties(MP3-Tag-Editor PROPERTIES
        MACOSX_BUNDLE_ICON_FILE "MP3-Tag-Editor"
    )
    # --- конец блока иконки ---
# Define target properties for Android with Qt 6 as:
#    set_property(TARGET MP3-Tag-Editor APPEND PROPERTY QT_ANDROID_PACKAGE_SOURCE_DIR
#                 ${CMAKE_CURRENT_SOURCE_DIR}/android)
# For more information, see https://doc.qt.io/qt-6/qt-add-executable.html#target-creation
else()
    if(ANDROID)
        add_library(MP3-Tag-Editor SHARED
            ${PROJECT_SOURCES}
        )
# Define properties for Android with Qt 5 after find_package() calls as:
#    set(ANDROID_PACKAGE_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/android")
    else()
        add_executable(MP3-Tag-Editor
            ${PROJECT_SOURCES}
        )
    endif()
endif()

target_link_libraries(MP3-Tag-Editor PRIVATE Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Multimedia)
target_link_libraries(MP3-Tag-Editor PRIVATE ${TAGLIB_LIB} ZLIB::ZLIB)


# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
if(${QT_VERSION} VERSION_LESS 6.1.0)
  set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.MP3-Tag-Editor)
endif()
set_target_properties(MP3-Tag-Editor PROPERTIES
    ${BUNDLE_ID_OPTION}
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE_INFO_PLIST ${CMAKE_SOURCE_DIR}/Info.plist
    OUTPUT_NAME "MP3-Tag-Editor"
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS MP3-Tag-Editor
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(MP3-Tag-Editor)
endif()
