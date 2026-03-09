cmake_minimum_required(VERSION 3.30)
project(TepKonkurs)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Add the include directory to the compiler's search path
include_directories(include)

# Find all source files in the src directory
file(GLOB SOURCES "src/*.cpp")

add_executable(TepKonkurs ${SOURCES})

# Target-specific include directories
target_include_directories(TepKonkurs PRIVATE include)
