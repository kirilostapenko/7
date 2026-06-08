cmake_minimum_required(VERSION 3.16)
project(TypingTrainer VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

set(SOURCES
    src/main.cpp
    src/mainwindow.cpp
    src/startscreen.cpp
    src/trainingscreen.cpp
    src/resultsscreen.cpp
    src/lessonmodel.cpp
)

set(HEADERS
    src/mainwindow.h
    src/startscreen.h
    src/trainingscreen.h
    src/resultsscreen.h
    src/lessonmodel.h
)

set(UI_FILES
    src/mainwindow.ui
    src/startscreen.ui
    src/trainingscreen.ui
    src/resultsscreen.ui
)

qt_add_executable(TypingTrainer
    ${SOURCES}
    ${HEADERS}
    ${UI_FILES}
)

target_link_libraries(TypingTrainer PRIVATE Qt6::Widgets)
target_include_directories(TypingTrainer PRIVATE src)
