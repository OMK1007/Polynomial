# Polynomial Interpolation Solver

This C++ program solves polynomial interpolation problems by reading polynomial roots from a JSON file and finding the coefficients of the polynomial.

## Problem Description

Given a polynomial equation **f(x) = ax² + bx + c** with roots provided in JSON format, the program:
1. Reads and parses the JSON input
2. Decodes Y values from different bases to decimal
3. Uses interpolation to find the coefficients a, b, c
4. Outputs the secret constant C

## Input Format

The JSON input contains:
- `n`: Number of roots provided
- `k`: Minimum roots needed (k = m + 1, where m is polynomial degree)
- Root objects with `base` and `value` fields

Example:
```json
{
  "keys": {"n": 4, "k": 3},
  "1": {"base": "10", "value": "4"},
  "2": {"base": "2", "value": "111"},
  "3": {"base": "10", "value": "12"}
}
```

## How It Works

### 1. Base Decoding
The program converts values from various bases (2, 3, 6, 7, 8, 10, 12, 15, 16) to decimal:
- Base 2: Binary (0, 1)
- Base 3: Ternary (0, 1, 2)
- Base 6: Senary (0-5)
- Base 7: Septenary (0-6)
- Base 8: Octal (0-7)
- Base 10: Decimal (0-9)
- Base 12: Duodecimal (0-9, a, b)
- Base 15: Pentadecimal (0-9, a-e)
- Base 16: Hexadecimal (0-9, a-f)

### 2. Polynomial Interpolation
For a quadratic polynomial f(x) = ax² + bx + c, we need 3 points to solve for the coefficients.

The program uses Cramer's rule to solve the system of equations:
- y₁ = ax₁² + bx₁ + c
- y₂ = ax₂² + bx₂ + c
- y₃ = ax₃² + bx₃ + c

### 3. Coefficient Calculation
- **a**: Coefficient of x² term
- **b**: Coefficient of x term  
- **c**: Constant term (this is the SECRET C)

## Building and Running

### Prerequisites
- C++17 compatible compiler
- CMake 3.10 or higher

### Build Steps
```bash
# Create build directory
mkdir build
cd build

# Configure and build
cmake ..
cmake --build .

# Run the program
./polynomial_solver
```

### Alternative: Direct Compilation
```bash
g++ -std=c++17 -O2 -o polynomial_solver polynomial_solver.cpp
./polynomial_solver
```

## Output

The program outputs:
- Decoded root values
- Polynomial coefficients (a, b, c)
- The polynomial equation
- **SECRET C** (the constant term)
- Verification that the solution satisfies all given roots

## Mathematical Background

### Lagrange Interpolation
For n points (x₁, y₁), (x₂, y₂), ..., (xₙ, yₙ), the polynomial is:
```
f(x) = Σ(yᵢ × Lᵢ(x))
```
where Lᵢ(x) are Lagrange basis polynomials.

### Cramer's Rule
For a system of linear equations, the solution can be found using determinants:
- x = det(Aₓ) / det(A)
- y = det(Aᵧ) / det(A)
- z = det(Aᵦ) / det(A)

## Example Test Case

The included `input.json` contains 10 roots with k=7, indicating a 6th-degree polynomial. The program will use the first 3 points to solve for a quadratic approximation.

## Notes

- The program handles large numbers using `long long` for base decoding
- Error checking ensures valid base conversions and non-singular matrices
- Verification shows how well the solution fits all given data points
- For higher-degree polynomials, the program can be extended to use more interpolation points
