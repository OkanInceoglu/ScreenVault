cmake_minimum_required(VERSION 3.16)
project(ScreenVault LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(ScreenVault
    src/main.cpp
    src/Monitor.cpp
    src/TVSet.cpp
    src/CSVStorage.cpp
    src/InventoryService.cpp
)

target_include_directories(ScreenVault PRIVATE src)

if(MSVC)
    target_compile_options(ScreenVault PRIVATE /W4)
else()
    target_compile_options(ScreenVault PRIVATE -Wall -Wextra -Wpedantic)
endif()

# Unit Testing (CTest)
enable_testing()

add_executable(ScreenVaultTests
    tests/test_screenvault.cpp
    src/Monitor.cpp
    src/TVSet.cpp
    src/CSVStorage.cpp
    src/InventoryService.cpp
)

target_include_directories(ScreenVaultTests PRIVATE src)

if(MSVC)
    target_compile_options(ScreenVaultTests PRIVATE /W4)
else()
    target_compile_options(ScreenVaultTests PRIVATE -Wall -Wextra -Wpedantic)
endif()

add_test(NAME ScreenVaultUnitTests COMMAND ScreenVaultTests)
