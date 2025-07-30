#!/bin/bash
# Build script for Linux/macOS
# Run with: chmod +x build.sh && ./build.sh

set -e

echo "Building C++ Grep Utility..."

# Check if CMake is available
if ! command -v cmake &> /dev/null; then
    echo "Error: CMake is not installed or not in PATH"
    exit 1
fi

# Create build directory
if [ -d "build" ]; then
    rm -rf build
fi
mkdir build
cd build

# Configure with CMake
echo "Configuring with CMake..."
cmake .. -DCMAKE_BUILD_TYPE=Release

# Build the project
echo "Building project..."
make -j$(nproc 2>/dev/null || sysctl -n hw.ncpu 2>/dev/null || echo 4)

# Run tests
echo "Running tests..."
ctest --output-on-failure

echo "Build completed successfully!"
echo "Executable location: build/grep-utility"
cd ..
