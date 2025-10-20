# Desktop Framework - Build Instructions

## Prerequisites

### All Platforms
- CMake 3.15 or higher
- C++17 compatible compiler
- Git

### Windows
- **Visual Studio 2019 or later** (Community Edition is fine)
  - With "Desktop development with C++" workload
  - Windows 10 SDK
- **CMake** from https://cmake.org/download/
- **Git for Windows** from https://git-scm.com/

### Linux (Ubuntu/Debian)
```bash
sudo apt-get update
sudo apt-get install -y \
    build-essential \
    cmake \
    git \
    libx11-dev \
    libxrandr-dev \
    libxinerama-dev \
    libxcursor-dev \
    libxi-dev
```

### Linux (Fedora/RHEL)
```bash
sudo dnf install -y \
    gcc-c++ \
    cmake \
    git \
    libX11-devel \
    libXrandr-devel \
    libXinerama-devel \
    libXcursor-devel \
    libXi-devel
```

### macOS
```bash
# Install Xcode Command Line Tools
xcode-select --install

# Install Homebrew if not already installed
/bin/bash -c "$(curl -fsSL https://raw.githubusercontent.com/Homebrew/install/HEAD/install.sh)"

# Install CMake
brew install cmake
```

## Building

### Quick Build (All Platforms)

```bash
# Clone the repository
git clone https://github.com/yourusername/desktop-framework.git
cd desktop-framework

# Create build directory
mkdir build
cd build

# Configure and build
cmake ..
cmake --build . --config Release

# Run examples
# On Windows:
.\examples\Release\example_basic.exe
# On Linux/macOS:
./examples/example_basic
```

### Detailed Instructions

#### Windows (Visual Studio)

```bash
# Configure for Visual Studio 2019
cmake .. -G "Visual Studio 16 2019" -A x64

# Build
cmake --build . --config Release

# Or open the .sln file in Visual Studio
start DesktopFramework.sln
```

#### Windows (MinGW)

```bash
# Configure for MinGW
cmake .. -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release

# Build
mingw32-make -j4
```

#### Linux/macOS

```bash
# Configure
cmake .. -DCMAKE_BUILD_TYPE=Release

# Build (use all CPU cores)
make -j$(nproc)

# Install (optional)
sudo make install
```

## Build Options

### CMake Options

```bash
# Build examples (default: ON)
cmake .. -DBUILD_EXAMPLES=OFF

# Build shared libraries (default: OFF)
cmake .. -DBUILD_SHARED_LIBS=ON

# Specify build type
cmake .. -DCMAKE_BUILD_TYPE=Debug|Release|RelWithDebInfo|MinSizeRel

# Custom install prefix
cmake .. -DCMAKE_INSTALL_PREFIX=/custom/path
```

### Build Configurations

#### Debug Build
```bash
cmake .. -DCMAKE_BUILD_TYPE=Debug
cmake --build .
```

- Includes debug symbols
- No optimizations
- Useful for development

#### Release Build
```bash
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build .
```

- Full optimizations
- No debug symbols
- Smallest binary size

#### Release with Debug Info
```bash
cmake .. -DCMAKE_BUILD_TYPE=RelWithDebInfo
cmake --build .
```

- Full optimizations
- Includes debug symbols
- Good for profiling

## Verifying the Build

### Run Examples

```bash
# Example 1: Basic window
./examples/example_basic        # Linux/macOS
.\examples\Release\example_basic.exe  # Windows

# Example 2: HTML rendering
./examples/example_html
.\examples\Release\example_html.exe

# Example 3: Full application
./examples/example_full
.\examples\Release\example_full.exe
```

### Check Build Artifacts

```
build/
├── libDesktopFramework.a       # Static library (Linux/macOS)
├── DesktopFramework.lib        # Static library (Windows)
└── examples/
    ├── example_basic
    ├── example_html
    └── example_full
```

## Troubleshooting

### Windows

**Problem:** CMake can't find Visual Studio
```bash
# List available generators
cmake --help

# Specify generator explicitly
cmake .. -G "Visual Studio 16 2019"
```

**Problem:** "Cannot open include file"
- Install Windows SDK via Visual Studio Installer
- Make sure "Desktop development with C++" is installed

### Linux

**Problem:** X11 libraries not found
```bash
# Ubuntu/Debian
sudo apt-get install libx11-dev

# Fedora/RHEL
sudo dnf install libX11-devel
```

**Problem:** Compiler too old
```bash
# Check GCC version (need 7+)
gcc --version

# Update GCC
sudo apt-get install gcc-9 g++-9
export CC=gcc-9
export CXX=g++-9
```

### macOS

**Problem:** Command Line Tools not found
```bash
xcode-select --install
```

**Problem:** CMake not found
```bash
brew install cmake
# Or download from https://cmake.org/download/
```

### Common Issues

**Problem:** "Target 'DesktopFramework' not found"
- Make sure you're in the build directory
- Re-run cmake configuration

**Problem:** Build fails with "C++17 required"
- Update your compiler
- GCC 7+, Clang 5+, or MSVC 2017+

**Problem:** Examples don't run
- Build in Release mode: `cmake --build . --config Release`
- Check that all DLLs are in the same directory (Windows)

## Advanced Build

### Cross-Compilation

#### Linux → Windows (MinGW)
```bash
cmake .. -DCMAKE_TOOLCHAIN_FILE=../cmake/mingw-w64.cmake
make
```

### Custom Compiler

```bash
# Using specific compiler
cmake .. -DCMAKE_CXX_COMPILER=g++-10

# Using Clang
cmake .. -DCMAKE_CXX_COMPILER=clang++
```

### Verbose Build

```bash
# See full compiler commands
cmake --build . --verbose

# Or with make
make VERBOSE=1
```

### Clean Build

```bash
# Remove build directory
cd ..
rm -rf build

# Or clean in-place
cd build
cmake --build . --target clean
```

## IDE Integration

### Visual Studio Code

Install these extensions:
- C/C++ (Microsoft)
- CMake Tools
- CMake

Press `Ctrl+Shift+P` → "CMake: Configure"

### CLion

Open the project root folder. CLion will automatically detect CMakeLists.txt.

### Visual Studio

Open the folder in Visual Studio 2019+. It has native CMake support.

## Testing the Build

Create a simple test program:

```cpp
// test.cpp
#include "Application.h"

int main() {
    DesktopFramework::Application app("Test");
    return app.Initialize(800, 600) ? 0 : 1;
}
```

Compile and link:
```bash
# Linux/macOS
g++ test.cpp -I../include -L. -lDesktopFramework -lX11 -o test

# Windows (Visual Studio)
cl test.cpp /I..\include /link DesktopFramework.lib user32.lib gdi32.lib
```

## Next Steps

After building:
1. Read [QUICKSTART.md](docs/QUICKSTART.md)
2. Explore the examples
3. Check out [API.md](docs/API.md)
4. Start building your app!

## Getting Help

- Check [FAQ](docs/FAQ.md)
- Open an issue on GitHub
- Join our Discord (link in README)

Happy building! 🔨
