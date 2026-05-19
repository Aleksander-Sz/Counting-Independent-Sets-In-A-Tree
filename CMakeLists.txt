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

add_executable(generator src/generator.cpp src/generator_main.cpp)
target_include_directories(generator PRIVATE include)

if(MSVC)
    target_compile_options(generator PRIVATE /W4)
else()
    target_compile_options(generator PRIVATE -Wall -Wextra -O3)
endif()

add_executable(experiment
    src/experiment_main.cpp
    src/generator.cpp
    src/parser.cpp
    src/solver.cpp
    src/tree.cpp
)
target_include_directories(experiment PRIVATE include)

if(MSVC)
    target_compile_options(experiment PRIVATE /W4)
else()
    target_compile_options(experiment PRIVATE -Wall -Wextra -O3)
endif()