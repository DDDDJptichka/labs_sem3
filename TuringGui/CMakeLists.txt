cmake_minimum_required(VERSION 3.16)

project(TuringGui LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(TuringGui main.cpp mainwindow.cpp mainwindow.h)

target_include_directories(TuringGui PRIVATE
    "C:/Users/User/Desktop/lab_c/sem3_lab3"
    "C:/Users/User/Desktop/lab_c/sem3_lab3/Includes")

target_link_libraries(TuringGui PRIVATE Qt6::Widgets)