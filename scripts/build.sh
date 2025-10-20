#!/bin/bash

# Create build directory if it doesn't exist
mkdir -p build

# Navigate to the build directory
cd build

# Run CMake to configure the project
cmake ..

# Build the project
make

# Print a message indicating the build is complete
echo "Build completed! You can run the ATM simulator from the build directory."