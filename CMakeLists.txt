cmake_minimum_required(VERSION 3.15)
project(MatrixRain)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(MatrixRain src/main.cpp)

# olcConsoleGameEngine.h is in the project root, so add the root as an include directory
target_include_directories(MatrixRain PRIVATE ${CMAKE_SOURCE_DIR})

# The engine is Windows-only and uses the multi-byte character set
target_compile_definitions(MatrixRain PRIVATE UNICODE _UNICODE)