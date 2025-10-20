#!/bin/bash

# Build script for Linux/macOS

set -e

CONFIG="Release"
CLEAN=0
RUN=0
EXAMPLE="basic"

# Parse arguments
while [[ $# -gt 0 ]]; do
    case $1 in
        --clean)
            CLEAN=1
            shift
            ;;
        --debug)
            CONFIG="Debug"
            shift
            ;;
        --run)
            RUN=1
            shift
            ;;
        --example)
            EXAMPLE="$2"
            shift 2
            ;;
        *)
            echo "Unknown option: $1"
            exit 1
            ;;
    esac
done

echo "=== Desktop Framework Build Script ==="
echo ""

BUILD_DIR="build"

# Clean build
if [ $CLEAN -eq 1 ]; then
    echo "Cleaning build directory..."
    rm -rf $BUILD_DIR
fi

# Create build directory
if [ ! -d "$BUILD_DIR" ]; then
    echo "Creating build directory..."
    mkdir -p $BUILD_DIR
fi

# Navigate to build directory
cd $BUILD_DIR

# Configure with CMake
echo "Configuring with CMake..."
cmake .. -DCMAKE_BUILD_TYPE=$CONFIG

# Build
echo "Building ($CONFIG configuration)..."
make -j$(nproc 2>/dev/null || sysctl -n hw.ncpu 2>/dev/null || echo 4)

echo ""
echo "Build completed successfully!"

# Run example if requested
if [ $RUN -eq 1 ]; then
    echo ""
    echo "Running example: $EXAMPLE"
    
    EXE_PATH="examples/example_$EXAMPLE"
    
    if [ -f "$EXE_PATH" ]; then
        ./$EXE_PATH
    else
        echo "Example not found: $EXE_PATH"
        echo "Available examples: basic, html, full"
    fi
fi

cd ..

echo ""
echo "Usage examples:"
echo "  ./build.sh                          # Build Release"
echo "  ./build.sh --debug                  # Build Debug"
echo "  ./build.sh --clean                  # Clean and build"
echo "  ./build.sh --run --example basic    # Build and run example"
echo ""
