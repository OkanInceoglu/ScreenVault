cmake_minimum_required(VERSION 3.16)
project(ScreenVault LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(ScreenVault
    src/main.cpp
    src/Monitor.cpp
    src/TVSet.cpp
)

target_include_directories(ScreenVault PRIVATE src)
