<div align="center">
  <img src="logo.jpg" alt="Numa Logo" width="200"/>
</div>

# Numa

> **Numa** — A NumPy-inspired, header-only C++ library for multi-dimensional array operations.

[![Language](https://img.shields.io/badge/language-C%2B%2B-blue.svg)](https://isocpp.org/)
[![Standard](https://img.shields.io/badge/standard-C%2B%2B11-brightgreen.svg)](https://en.cppreference.com/w/cpp/11)
[![License](https://img.shields.io/badge/license-MIT-green.svg)](LICENSE)

---

## Overview

**Numa** is a lightweight, header-only C++ implementation of fundamental NumPy features. It provides multi-dimensional integer array support (`NumaArray`) with operations for scientific computing and numerical analysis — all in a single header file.

- No external dependencies — just include `numa.hpp`
- Manual memory management with explicit allocation/deletion helpers
- Full suite of arithmetic, linear-algebra, and mathematical functions
- Strassen's divide-and-conquer matrix multiplication for square matrices
- Error messages via `cerr` for shape mismatches and invalid inputs

---

## Key Features

- **Multi-dimensional arrays** — Create arrays with arbitrary dimensions
- **Element-wise math** — Addition, subtraction, multiplication, division
- **Matrix operations** — Standard and Strassen algorithms
- **Reshape & transpose** — Change dimensions or transpose 2D matrices
- **Random arrays** — Generate arrays with random integers
- **Trigonometric & exponential** — `sin`, `cos`, `tan`, `sqrt`, `exp`, `pow`
- **Statistical functions** — `max`, `mean`

---

## Function Categories

| Category | Notable Functions |
|---|---|
| **Array Creation** | `createNumaArray`, `zeros`, `ones`, `eye`, `randint` |
| **Inspection** | `showNumaArray`, `lenNumaArray`, `compNumaArray`, `max`, `mean` |
| **Arithmetic** | `add`, `subtract`, `product`, `divide`, `neg` |
| **Math** | `sqrt_NumaArray`, `exp`, `pow` |
| **Trigonometry** | `sin`, `cos`, `tan` |
| **Linear Algebra** | `matrix_multiply`, `matrix_multiply2D`, `strassen_multiply`, `transpose` |
| **Reshaping** | `reshape`, `copyNumaArray` |
| **Memory** | `delNumaArray` |

---

## Data Structure

```cpp
struct NumaArray {
    int*  val;    // flat array data (row-major)
    int   dim;    // number of dimensions
    int*  shape;  // shape[0..dim-1]
    int   size;   // total elements = product of shape
};
```

---

## Compilation

```bash
# Linux / macOS
g++ -std=c++11 -o my_program main.cpp -lm

# Windows (MinGW)
g++ -std=c++11 -o my_program.exe main.cpp -lm

# Windows (MSVC)
cl /EHsc /std:c++14 main.cpp
```

The `-lm` flag links the math library (required for `sqrt`, `exp`, `pow`, `sin`, `cos`, `tan`).

---

## How to Use

### 1. Include the header

Place `numa.hpp` in your project and include it:

```cpp
#include "numa.hpp"
```

> `numa.hpp` already includes `<iostream>`, `<cstring>`, `<math.h>`, and `<stdexcept>` internally.

### 2. Basic Example

```cpp
#include <iostream>
#include "numa.hpp"

int main() {
    int shape[] = {3, 3};

    // Create arrays
    NumaArray* A = ones(shape, 2);   // 3×3 filled with 1s
    NumaArray* B = eye(shape, 2);    // 3×3 identity matrix

    // Element-wise addition
    NumaArray* C = add(A, B);
    std::cout << "A + I:\n";
    showNumaArray(C);

    // Matrix multiplication
    NumaArray* D = matrix_multiply(A, C);
    std::cout << "\nA @ (A + I):\n";
    showNumaArray(D);

    // Inspect
    std::cout << "\nMax: " << max(D) << ", Mean: " << mean(D) << "\n";

    // Reshape
    int flat_shape[] = {9};
    NumaArray* flat = reshape(D, flat_shape, 1);
    std::cout << "\nFlattened:\n";
    showNumaArray(flat);

    // Free memory
    delNumaArray(A);
    delNumaArray(B);
    delNumaArray(C);
    delNumaArray(D);
    delNumaArray(flat);

    return 0;
}
```

**Compile & run:**

```bash
g++ -std=c++11 -o example main.cpp -lm && ./example
```

---

## Run the Built-in Test

`test.cpp` demonstrates 8×8 matrix multiplication using Strassen's algorithm:

```bash
g++ -std=c++11 -o test test.cpp -lm
./test          # Linux/macOS
test.exe        # Windows
```

---

## Memory Management

Every function returning `NumaArray*` allocates on the heap. **Always free arrays:**

```cpp
delNumaArray(arr);  // frees shape[], val[], and the struct
arr = nullptr;
```

> ⚠️ Numa uses manual memory management. Missing `delNumaArray` will leak memory.

---

## License

MIT License — see [`LICENSE`](LICENSE) for details.

---

<div align="center">
  Made with ❤️ by <a href="https://github.com/divgunjan">divgunjan</a>
</div>