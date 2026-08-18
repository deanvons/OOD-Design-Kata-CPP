cmake_minimum_required(VERSION 3.15)
project(ood_design_refactor_library_management CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(library_management src/main.cpp)
target_include_directories(library_management PRIVATE include include/Data)
