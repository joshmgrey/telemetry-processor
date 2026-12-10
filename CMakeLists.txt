cmake_minimum_required(VERSION 3.20)
project(TelemetryProcessor LANGUAGES CXX)
find_package(Threads REQUIRED)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(telemetry src/main.cpp src/Satellite.cpp src/AnomalyDetector.cpp)
target_link_libraries(telemetry PRIVATE Threads::Threads)
target_include_directories(telemetry PRIVATE include)

include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()
add_executable(telemetry_tests
    tests/AnomalyDetectorTests.cpp
    tests/ThreadSafeQueueTests.cpp
    src/AnomalyDetector.cpp)
target_include_directories(telemetry_tests PRIVATE include)
target_link_libraries(telemetry_tests GTest::gtest_main Threads::Threads)

include(GoogleTest)
gtest_discover_tests(telemetry_tests)

add_executable(telemetry_bench bench/benchmark.cpp src/AnomalyDetector.cpp)
target_include_directories(telemetry_bench PRIVATE include)
target_link_libraries(telemetry_bench PRIVATE Threads::Threads)