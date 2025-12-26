cmake_minimum_required(VERSION 3.10)
project(TreeLibrary)

set(CMAKE_CXX_STANDARD 17)

add_executable(example example.cpp)
add_executable(run_tests test.cpp)