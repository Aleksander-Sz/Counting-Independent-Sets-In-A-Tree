cmake_minimum_required(VERSION 3.10)

project(ISY VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(SOURCES
    src/main.cpp
    src/tree.cpp
    src/parser.cpp
    src/solver.cpp
)

set(NAME "counter")
add_executable(${NAME} ${SOURCES})
target_include_directories(${NAME} PRIVATE include)

if(MSVC)
    target_compile_options(${NAME} PRIVATE /W4)
else()
    target_compile_options(${NAME} PRIVATE -Wall -Wextra -O3)
endif()