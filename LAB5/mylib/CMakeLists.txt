cmake_minimum_required(VERSION 3.15)

set(PROJECT_NAME mylib)
project(${PROJECT_NAME})

set(CMAKE_CXX_STANDARD 20)

set(CMAKE_MSVC_RUNTIME_LIBRARY
    "MultiThreaded")

find_package(Qt6 REQUIRED COMPONENTS Core)

add_library(${PROJECT_NAME} STATIC src/logger.cpp inc/logger.hpp)

target_include_directories(${PROJECT_NAME} PUBLIC inc)

target_link_libraries(${PROJECT_NAME}
    PUBLIC Qt6::Core
)
