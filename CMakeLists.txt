cmake_minimum_required(VERSION 3.16)

project(QtApp VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)           # Автоматическая генерация moc-файлов
set(CMAKE_AUTORCC ON)           # Авто-подключение ресурсов (если есть)
set(CMAKE_AUTOUIC ON)           # Авто-подключение .ui (если есть)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

qt_standard_project_setup()

qt_add_executable(${PROJECT_NAME}
    src/main.cpp
    src/MainWindow.cpp
    src/MainWindow.h
    src/Settings.cpp
    src/Settings.h
    src/utils.h
    src/StatusDlg.cpp
    src/StatusDlg.h

    res/res.qrc
)

target_link_libraries(${PROJECT_NAME} PRIVATE Qt6::Widgets)

target_compile_definitions(${PROJECT_NAME} PRIVATE
    PROJECT_SOURCE_DIR="${CMAKE_SOURCE_DIR}"
    PROJECT_BINARY_DIR="${CMAKE_BINARY_DIR}"
)