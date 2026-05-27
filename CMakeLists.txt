cmake_minimum_required(VERSION 3.10)

project(RubixCube LANGUAGES CXX VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
## export CMAKE_CXX_COMPILER_LAUNCHER=ccache

# Optimization equivalent to -O3
set(CMAKE_BUILD_TYPE Release)

# Source files
set(SOURCES
    src/Rubix_Cube.cpp
    src/Rubix_Cube_Template.cpp
    src/Rubix_Cube_Solver.cpp
    src/main.cpp
)

# Create executable
add_executable(main ${SOURCES})

include_directories(main src)

# Optional: extra compiler flags (similar to your Makefile)
target_compile_options(main PRIVATE -O3)

## Version
execute_process(
    COMMAND git rev-parse --show-toplevel
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
    OUTPUT_VARIABLE PROJECT_GIT_TOPLEVEL
    OUTPUT_STRIP_TRAILING_WHITESPACE)
execute_process(
    COMMAND basename "${PROJECT_GIT_TOPLEVEL}"
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
    OUTPUT_VARIABLE PROJECT_GIT_NAME
    OUTPUT_STRIP_TRAILING_WHITESPACE)
execute_process(
    COMMAND git rev-parse --abbrev-ref HEAD
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
    OUTPUT_VARIABLE PROJECT_GIT_BRANCH_NAME
    OUTPUT_STRIP_TRAILING_WHITESPACE)
execute_process(
    COMMAND git rev-parse HEAD
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
    OUTPUT_VARIABLE PROJECT_GIT_BRANCH_HASH
    OUTPUT_STRIP_TRAILING_WHITESPACE)
execute_process(
    COMMAND date
    OUTPUT_VARIABLE PROJECT_COMPILE_DATE
    OUTPUT_STRIP_TRAILING_WHITESPACE)

configure_file(src/version.h.in ${CMAKE_SOURCE_DIR}/src/version.h @ONLY)

## Installation
install(TARGETS main DESTINATION bin)
install(
    DIRECTORY ${CMAKE_SOURCE_DIR}/data/
    DESTINATION data
    FILES_MATCHING PATTERN "*.*")