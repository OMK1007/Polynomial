@echo off
echo Building Polynomial Solver...
echo.

REM Check if g++ is available
where g++ >nul 2>nul
if %errorlevel% neq 0 (
    echo Error: g++ compiler not found in PATH
    echo Please install MinGW or another C++ compiler
    echo.
    pause
    exit /b 1
)

REM Compile the program
echo Compiling with g++...
g++ -std=c++17 -O2 -o polynomial_solver.exe polynomial_solver.cpp

if %errorlevel% neq 0 (
    echo.
    echo Compilation failed!
    pause
    exit /b 1
)

echo.
echo Compilation successful!
echo.
echo Running the program...
echo.

REM Run the program
polynomial_solver.exe

echo.
echo Program finished.
pause
