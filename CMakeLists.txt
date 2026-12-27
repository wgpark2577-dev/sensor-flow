cmake_minimum_required(VERSION 3.25)
project(sensor_flow LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(FetchContent)
FetchContent_Declare(httplib
  GIT_REPOSITORY https://github.com/yhirose/cpp-httplib.git
  GIT_TAG v0.72.0
  GIT_SHALLOW TRUE
  SYSTEM)
FetchContent_MakeAvailable(httplib)

add_library(sensor_server src/server.cpp src/sensor.cpp src/metrics.cpp src/config.cpp)
target_include_directories(sensor_server PUBLIC src)
target_link_libraries(sensor_server PUBLIC httplib::httplib)
target_compile_options(sensor_server PRIVATE -Wall -Wextra)

add_executable(sensor-flow src/main.cpp)
target_link_libraries(sensor-flow PRIVATE sensor_server)
target_compile_options(sensor-flow PRIVATE -Wall -Wextra)

FetchContent_Declare(googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG v1.18.0
  GIT_SHALLOW TRUE
  SYSTEM)
FetchContent_MakeAvailable(googletest)

enable_testing()
add_executable(health_test tests/health_test.cpp tests/sensor_test.cpp tests/metrics_test.cpp tests/config_test.cpp)
target_link_libraries(health_test PRIVATE sensor_server GTest::gtest_main)
target_compile_options(health_test PRIVATE -Wall -Wextra)

include(GoogleTest)
gtest_discover_tests(health_test)

option(SENSOR_WERROR "Treat warnings in our code as errors" OFF)
if(SENSOR_WERROR)
  set_target_properties(sensor_server sensor-flow health_test
    PROPERTIES COMPILE_WARNING_AS_ERROR ON)
endif()
