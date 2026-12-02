cmake_minimum_required(VERSION 3.10)
project(zadanie5 CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(program main.cpp)

if(MSVC)
  target_compile_options(program PRIVATE /W4 /utf-8)
else()
  target_compile_options(program PRIVATE -Wall -Wextra -pedantic)
endif()
