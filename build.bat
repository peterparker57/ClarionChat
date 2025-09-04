@echo off
echo Building ClarionChat DLL...

:: Create build directory if it doesn't exist
if not exist build mkdir build

:: Change to build directory
cd build

:: Configure with CMake
echo Configuring with CMake...
cmake .. -A Win32

:: Build with Visual Studio
echo Building with Visual Studio...
cmake --build . --config Release

:: Check if build was successful
if %ERRORLEVEL% EQU 0 (
    echo Build successful!
    echo DLL location: %CD%\bin\Release\ClarionChat.dll
) else (
    echo Build failed with error code %ERRORLEVEL%
)

:: Return to original directory
cd ..

pause