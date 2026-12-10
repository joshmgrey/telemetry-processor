cmake_minimum_required(VERSION 3.20)
project(TelemetryProcessor LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(telemetry src/main.cpp src/Satellite.cpp src/AnomalyDetector.cpp)
target_include_directories(telemetry PRIVATE include)