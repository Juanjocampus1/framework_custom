# Installing CMake on Windows

CMake is required to build the Desktop Framework. Follow these instructions to install it.

## Method 1: Using Installer (Recommended)

### Download
1. Visit https://cmake.org/download/
2. Download "Windows x64 Installer" (cmake-3.XX.X-windows-x86_64.msi)
3. Run the installer

### Installation Options
- ✅ Check "Add CMake to the system PATH for all users" (or current user)
- Click "Next" and complete installation

### Verify Installation
Open a new PowerShell window and run:
```powershell
cmake --version
```

You should see something like:
```
cmake version 3.27.1
CMake suite maintained and supported by Kitware (kitware.com/cmake)
```

## Method 2: Using Chocolatey

If you have Chocolatey installed:

```powershell
# Run PowerShell as Administrator
choco install cmake -y

# Verify
cmake --version
```

## Method 3: Using winget

If you have Windows Package Manager:

```powershell
# Install CMake
winget install Kitware.CMake

# Verify
cmake --version
```

## After Installation

### Configure PATH (if needed)
If CMake is not found after installation:

1. Open "Environment Variables" in Windows
2. Under "System Variables", find "Path"
3. Add CMake bin directory (e.g., `C:\Program Files\CMake\bin`)
4. Restart PowerShell

### Build Desktop Framework

Once CMake is installed:

```powershell
# Navigate to project
cd c:\Users\CampusFP\Desktop\daw\framework-custom

# Create build directory
mkdir build
cd build

# Configure project
cmake .. -DBUILD_EXAMPLES=ON

# Build
cmake --build . --config Release

# Run examples
.\examples\Release\example_basic.exe
.\examples\Release\example_components.exe
.\examples\Release\example_builder.exe
.\examples\Release\example_dfx.exe
```

## Visual Studio Build Tools

If you don't have Visual Studio, you need the build tools:

### Option 1: Visual Studio Community (Full IDE)
1. Download from https://visualstudio.microsoft.com/
2. Install "Desktop development with C++" workload

### Option 2: Build Tools Only
1. Download "Build Tools for Visual Studio" from the same page
2. Install "C++ build tools" workload
3. This is lighter than full Visual Studio

## Alternative: Use Visual Studio Developer Command Prompt

If you have Visual Studio installed, you can use:

1. Open "Developer Command Prompt for VS 2022" (or your version)
2. Navigate to project directory
3. Run CMake commands as shown above

## Troubleshooting

### CMake not found after installation
- Close and reopen PowerShell
- Check PATH environment variable
- Reinstall CMake and ensure "Add to PATH" is checked

### No compiler found
- Install Visual Studio or Build Tools
- Ensure "Desktop development with C++" is installed
- Run from "Developer Command Prompt"

### Permission errors
- Run PowerShell as Administrator
- Check file permissions in project directory

## Quick Reference

```powershell
# Check if CMake is installed
cmake --version

# Check if C++ compiler is available
cl

# List CMake generators
cmake --help

# Configure with specific generator
cmake .. -G "Visual Studio 17 2022"

# Build in Release mode
cmake --build . --config Release

# Build in Debug mode
cmake --build . --config Debug

# Clean build
cmake --build . --clean-first
```

## Next Steps

After installing CMake:
1. Read [BUILD.md](BUILD.md) for detailed build instructions
2. Try [QUICKSTART.md](QUICKSTART.md) to build your first app
3. Explore [examples/](../examples/) for sample code

---

**Need help?** Check the [troubleshooting section](BUILD.md#troubleshooting) in BUILD.md
