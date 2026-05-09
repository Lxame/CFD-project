cmake_minimum_required(VERSION 3.16)

project(QtApp VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)           # Автоматическая генерация moc-файлов
set(CMAKE_AUTORCC ON)           # Авто-подключение ресурсов (если есть)
set(CMAKE_AUTOUIC ON)           # Авто-подключение .ui (если есть)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

qt_standard_project_setup()

qt_add_executable(QtApp
    src/main.cpp
    src/MainWindow.cpp
    src/MainWindow.h
    src/Settings.cpp
    src/Settings.h

    res/res.qrc
)

target_link_libraries(QtApp PRIVATE Qt6::Widgets)