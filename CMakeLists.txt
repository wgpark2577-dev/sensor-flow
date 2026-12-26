cmake_minimum_required(VERSION 3.16)
project(sensor_flow LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(sensor-flow src/main.cpp)
target_compile_options(sensor-flow PRIVATE -Wall -Wextra)
