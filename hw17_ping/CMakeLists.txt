cmake_minimum_required(VERSION 3.10)
project(hw17_ping)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Add the executable and link the source files
add_executable(hw17_ping main.cpp ping.cpp)