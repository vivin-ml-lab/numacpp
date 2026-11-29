<div align="center">
  <img src="logo.jpg" alt="Numa Logo" width="220"/>
</div>

# Numa

> **Numa** — A NumPy-inspired, header-only C++ library for multi-dimensional array operations.

[![Language](https://img.shields.io/badge/language-C%2B%2B-blue.svg)](https://isocpp.org/)
[![Standard](https://img.shields.io/badge/standard-C%2B%2B11-brightgreen.svg)](https://en.cppreference.com/w/cpp/11)
[![License](https://img.shields.io/badge/license-MIT-green.svg)](LICENSE)
[![Platform](https://img.shields.io/badge/platform-Windows%20%7C%20Linux%20%7C%20macOS-lightgrey.svg)]()

---

## Overview

**Numa** is a lightweight, header-only C++ implementation of the fundamental features of Python's NumPy library. It provides multi-dimensional integer array support (`NumaArray`) and a rich set of operations commonly used in scientific computing, numerical analysis, and machine learning — all in a single-file include.

Numa brings the NumPy workflow to native C++:

- No external dependencies — just drop in `numa.hpp`  
- Built-in memory management with explicit allocation and deletion helpers  
- Full suite of arithmetic, linear-algebra, and mathematical functions  
- Strassen's divide-and-conquer matrix multiplication for square matrices  
- Friendly error messages via `cerr` for shape mismatches and invalid inputs  

This project is part of the **numpyinc++** ecosystem, which also includes [Neupy](neupy/) — a C implementation of similar NumPy primitives.

---

## Repository Layout

```
numpyinc++/
├── numa.hpp          ← Single-header library (include this in your project)
├── test.cpp          ← Built-in demo / test driver
├── logo.jpg          ← Project logo
├── LICENSE           ← MIT License
├── README.md         ← This file
└── neupy/            ← C implementation (separate sub-project)
    ├── neuarray.h    ← C implementation of NumPy primitives
    ├── logo.png
    └── README.md
```

---

## Features

| Category | Capability |
|---|---|
| **Array Creation** | `createNumaArray`, `zeros`, `ones`, `eye`, `randint` |
| **Array Inspection** | `showNumaArray`, `lenNumaArray`, `compNumaArray`, `max`, `mean` |
| **Arithmetic** | `add`, `subtract`, `product`, `divide`, `neg` |
| **Math Functions** | `sqrt_NumaArray`, `exp`, `pow` |
| **Trigonometry** | `sin`, `cos`, `tan` |
| **Linear Algebra** | `matrix_multiply`, `matrix_multiply2D`, `strassen_multiply`, `transpose` |
| **Reshaping** | `reshape`, `copyNumaArray` |
| **Memory** | `delNumaArray` |

---

## Prerequisites

| Tool | Minimum Version | Notes |
|---|---|---|
| C++ compiler (g++, clang++, MSVC) | C++11 | Any modern compiler works |
| `<math.h>` / `<cmath>` | — | Required for `sqrt`, `exp`, `pow`, `sin`, `cos`, `tan` |
| `<cstring>` | — | Required for `memcpy` |
| `<stdexcept>` | — | Required for error types |

No build system is required — Numa is a single header file.

---

## How to Include

### Step 1 — Copy the header

Place `numa.hpp` anywhere in your project, for example:

```
your_project/
├── include/
│   └── numa.hpp
└── main.cpp
```

### Step 2 — Include in your source file

```cpp
#include "numa.hpp"       // if numa.hpp is in the same directory
// — or —
#include "include/numa.hpp"   // adjust path as needed
```

> **Note:** `numa.hpp` already pulls in `<iostream>`, `<cstring>`, `<math.h>`, and `<stdexcept>` internally, so you do not need to add those separately.

---

## Compilation

### Linux / macOS (g++ or clang++)

```bash
# Compile your file that includes numa.hpp
g++ -std=c++11 -o my_program main.cpp -lm

# Run it
./my_program
```

### Windows (MinGW / MSYS2)

```bash
g++ -std=c++11 -o my_program.exe main.cpp -lm
my_program.exe
```

### Windows (MSVC — Developer Command Prompt)

```cmd
cl /EHsc /std:c++14 main.cpp
main.exe
```

### Compile and run the built-in test

```bash
# From the repository root
g++ -std=c++11 -o test test.cpp -lm
./test          # Linux/macOS
test.exe        # Windows
```

---

## API Reference

### Data Structure

```cpp
struct NumaArray {
    int*  val;    // flat array of integer values (row-major)
    int   dim;    // number of dimensions
    int*  shape;  // shape[0..dim-1] — size along each axis
    int   size;   // total number of elements = product of shape
};
```

Values are stored in **row-major (C) order**, identical to NumPy's default layout.

---

### 1. Array Creation

#### `createNumaArray`
Allocates an uninitialised (zero-initialised by `new int[n]()`) NumaArray.

```cpp
NumaArray* createNumaArray(const int* shape, int dim);
```

```cpp
int shape[] = {3, 4};
NumaArray* arr = createNumaArray(shape, 2);   // 3×4 array, values = 0
```

---

#### `zeros`
Creates an array filled with `0`.

```cpp
NumaArray* zeros(const int* shape, int dim);
```

```cpp
int shape[] = {2, 3};
NumaArray* z = zeros(shape, 2);
// [[0, 0, 0],
//  [0, 0, 0]]
```

---

#### `ones`
Creates an array filled with `1`.

```cpp
NumaArray* ones(const int* shape, int dim);
```

```cpp
int shape[] = {2, 2};
NumaArray* o = ones(shape, 2);
// [[1, 1],
//  [1, 1]]
```

---

#### `eye`
Creates a 2D identity matrix (1s on the main diagonal, 0s elsewhere). Requires `dim == 2`.

```cpp
NumaArray* eye(const int* shape, int dim);
```

```cpp
int shape[] = {3, 3};
NumaArray* I = eye(shape, 2);
// [[1, 0, 0],
//  [0, 1, 0],
//  [0, 0, 1]]
```

---

#### `randint`
Fills a new array with random integers in `[low, high)`.

```cpp
NumaArray* randint(NumaArray* n1, int low, int high, int* shape, int dim);
```

```cpp
int shape[] = {2, 4};
NumaArray* r = randint(nullptr, 0, 100, shape, 2);  // values in [0, 100)
```

---

### 2. Array Inspection

#### `showNumaArray`
Prints the shape, size, and contents of a NumaArray to `stdout`.

```cpp
void showNumaArray(const NumaArray* n1);
```

```cpp
showNumaArray(arr);
// NumaArray | Shape: (3, 4) | Size: 12
// 0 1 2 3
// 4 5 6 7
// 8 9 10 11
```

---

#### `lenNumaArray`
Returns the total number of elements given a shape and dimension count.

```cpp
int lenNumaArray(const int* shape, int dim);
```

```cpp
int shape[] = {3, 4};
int total = lenNumaArray(shape, 2);   // → 12
```

---

#### `compNumaArray`
Returns `true` if two arrays have the same shape and identical values.

```cpp
bool compNumaArray(const NumaArray* n1, const NumaArray* n2);
```

---

#### `max`
Returns the maximum integer value in the array.

```cpp
int max(NumaArray* n1);
```

---

#### `mean`
Returns the arithmetic mean of all elements as a `double`.

```cpp
double mean(NumaArray* n1);
```

---

### 3. Arithmetic Operations

All binary operations require both arrays to have **identical shape**. They return a newly allocated `NumaArray*` or `nullptr` on error.

#### `add`
```cpp
NumaArray* add(const NumaArray* n1, const NumaArray* n2);
```

#### `subtract`
```cpp
NumaArray* subtract(const NumaArray* n1, const NumaArray* n2);
```

#### `product`
Element-wise multiplication (Hadamard product, **not** matrix multiply).

```cpp
NumaArray* product(const NumaArray* n1, const NumaArray* n2);
```

#### `divide`
Element-wise integer division. Prints a `ZeroDivisionError` warning on zero divisors.

```cpp
NumaArray* divide(const NumaArray* n1, const NumaArray* n2);
```

#### `neg`
Negates each element of `n1` in-place and returns a blank copy of the same shape.

```cpp
NumaArray* neg(NumaArray* n1);
```

---

### 4. Mathematical Functions

#### `sqrt_NumaArray`
Applies `sqrt()` element-wise.

```cpp
NumaArray* sqrt_NumaArray(NumaArray* n1);
```

#### `exp`
Applies `e^x` element-wise.

```cpp
NumaArray* exp(NumaArray* n1);
```

#### `pow`
Raises each element to the exponent `expn`.

```cpp
NumaArray* pow(NumaArray* n1, double expn);
```

---

### 5. Trigonometric Functions

All trig functions apply the corresponding operation element-wise (input expected in **radians**).

```cpp
NumaArray* sin(NumaArray* n1);
NumaArray* cos(NumaArray* n1);
NumaArray* tan(NumaArray* n1);
```

---

### 6. Linear Algebra

#### `matrix_multiply2D`
Standard O(n³) matrix multiplication for 2-D arrays. Requires `A.shape[1] == B.shape[0]`.

```cpp
NumaArray* matrix_multiply2D(NumaArray* A, NumaArray* B);
```

#### `matrix_multiply`
General matrix multiplication supporting N-D arrays. Automatically switches to `strassen_multiply` when both inputs are equal-sized **square** 2D matrices.

```cpp
NumaArray* matrix_multiply(NumaArray* A, NumaArray* B);
```

#### `strassen_multiply`
Divide-and-conquer Strassen algorithm for **square matrices whose side length is a power of 2**. O(n^2.807) complexity.

```cpp
NumaArray* strassen_multiply(NumaArray* A, NumaArray* B);
```

#### `transpose`
Transposes a **2-D** NumaArray (rows ↔ columns). Returns `nullptr` for non-2D inputs.

```cpp
NumaArray* transpose(const NumaArray* n1);
```

```cpp
// Shape (3, 2) → (2, 3)
NumaArray* t = transpose(arr);
```

---

### 7. Reshaping & Copying

#### `reshape`
Returns a new array with `new_shape` / `new_dim` that shares the same flat data. Total element count must be preserved.

```cpp
NumaArray* reshape(NumaArray* n1, int* new_shape, int new_dim);
```

```cpp
int old_shape[] = {6};
NumaArray* flat = ones(old_shape, 1);      // [1, 1, 1, 1, 1, 1]

int new_shape[] = {2, 3};
NumaArray* mat = reshape(flat, new_shape, 2);   // [[1,1,1],[1,1,1]]
```

#### `copyNumaArray`
Returns a deep copy of a NumaArray.

```cpp
NumaArray* copyNumaArray(NumaArray* n1);
```

---

### 8. Memory Management

Every function that returns a `NumaArray*` allocates heap memory. **Always free arrays when done:**

```cpp
void delNumaArray(NumaArray* n1);
```

```cpp
delNumaArray(arr);   // frees shape[], val[], and the struct itself
arr = nullptr;       // good practice
```

> ⚠️ Numa does not use smart pointers. Missing a `delNumaArray` call will leak memory.

---

## Quick-Start Example

```cpp
#include <iostream>
#include "numa.hpp"

int main() {
    // --- Create two 3×3 arrays ---
    int shape[] = {3, 3};

    NumaArray* A = ones(shape, 2);     // all 1s
    NumaArray* B = eye(shape, 2);      // identity matrix

    // --- Arithmetic ---
    NumaArray* C = add(A, B);

    std::cout << "A + I =\n";
    showNumaArray(C);

    // --- Matrix multiply ---
    NumaArray* D = matrix_multiply(A, C);

    std::cout << "\nA @ (A + I) =\n";
    showNumaArray(D);

    // --- Inspect ---
    std::cout << "\nMax value: " << max(D) << "\n";
    std::cout << "Mean value: " << mean(D) << "\n";

    // --- Reshape ---
    int flat_shape[] = {9};
    NumaArray* flat = reshape(D, flat_shape, 1);
    std::cout << "\nFlattened:\n";
    showNumaArray(flat);

    // --- Free all memory ---
    delNumaArray(A);
    delNumaArray(B);
    delNumaArray(C);
    delNumaArray(D);
    delNumaArray(flat);

    return 0;
}
```

**Compile and run:**

```bash
g++ -std=c++11 -o example main.cpp -lm && ./example
```

---

## Running the Built-in Test (`test.cpp`)

`test.cpp` demonstrates 8×8 matrix multiplication using `matrix_multiply2D` (and internally Strassen for square power-of-2 dimensions):

```bash
# From the repository root
g++ -std=c++11 -o test test.cpp -lm

# Run
./test          # Linux / macOS
test.exe        # Windows
```

**Expected output (abbreviated):**

```
Matrix A:
NumaArray | Shape: (8, 8) | Size: 64
1 2 3 4 5 6 7 8
9 10 11 12 ...

Matrix B:
NumaArray | Shape: (8, 8) | Size: 64
64 63 62 61 ...

Strassen Result:
NumaArray | Shape: (8, 8) | Size: 64
...
```

---

## Error Handling

Numa prints descriptive messages to `cerr` for common mistakes:

| Situation | Message |
|---|---|
| Null / non-positive shape | `Error: Invalid dimensions \| NumaArray` |
| Shape mismatch in arithmetic | `Shape mismatch \| NumaArray shape` |
| Division by zero | `ZeroDivisionError: Can't divide by zero` |
| Wrong dimension for transpose | `Error: Transpose requires a 2D array` |
| Wrong shapes for matrix multiply | `Array shapes are not equal \| matrix multiplication not possible.` |
| Reshape changes element count | `New shape has different number of elements than the original array` |
| Non-2D input to `eye` | `eye() currently only supports 2D arrays` |

All functions that allocate memory return `nullptr` on failure — check return values before use.

---

## Comparison: Numa vs Neupy

Both libraries live in this repository and implement the NumPy spirit in different languages:

| Feature | **Numa** (`numa.hpp`) | **Neupy** (`neupy/neuarray.h`) |
|---|---|---|
| Language | C++ | C |
| Array type | `NumaArray` (struct) | `NeuArray` (struct) |
| Memory | Manual (`new`/`delete`) | Manual (`malloc`/`free`) |
| Identity matrix | `eye()` ✅ | — |
| Strassen multiply | ✅ | ✅ |
| Trig functions | `sin`, `cos`, `tan` ✅ | `sin`, `cos`, `tan` ✅ |
| Reshape | `reshape()` ✅ | `reshape()` ✅ |
| Data type | `int` | `double` |

---

## Project Structure Details

```
numpyinc++/
├── numa.hpp        Main library — include this in your project
│                   Contains: NumaArray struct + all functions listed above
├── test.cpp        Standalone demo: 8×8 matrix multiply (Strassen path)
├── logo.jpg        Numa project logo
├── LICENSE         MIT License (© 2026 divgunjan)
└── neupy/          C implementation (separate sub-project)
    ├── neuarray.h
    ├── logo.png
    └── README.md
```

---

## License

Numa is released under the **MIT License**. See [`LICENSE`](LICENSE) for the full text.

---

## Related Projects

- **[Neupy](neupy/)** — C implementation of NumPy array primitives; inspiration and companion to Numa.

---

<div align="center">
  Made with ❤️ by <a href="https://github.com/divgunjan">divgunjan</a>
</div>