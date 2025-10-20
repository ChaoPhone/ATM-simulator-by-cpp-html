@echo off
REM Build the ATM cross-platform project

REM Set the source and build directories
set SRC_DIR=src
set BUILD_DIR=build

REM Create the build directory if it doesn't exist
if not exist %BUILD_DIR% (
    mkdir %BUILD_DIR%
)

REM Compile the source files
g++ -std=c++11 -Wall -Wextra -I %SRC_DIR%\include %SRC_DIR%\*.cpp -o %BUILD_DIR%\atm.exe

REM Check if the build was successful
if %ERRORLEVEL% NEQ 0 (
    echo Build failed!
    exit /B 1
)

echo Build completed successfully!
echo Executable: %BUILD_DIR%\atm.exe
echo Run the application using: %BUILD_DIR%\atm.exe