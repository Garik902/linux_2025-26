cmake_minimum_required(VERSION 3.10)
project(linux_2025-26)

find_package(Threads REQUIRED)

add_executable(hw13_demo
        hw13_demo.cpp
)

target_include_directories(hw13_demo PRIVATE .)

add_executable(hw14_demo hw14_demo.cpp)
target_link_libraries(hw14_demo PRIVATE Threads::Threads)