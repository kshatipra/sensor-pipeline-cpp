cmake_minimum_required(VERSION 3.24)
project(sensor_pipeline CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif()
add_compile_options(-Wall -Wextra)

find_package(Threads REQUIRED)

add_executable(sensor_pipeline src/main.cpp)
target_link_libraries(sensor_pipeline Threads::Threads)

# GoogleTest is downloaded the first time you run cmake.
include(FetchContent)
FetchContent_Declare(googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.tar.gz
  DOWNLOAD_EXTRACT_TIMESTAMP TRUE)
FetchContent_MakeAvailable(googletest)

enable_testing()
add_executable(tests tests/test_pipeline.cpp)
target_include_directories(tests PRIVATE src)
target_link_libraries(tests GTest::gtest_main Threads::Threads)
include(GoogleTest)
gtest_discover_tests(tests)
