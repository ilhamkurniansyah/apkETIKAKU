cmake_minimum_required(VERSION 3.21)

project(EtikaKu
    VERSION 1.0.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(etikaku WIN32
    src/main.cpp
    src/mainwindow.cpp
    src/mainwindow.h
    src/theme.cpp
    src/theme.h
    src/icons.cpp
    src/icons.h
    src/data.cpp
    src/data.h
    src/state.cpp
    src/state.h
    src/widgets.cpp
    src/widgets.h
    src/pages.h
    src/page_public.cpp
    src/page_learn.cpp
    src/page_sim.cpp
    src/page_progress.cpp
    resources.qrc
)

target_link_libraries(etikaku PRIVATE Qt6::Widgets)