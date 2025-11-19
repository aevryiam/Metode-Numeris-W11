# Numerical Methods - Week 11 Assignment

## Student Identity

- **Name**: Ilham Yusuf Wi'am
- **NIM**: 24/539979/TK/59890
- **Program**: Electrical Engineering
- **Course**: Numerical Methods (Metode Numerik)

---

## Project Overview

This project contains implementations of various **Numerical Differentiation** and **Numerical Integration** methods in C++. The programs demonstrate fundamental concepts in numerical analysis with practical examples and comparisons to analytical solutions.

---

## Files Description

### 1. `numerical-differentiation.cpp`

Implementation of numerical differentiation methods for approximating derivatives of functions.

**Features:**

- **Forward Difference Method** - First-order approximation using forward step
- **Backward Difference Method** - First-order approximation using backward step
- **Central Difference Method** - Second-order approximation using symmetric points
- **Richardson Extrapolation** - Higher-order accuracy through iterative refinement

**Test Cases:**

1. Polynomial function: `f(x) = -0.1x⁴ - 0.15x³ - 0.5x² - 0.25x + 1.2`

   - Compares different methods at x = 0.5
   - Calculates error against exact derivative
   - Tests with different step sizes (h = 0.5 and h = 0.25)

2. Trigonometric function: `f(x) = x^cos(x)`
   - Demonstrates Richardson extrapolation
   - Generates extrapolation table
   - Provides best estimate from refined calculations

**Key Concepts:**

- Error analysis and comparison
- Step size effects on accuracy
- Extrapolation for improved precision

---

### 2. `numerical-integration.cpp`

Implementation of numerical integration methods for approximating definite integrals.

**Features:**

- **Trapezoidal Rule (Multiple Application)** - Composite trapezoidal approximation
- **Romberg Integration** - Richardson extrapolation applied to trapezoidal rule
- **Gauss Quadrature (3-Point)** - High-accuracy integration using Gaussian nodes

**Interactive Capabilities:**

- User-defined integration bounds (a, b)
- Customizable number of segments/subdivisions
- Automatic error calculation against analytical solution

**Test Function:**

- Default: `f(x) = x²`
- Exact solution: `∫x² dx = x³/3`
- Modifiable for other functions (e.g., sin(x), exponential functions)

**Output Includes:**

- Trapezoidal approximation
- Complete Romberg table showing refinement levels
- Gauss Quadrature result
- Error comparison for all methods

---

## Mathematical Methods Reference

### Differentiation Methods

**Forward Difference:**

```
f'(x) ≈ [f(x+h) - f(x)] / h
```

**Backward Difference:**

```
f'(x) ≈ [f(x) - f(x-h)] / h
```

**Central Difference:**

```
f'(x) ≈ [f(x+h) - f(x-h)] / (2h)
```

**Richardson Extrapolation:**

```
D(n,m) = [4^m · D(n,m-1) - D(n-1,m-1)] / (4^m - 1)
```

### Integration Methods

**Trapezoidal Rule:**

```
I ≈ (h/2) · [f(x₀) + 2·Σf(xᵢ) + f(xₙ)]
```

**Romberg Integration:**

```
R(n,m) = [4^m · R(n,m-1) - R(n-1,m-1)] / (4^m - 1)
```

**Gauss Quadrature (3-Point):**

```
I ≈ Σ cᵢ · f(xᵢ)
where xᵢ are Gaussian nodes and cᵢ are weights
```

---

## Compilation & Execution

### Prerequisites

- C++ compiler with C++11 support or later (g++, MinGW, MSVC, etc.)
- Standard Template Library (STL)

### Compile Commands

**For numerical-differentiation.cpp:**

```bash
g++ numerical-differentiation.cpp -o differentiation.exe
```

**For numerical-integration.cpp:**

```bash
g++ numerical-integration.cpp -o integration.exe
```

### Run Programs

**Differentiation:**

```bash
./differentiation.exe
```

Output will automatically display comparisons and Richardson extrapolation table.

**Integration:**

```bash
./integration.exe
```

Follow the interactive prompts:

1. Enter lower bound (a)
2. Enter upper bound (b)
3. Enter number of segments for trapezoidal rule
4. Enter maximum order for Romberg method

---

## Example Output

### Differentiation Program

```
=== IMPLEMENTASI METODE DIFERENSIASI NUMERIK ===

Kasus 1: f(x) = -0.1x^4 - 0.15x^3 - 0.5x^2 - 0.25x + 1.2
Titik x = 0.5, Nilai Eksak f'(0.5) = -0.9125

A. Step size h = 0.5
Forward Diff       | Hasil: -0.850000   | Error: 6.8493%
Backward Diff      | Hasil: -0.975000   | Error: 6.8493%
Central Diff       | Hasil: -0.912500   | Error: 0.0000%
...
```

### Integration Program

```
=== Program Integrasi Numerik C++ ===
Fungsi yang diuji: f(x) = x^2
Masukkan batas bawah (a): 0
Masukkan batas atas (b): 2

--- Metode Trapezoida ---
Masukkan jumlah segmen (n): 4
Hasil Trapezoida: 2.625000
...
```

---

## Learning Objectives

1. **Understand numerical approximation techniques** for calculus operations
2. **Compare accuracy** of different numerical methods
3. **Analyze error behavior** with varying parameters
4. **Implement Richardson extrapolation** for accuracy improvement
5. **Apply numerical methods** to functions without analytical solutions

---

## References

- Lec1_1_Numerical Differentiation.pdf
- Lec1_Numerical Integration.pdf
- Numerical Analysis textbooks (Burden & Faires, Chapra & Canale)

---

## Notes

- The programs use **double precision** floating-point arithmetic
- Step sizes and segment numbers significantly affect accuracy
- Central difference typically provides better accuracy than forward/backward
- Romberg integration combines speed and high accuracy
- Gauss Quadrature offers excellent accuracy with fewer function evaluations

---

**Last Updated**: November 19, 2025
