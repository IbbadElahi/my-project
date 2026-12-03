# CMakeLists.txt - Build configuration
# This file tells CMake how to compile our project

# Minimum CMake version required
cmake_minimum_required(VERSION 3.10)

# Project name
project(PointCollectionGame)

# C++ standard to use
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find SDL2 library
# This searches for SDL2 installation on your system
find_package(SDL2 REQUIRED)

# Include directories
# Tells compiler where to find header files
include_directories(${SDL2_INCLUDE_DIRS})

# Source files - list all .cpp files to compile
set(SOURCES
    src/main.cpp
    src/Game.cpp
    src/Player.cpp
    src/Point.cpp
)

# Create executable
# Takes source files and creates an executable called PointCollectionGame
add_executable(PointCollectionGame ${SOURCES})

# Link libraries
# Links SDL2 library to our executable
target_link_libraries(PointCollectionGame ${SDL2_LIBRARIES})

# Optional: Set output directory
set_target_properties(PointCollectionGame PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)

# BUILDING THE PROJECT:
#
# Step 1: Install SDL2 (if not already installed)
#   Linux (Ubuntu/Debian):
#     sudo apt-get install libsdl2-dev
#
#   macOS:
#     brew install sdl2
#
#   Windows:
#     Download from https://libsdl.org/download-2.0.php
#
# Step 2: Create build directory and run CMake
#   mkdir build
#   cd build
#   cmake ..
#
# Step 3: Compile
#   make
#
# Step 4: Run
#   ./bin/PointCollectionGame
#   or just: PointCollectionGame
