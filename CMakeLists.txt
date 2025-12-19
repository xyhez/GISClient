cmake_minimum_required(VERSION 3.16)
project(GISClient VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets WebEngineWidgets Sql)

# 1. 生成资源对象（map.qrc 里放地图相关文件）
qt6_add_resources(RESOURCE_FILES map.qrc)

# 2. 把资源对象追加到源列表
list(APPEND PROJECT_SOURCES
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    bridge.h
    bridge.cpp
    开发文档.txt
    login.h
    login.cpp
    login.ui
    register.h
    register.cpp
    register.ui
    network.h
    network.cpp
    doc.ui
    doc.h
    doc.cpp
    login.qrc
    coordinateConversionRouter.h
    coordinateConversionRouter.cpp
    map.qrc
    locationsql.h
    locationsql.cpp
    RecycleBin.h
    RecycleBin.cpp
    RecycleBin.ui
    CoordinateConverter.h
    CoordinateConverter.cpp
    parsefile.h
    parsefile.cpp
    ${RESOURCE_FILES}   # <-- 资源对象加进来
)

# 3. 统一创建可执行文件（Qt6 推荐）
if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(GISClient
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
    )
else()
    if(ANDROID)
        add_library(GISClient SHARED ${PROJECT_SOURCES})
    else()
        add_executable(GISClient ${PROJECT_SOURCES})
    endif()
endif()

target_link_libraries(GISClient PRIVATE
    Qt${QT_VERSION_MAJOR}::Widgets
    Qt${QT_VERSION_MAJOR}::WebEngineWidgets
    Qt${QT_VERSION_MAJOR}::WebChannel
    Qt${QT_VERSION_MAJOR}::Sql
)

set_target_properties(GISClient PROPERTIES
    MACOSX_BUNDLE_GUI_IDENTIFIER com.example.GISClient
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS GISClient
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(GISClient)
endif()
