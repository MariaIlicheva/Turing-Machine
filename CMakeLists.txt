cmake_minimum_required(VERSION 3.14)
project(busy_beaver)

set(CMAKE_CXX_STANDARD 20) 
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -pedantic-errors -gdwarf-4 -std=c++20")

set(SOURCES main.cpp turingmachine.cpp)

add_executable(tm ${SOURCES})
