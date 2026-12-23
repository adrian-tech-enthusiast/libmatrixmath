# libmatrixmath

| **Language** | **Coverage** |
|---|---|
| ![C11](.github/language.svg) | [![coverage](.github/coverage.svg)](https://github.com/adrian-tech-enthusiast/libmatrixmath/actions/workflows/unit-tests.yml) |

A C library for linear algebra with vectors and matrices of `double`, stored in row-major order. Its
Cholesky factorization is the algorithm in
[Higham's article of 2009](https://doi.org/10.1002/wics.18).

## Features

- **Vectors:** sums, differences, the dot product, the Hadamard product, scaling, and a function of
  your own applied to each value.
- **Matrices:** sums, differences, products, scaling and transposition.
- **Cholesky factorization:** factor a symmetric positive-definite matrix, and solve A x = b with
  the factor.
- **Your storage or a new object:** the functions that end in `_dest` write into an object you pass,
  and allocate nothing for the result.
- **Your own random numbers:** filling with random values takes a `double (*uniform)(void *state)`
  and its state, so the library holds no global state.

## Standards and papers

| Source | What the library takes from it | Where |
|---|---|---|
| Nicholas J. Higham, [Cholesky factorization](https://doi.org/10.1002/wics.18) (WIREs Computational Statistics, 2009; also [free to read](https://eprints.maths.manchester.ac.uk/1199/)), the section "Computation" | the first algorithm, which computes the factor | `matrix_cholesky_dest()` |
| the same, the end of the section | the two triangular systems that solve A x = b | `matrix_cholesky_solve_dest()` |

What is different:

- **The factor is lower triangular:** the library computes L row by row, with A = L * L^T. The article
  computes R column by column, with A = R^T * R. R is the transpose of L, so the steps are the same.
- **No blocks:** the article also describes a version that works on blocks, which is faster for large
  matrices. This library doesn't have it.

## Requirements

You need a C compiler, such as `gcc` or `clang`. This library comes first:

| Library | Version | What it does here |
|---|---|---|
| [liballocator](https://github.com/adrian-tech-enthusiast/liballocator#installation) | [1.0.0](https://github.com/adrian-tech-enthusiast/liballocator/releases/tag/v1.0.0) or later | gives the memory, and lets your program replace where it comes from |

## Installation

The newest version is on the
[releases page](https://github.com/adrian-tech-enthusiast/libmatrixmath/releases). These commands
install version 3.0.0:

1. Download the library and its header:

   ```bash
   VERSION=v3.0.0
   sudo curl -fL https://github.com/adrian-tech-enthusiast/libmatrixmath/releases/download/$VERSION/libmatrixmath.so -o /usr/local/lib/libmatrixmath.so
   sudo curl -fL https://raw.githubusercontent.com/adrian-tech-enthusiast/libmatrixmath/$VERSION/include/matrixmath.h -o /usr/local/include/matrixmath.h
   ```

2. Tell the system where it is. The second command prints the path when it is found:

   ```bash
   sudo ldconfig
   ldconfig -p | grep libmatrixmath.so
   ```

To put the library into your program instead, link `libmatrixmath.a` from the same release, and
`liballocator.a` after it. To build both yourself, clone the repository, run `.github/build.sh`, and
then `sudo .github/build.sh install`, which writes to `/usr/local`, or to the folder in `PREFIX`.

## Usage

### Example

It multiplies two matrices:

```c
#include <matrixmath.h>
#include <stdio.h>

int main(void) {
  // Define the values of the two matrices, one row after the other.
  double a_data[4] = {1, 2, 3, 4};
  double b_data[4] = {5, 6, 7, 8};

  // Create the matrices from the arrays of values.
  struct matrix *matrix_a = matrix_from_array(a_data, 2, 2);
  struct matrix *matrix_b = matrix_from_array(b_data, 2, 2);

  // Multiply the matrices: the result has the first matrix's rows and the second matrix's columns.
  struct matrix *matrix_c = matrix_mul(matrix_a, matrix_b);

  // Print the result.
  printf("Result of A * B:\n");
  matrix_print(matrix_c);

  // Free the three matrices.
  matrix_destroy(matrix_a);
  matrix_destroy(matrix_b);
  matrix_destroy(matrix_c);
  return 0;
}
```

It prints their product:

```text
Result of A * B:
[
 [ 19.0000000000000  22.0000000000000 ]
 [ 43.0000000000000  50.0000000000000 ]
]
```

### Compiling

Save an example as `my_program.c`, and link it with both libraries:

```bash
gcc -o my_program my_program.c -lmatrixmath -lallocator -lm
```

## API

Each function is described in [`include/matrixmath.h`](include/matrixmath.h). The names say what
they work on:

| Function | What it does |
|---|---|
| `vector_create()`, `vector_create_zeros()`, `vector_create_with_value()`, `vector_create_random()`, `vector_create_multiple()` | make vectors |
| `matrix_create()`, `matrix_create_random()`, `matrix_from_array()` | make matrices |
| `vector_get()`, `vector_set()`, `matrix_get()`, `matrix_set()` | read and write one value, inside the bounds only |
| `vector_fill()`, `vector_fill_random()`, `matrix_fill()`, `matrix_fill_random()`, `matrix_fill_from_array()` | set every value |
| `vector_clone()`, `vector_copy()`, `vector_concatenate()`, `matrix_copy()` | copy and join |
| `vector_add()`, `vector_sub()`, `vector_scalar_mul()`, `vector_scalar_sub()`, `vector_dot_product()`, `vector_hadamard_product()`, `vector_walk()` | calculate with vectors |
| `matrix_add()`, `matrix_sub()`, `matrix_mul()`, `matrix_scalar_mul()`, `matrix_mul_vector()`, `matrix_transpose()` | calculate with matrices |
| `matrix_cholesky_dest()`, `matrix_cholesky_solve_dest()` | factor a matrix, and solve with the factor |
| `matrix_to_vector()`, `vector_to_matrix()` | convert one into the other |
| `vector_print()`, `vector_println()`, `matrix_print()` | print |
| `vector_destroy()`, `vector_destroy_multiple()`, `matrix_destroy()` | free |

## Contributing

Bug reports and pull requests are welcome.

1. Fork the repository, and create a branch for your change.
2. Make the change with a test for it, and run `.github/build.sh`, which builds the library and runs
   the tests.
3. Open a pull request that says what you changed and why.

## License

This library is licensed under the GNU General Public License v3.0. See [LICENSE](LICENSE).

## Contact

Mr. Adrián Morelos, <adrian.tech.enthusiast@gmail.com>
