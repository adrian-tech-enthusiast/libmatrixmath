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
  and allocate nothing for the result. Each calculation that gives a vector or a matrix has both
  forms. Only the two Cholesky functions don't: they have the form with `_dest`.
- **Your own random numbers:** a random fill takes your generator and its state in a
  `struct random_fill`, so the library holds no global state. The generator gives numbers that are
  0 or more, and less than 1. Each other number is refused.

## Standards and papers

| Source | What the library takes from it | Where |
|---|---|---|
| Nicholas J. Higham, [Cholesky factorization](https://doi.org/10.1002/wics.18) (WIREs Computational Statistics, 2009; also [free to read](https://eprints.maths.manchester.ac.uk/1199/)), the section "Computation" | the first algorithm, which computes the factor | `matrix_cholesky_dest()` |
| the same, the end of the section | the two triangular systems that solve A x = b | `matrix_cholesky_solve_dest()` |

What is different:

- **The factor is lower triangular:** the library computes L row by row, with A = L * L^T. The
  article computes R column by column, with A = R^T * R. R is the transpose of L, so the steps are
  the same.
- **A limit for each pivot:** the article takes the square root of each pivot, which is above 0 for
  a positive-definite matrix. The library can't know that its matrix is one. So it refuses a pivot
  that rounding alone could have left, as the header describes.
- **No blocks:** the article also describes a version that works on blocks, which is faster for
  large matrices. This library doesn't have it.

## Requirements

You need a C compiler, such as `gcc` or `clang`. This library comes first:

| Library | Version | What it does here |
|---|---|---|
| [liballocator](https://github.com/adrian-tech-enthusiast/liballocator#installation) | [3.2.1](https://github.com/adrian-tech-enthusiast/liballocator/releases/tag/v3.2.1) or later | gives the memory, and lets your program replace where it comes from |

The build also needs this one, which is only a header. `.github/build.sh` fetches it. A program that
uses libmatrixmath doesn't need it:

| Library | Version | What it does here |
|---|---|---|
| [libnum](https://github.com/adrian-tech-enthusiast/libnum#installation) | [1.5.0](https://github.com/adrian-tech-enthusiast/libnum/releases/tag/v1.5.0) or later | has the loops over arrays of numbers |

## Installation

The newest version is on the
[releases page](https://github.com/adrian-tech-enthusiast/libmatrixmath/releases). These commands
install version 4.2.0:

1. Download the library and its header:

   ```bash
   VERSION=v4.2.0
   sudo curl -fL https://github.com/adrian-tech-enthusiast/libmatrixmath/releases/download/$VERSION/libmatrixmath.so -o /usr/local/lib/libmatrixmath.so
   sudo curl -fL https://raw.githubusercontent.com/adrian-tech-enthusiast/libmatrixmath/$VERSION/include/matrixmath.h -o /usr/local/include/matrixmath.h
   ```

2. Tell the system where it is. The second command prints the path when it is found:

   ```bash
   sudo ldconfig
   ldconfig -p | grep libmatrixmath.so
   ```

To put the library into your program instead, download `libmatrixmath.a` from the same release, and
`liballocator.a` from the one of liballocator, and link them in this order:

```bash
gcc -o my_program my_program.c libmatrixmath.a liballocator.a -lm
```

To build the library yourself, clone the repository, run `.github/build.sh`, and then
`sudo .github/build.sh install`, which writes to `/usr/local`, or to the folder in `PREFIX`.

## Usage

### Multiply two matrices

```c
#include <stdlib.h>
#include <matrixmath.h>

/**
 * Multiply two matrices, and print their product.
 *
 * @return int
 *   EXIT_SUCCESS, or EXIT_FAILURE when memory is missing.
 */
int main(void) {
  // The values of the two matrices, one row after the other.
  double a_values[] = {1, 2, 3, 4};
  double b_values[] = {5, 6, 7, 8};
  struct matrix *a = matrix_from_array(a_values, 2, 2);
  struct matrix *b = matrix_from_array(b_values, 2, 2);

  // The product has the rows of the first matrix, and the columns of the second one.
  struct matrix *product = matrix_mul(a, b);
  matrix_print(product);

  // A matrix whose memory is missing is NULL. A product with it is NULL too, so one look at the
  // end is enough: the functions take NULL, and refuse it.
  int exit_status = (product == NULL) ? EXIT_FAILURE : EXIT_SUCCESS;
  matrix_destroy(a);
  matrix_destroy(b);
  matrix_destroy(product);
  return exit_status;
}
```

It prints the product:

```text
[
 [ 19.0000000000000  22.0000000000000 ]
 [ 43.0000000000000  50.0000000000000 ]
]
```

### Solve a system of equations

This program finds x for A x = b. Its objects use arrays of the program, so nothing is allocated,
and nothing has to be freed:

```c
#include <stdio.h>
#include <stdlib.h>
#include <matrixmath.h>

/**
 * Solve a system with two unknowns: 4 x + 2 y = 8, and 2 x + 5 y = 12.
 *
 * @return int
 *   EXIT_SUCCESS, or EXIT_FAILURE when there is no solution.
 */
int main(void) {
  double a_values[] = {4, 2, 2, 5};
  double factor_values[4] = {0};
  double b_values[] = {8, 12};
  double x_values[2] = {0};
  double product_values[2] = {0};
  struct matrix a = {.items = a_values, .rows = 2, .columns = 2};
  struct matrix factor = {.items = factor_values, .rows = 2, .columns = 2};
  struct vector b = {.items = b_values, .count = 2};
  struct vector x = {.items = x_values, .count = 2};
  struct vector product = {.items = product_values, .count = 2};

  // The factor can also take the place of A, but A is needed again below.
  if (matrix_cholesky_dest(&a, &factor) != 0) {
    fprintf(stderr, "The matrix isn't positive definite.\n");
    return EXIT_FAILURE;
  }

  // One factor solves the system for as many b as you like.
  if (matrix_cholesky_solve_dest(&factor, &b, &x) != 0) {
    fprintf(stderr, "The solution has a value that isn't finite.\n");
    return EXIT_FAILURE;
  }
  vector_print(&x);

  // A times the solution is b again, but for the rounding.
  if (matrix_mul_vector_dest(&a, &x, &product) != 0) {
    fprintf(stderr, "The sizes of A and x don't fit.\n");
    return EXIT_FAILURE;
  }
  vector_print(&product);
  return EXIT_SUCCESS;
}
```

It prints x and y, and then the two sums:

```text
[1.0000000000000, 2.0000000000000]
[8.0000000000000, 12.0000000000000]
```

Two mistakes look like right calls, and no function can notice them:

- **A in place of its factor,** when A has only zeros above its diagonal: it's a diagonal matrix, or
  only its lower triangle was stored. The solve then gives a wrong solution.
- **A matrix that is factored twice,** as with a second `matrix_cholesky_dest(&a, &a)`: it gives a
  factor of the factor.

### Compiling

Save an example as `my_program.c`, and link it with both libraries:

```bash
gcc -o my_program my_program.c -lmatrixmath -lallocator -lm
```

## API

Each function is described in [`include/matrixmath.h`](include/matrixmath.h): first those for
vectors and then those for matrices, both in the order of this table. The names say what they work
on:

| Function | What it does |
|---|---|
| `vector_create()`, `vector_create_with_value()`, `vector_create_random()` | make vectors |
| `matrix_create()`, `matrix_create_random()`, `matrix_from_array()` | make matrices |
| `vector_get()`, `vector_set()`, `matrix_get()`, `matrix_set()` | read and write one value, inside the bounds only |
| `vector_fill()`, `vector_fill_random()`, `matrix_fill()`, `matrix_fill_random()`, `matrix_fill_from_array()` | set every value |
| `vector_copy()`, `vector_clone()`, `vector_concatenate()`, `matrix_copy()` | copy and join |
| `vector_add()`, `vector_sub()`, `vector_dot_product()`, `vector_hadamard_product()`, `vector_scalar_mul()`, `vector_scalar_sub()`, `vector_walk()` | calculate with vectors |
| `matrix_add()`, `matrix_sub()`, `matrix_mul()`, `matrix_scalar_mul()`, `matrix_mul_vector()`, `matrix_transpose()` | calculate with matrices |
| `matrix_cholesky_dest()`, `matrix_cholesky_solve_dest()` | factor a matrix, and solve with the factor |
| `matrix_to_vector()`, `vector_to_matrix()` | convert one into the other |
| `vector_print()`, `vector_print_values()`, `matrix_print()` | print, for a look at the values |
| `vector_destroy()`, `matrix_destroy()` | free |

Each function of the two rows that calculate has a second form when it returns a new object:
`vector_add_dest()` for `vector_add()`, `matrix_mul_dest()` for `matrix_mul()`, and so on. It takes
your object as its last argument, and returns 0 or 1.

## How it is built

A vector and a matrix hold their values in one array each, a matrix row after row, which is called
row-major order. So the same loops work for both. They come from
[libnum](https://github.com/adrian-tech-enthusiast/libnum), one header with small functions for
numbers, which is compiled into this library. Four loops with a calculation are its own: the walk
with your function, a number minus a vector, the transposed matrix, and the second half of the
solution with a factor. Each file calls only those above it in this table:

| File in `src/` | Its part |
|---|---|
| `values.c` | whether two arrays share memory, whether a result may take the place of an operand, and what the library assumes about a `double` and an `int` |
| `vector_layout.c`, `matrix_layout.c` | the size of an object and the place of each value, and the questions that an operation asks first: has it values, and do the sizes fit? |
| `vector.c`, `matrix.c` | create, fill, copy and free the objects |
| `random_fill.c` | fill them with the numbers of your generator |
| `vector_operations.c`, `matrix_operations.c` | calculate with them |
| `matrix_conversion.c` | make a vector from a matrix, and a matrix from a vector |
| `matrix_cholesky.c` | factor a matrix, and solve A x = b with the factor |
| `vector_print.c`, `matrix_print.c` | print them |

This is the way of `matrix_add(a, b)`, and of most other operations:

1. `matrix_operations.c` lets `matrix.c` create a matrix `dest` for the sums, with the size of `a`.
2. It calls `matrix_add_dest(a, b, dest)`, which your program can also call with its own matrix.
3. That asks `matrix_layout.c` whether the three have the same size, and whether `dest` can take the
   result: it may be an operand, but not overlap a part of one.
4. It hands the three arrays to `num_add()`, which adds them.

When the third step refuses the call, `matrix_add()` frees its matrix again, and returns NULL.

## From version 3 to version 4

The compiler reports each use of a name that is gone, and each call with other arguments.

| Version 3 | Version 4 |
|---|---|
| `vector->capacity` | `vector->count` |
| `vector_create_zeros(n)` | `vector_create(n)`, which always gave zeros |
| `vector_println(v)` | `vector_print(v)`, which ends its line now |
| `matrix_check_boundaries(m, j, k)` | `matrix_get(m, j, k) != NULL` |
| `vector_create_random(n, min, max, uniform, state)`, and the three other random functions | `vector_create_random(n, &fill)`, with `struct random_fill fill = {.minimum = min, .maximum = max, .uniform = uniform, .state = state};` |
| `vector_create_multiple(n)`, `vector_destroy_multiple(list, n)` | your own array, such as `struct vector *list[3] = {NULL};`, and `vector_destroy()` for each place, which may be NULL |

These calls compile as before, and answer otherwise:

| Call | Version 3 | Version 4 |
|---|---|---|
| `vector_copy()` into a longer vector | copied, and left the last values as they were | returns 1, as `matrix_copy()` does, and changes nothing |
| a vector or a matrix that was only set to 0, such as `struct vector v = {0};` | each function with a status returned 0, and `vector_concatenate()` joined nothing to the other vector | is refused, as NULL is |
| a random fill from 7 to 7 | gave 7 | returns 1: no number is 7 or more, and less than 7 |
| a random fill whose generator gives NaN, 1 or 57 | wrote what came of it | returns 1 |
| a random fill that is rounded up to the upper limit | gave the limit | gives the largest `double` below it |
| `matrix_cholesky_solve_dest()` with A in place of its factor | returned 0, with a wrong solution | returns 1, unless A has only zeros above its diagonal |
| a `dest`, or an array for `matrix_fill_from_array()`, that begins inside an operand, or the operand inside it | returned 0, with wrong numbers | returns 1. The same place stays allowed |
| `matrix_cholesky_dest()` with a singular matrix, whose last pivot is only the rounding | returned 0 about half of the time | returns 1 for most of them |
| `struct matrix m = {.items = values, .rows = 65536, .columns = 65536};`, or a struct without its array | returned 0 and did nothing, or crashed | is refused, as NULL is |
| `matrix_cholesky_solve_dest()` with a NaN, or with a solution that is too large | returned 0 | returns 1 |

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
