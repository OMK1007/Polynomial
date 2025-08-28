cmake_minimum_required(VERSION 3.10)
project(PolynomialSolver)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add executable
add_executable(polynomial_solver polynomial_solver.cpp)

# Set compiler flags for better optimization
if(MSVC)
    target_compile_options(polynomial_solver PRIVATE /O2)
else()
    target_compile_options(polynomial_solver PRIVATE -O2)
endif()
