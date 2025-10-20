cmake_minimum_required(VERSION 3.10)

project(ATM-CROSS-PLATFORM)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Include directories
include_directories(src/include)

# Source files
file(GLOB_RECURSE SOURCES "src/*.cpp")

# Create the executable
add_executable(atm ${SOURCES})

# Optionally, add tests
enable_testing()
add_subdirectory(tests)