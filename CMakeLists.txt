cmake_minimum_required(VERSION 3.10)

project(log-analyzer-cpp VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(log-analyzer-cpp
    src/main.cpp
    src/LogAnalyzer.cpp
)

target_include_directories(log-analyzer-cpp PRIVATE src)
