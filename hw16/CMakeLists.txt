cmake_minimum_required(VERSION 3.20)
project(hw16_memory)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(hw16_demo main.cpp)
target_include_directories(hw16_demo PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})