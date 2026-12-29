# matrixCalc

A matrix calculator built in C from scratch, with no math libraries beyond the standard `math.h`.

I'm building this to practice C (structs, pointers, and dynamic memory) alongside my linear algebra course. The goal is a calculator that can solve and check my homework problems.

**Status: in progress.** The matrix operations below are written, but there is no menu yet. Running the program runs its tests.

## What it does so far

| Operation | Function |
|---|---|
| Add and subtract | `mtrxAdd`, `mtrxSub` |
| Multiply by a scalar | `scalarMult` |
| Multiply two matrices | `mtrxMult` |
| Raise a square matrix to a power (0 or higher) | `mtrxPower` |
| Transpose | `transpose` |
| Identity matrix | `identity` |
| Compare two matrices within a tolerance | `mtrxEquals` |

## Build and run

You need a C compiler such as `gcc`.

```
git clone https://github.com/infinitybagel/matrixCalc.git
cd matrixCalc
gcc -Wall -Wextra main.c matrix.c -o calc -lm
./calc
```

On Windows, run `.\calc.exe` instead of `./calc`.

Each test prints `PASS` or `FAIL`. The last line shows how many `malloc` calls were never freed, which should be 0 when nothing leaks.

## Files

| File | Contents |
|---|---|
| `matrix.h` | the `matrix` struct and function prototypes |
| `matrix.c` | the matrix functions and their tests |
| `main.c` | the program |

## How it works

A matrix stores its size and a pointer to its rows, so it can be any size:

```c
typedef struct {
    int rows, cols;
    double **data;
} matrix;
```

Operations that can fail, such as adding matrices of different sizes, return `1` or `0` and give the result through an `out` pointer:

```c
matrix sum = {0, 0, NULL};

if(mtrxAdd(&A, &B, &sum)){
    printMatrix(&sum);
    freeMatrix(&sum);
}
```

## Planned

- [ ] Row echelon form and reduced row echelon form
- [ ] Solving systems of equations
- [ ] Determinant and inverse
- [ ] Negative powers, using the inverse
- [ ] Reading matrices from the user, with a menu
