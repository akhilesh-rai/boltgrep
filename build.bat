@echo off
setlocal enabledelayedexpansion

echo =====================================
echo Building C++ Grep Utility...
echo =====================================

:: Check if CMake is available
where cmake >nul 2>nul
if errorlevel 1 (
    echo Error: CMake is not installed or not in PATH
    exit /b 1
)

:: Remove existing build directory
if exist build (
    echo Removing existing build directory...
    rmdir /s /q build
)

:: Create new build directory
mkdir build
cd build

:: Configure with CMake 
echo Configuring with CMake using GCC...
cmake .. -G "MinGW Makefiles"
if errorlevel 1 (
    echo CMake configuration failed!
    exit /b 1
)

:: Build the project in Release mode
echo Building project...
cmake --build . --config Release
if errorlevel 1 (
    echo Build failed!
    exit /b 1
)

:: Run tests using CTest
echo Running tests...
ctest --output-on-failure -C Release
if errorlevel 1 (
    echo Tests failed!
    exit /b 1
)

:: Success message
echo =====================================
echo Build completed successfully!
echo Executable location: build\Release\grep-utility.exe
echo =====================================

cd ..
endlocal
