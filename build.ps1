# Build script for Windows PowerShell

param(
    [string]$Config = "Release",
    [switch]$Clean,
    [switch]$Run,
    [string]$Example = "basic"
)

Write-Host "=== Desktop Framework Build Script ===" -ForegroundColor Cyan
Write-Host ""

$BuildDir = "build"
$ProjectRoot = $PSScriptRoot

# Clean build
if ($Clean) {
    Write-Host "Cleaning build directory..." -ForegroundColor Yellow
    if (Test-Path $BuildDir) {
        Remove-Item -Recurse -Force $BuildDir
    }
}

# Create build directory
if (!(Test-Path $BuildDir)) {
    Write-Host "Creating build directory..." -ForegroundColor Green
    New-Item -ItemType Directory -Path $BuildDir | Out-Null
}

# Navigate to build directory
Set-Location $BuildDir

# Configure with CMake
Write-Host "Configuring with CMake..." -ForegroundColor Green
cmake .. -G "Visual Studio 16 2019" -A x64

if ($LASTEXITCODE -ne 0) {
    Write-Host "CMake configuration failed!" -ForegroundColor Red
    Set-Location $ProjectRoot
    exit 1
}

# Build
Write-Host "Building ($Config configuration)..." -ForegroundColor Green
cmake --build . --config $Config

if ($LASTEXITCODE -ne 0) {
    Write-Host "Build failed!" -ForegroundColor Red
    Set-Location $ProjectRoot
    exit 1
}

Write-Host ""
Write-Host "Build completed successfully!" -ForegroundColor Green

# Run example if requested
if ($Run) {
    Write-Host ""
    Write-Host "Running example: $Example" -ForegroundColor Cyan
    $ExePath = "examples\$Config\example_$Example.exe"
    
    if (Test-Path $ExePath) {
        & $ExePath
    } else {
        Write-Host "Example not found: $ExePath" -ForegroundColor Red
        Write-Host "Available examples: basic, html, full" -ForegroundColor Yellow
    }
}

Set-Location $ProjectRoot

Write-Host ""
Write-Host "Usage examples:" -ForegroundColor Yellow
Write-Host "  .\build.ps1                          # Build Release"
Write-Host "  .\build.ps1 -Config Debug           # Build Debug"
Write-Host "  .\build.ps1 -Clean                  # Clean and build"
Write-Host "  .\build.ps1 -Run -Example basic     # Build and run example"
Write-Host ""
