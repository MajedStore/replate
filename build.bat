@echo off
rem Compiles the Replate server with g++ (MinGW-w64).
rem Usage:  build.bat        -> builds backend\replate.exe
rem         build.bat test   -> builds and runs backend\tests.exe
setlocal
cd /d "%~dp0"
chcp 65001 >nul

where g++ >nul 2>nul
if errorlevel 1 (
    echo g++ was not found. Install MinGW-w64, for example:
    echo     winget install BrechtSanders.WinLibs.POSIX.UCRT
    echo   or  scoop install gcc
    echo Then open a new terminal and run build.bat again.
    exit /b 1
)

if /i "%1"=="test" goto test

echo Building Replate server (this takes about a minute the first time)...
g++ -std=c++17 -O2 -Wall -o backend\replate.exe backend\main.cpp -lws2_32 -static
if errorlevel 1 (
    echo Build failed.
    exit /b 1
)
echo Build finished: backend\replate.exe
exit /b 0

:test
echo Building tests...
g++ -std=c++17 -O2 -Wall -o backend\tests.exe backend\tests.cpp
if errorlevel 1 exit /b 1
if not exist test_data mkdir test_data
backend\tests.exe
set RESULT=%errorlevel%
rmdir /s /q test_data
exit /b %RESULT%
