# libmatrixmath

| **Language** | **Coverage** |
|---|---|
| ![C11](.github/language.svg) | [![coverage](.github/coverage.svg)](https://github.com/adrian-tech-enthusiast/libmatrixmath/actions/workflows/unit-tests.yml) |

A C library for linear algebra with vectors and matrices of `double`, stored in row-major order. Its
Cholesky factorization is the algorithm in
[Higham's article of 2009](https://doi.org/10.1002/wics.18).

## Features

- **Vectors:** sums, differences, the dot product, the products of two values each, scaling, and a
  function of your own for each value.
- **Matrices:** sums, differences, products, scaling and transposition.
- **Cholesky factorization:** factor a symmetric positive-definite matrix, and solve A x = b with
  the factor.
- **Rows of a table:** three sums that a fit of weights needs, over a part of any array.
- **Your storage or a new object:** a function with `_create_` in its name makes a new object, which
  you destroy. One that ends in `_into` writes into an object that you pass, and allocates nothing.
  Each calculation that gives a vector or a matrix has both forms. Only the two Cholesky functions
  don't: they have the form with `_into`.
- **Plain arrays inside:** the values stand in `items`, one after the other, so every function for
  an array of `double` works with them. Random values, for example, come from
  `prng_fill_between()` of [libprng](https://github.com/adrian-tech-enthusiast/libprng).
- **Several threads** can use it at the same time, each with places of its own for the results: the
  library keeps nothing between two calls.

## Who it is for

**For a program** that calculates with vectors and matrices of its own. An object knows its size, so
each call can see whether the sizes fit together, and refuses them when they don't.

**A library is better off with plain arrays and a count,** when it takes numbers from a program. So
the program can give it a part of a longer array, and needs no types of a third library. The array
of an object fits there too:

```c
double sum = sum_values(vector->items, vector->count); // a function that takes an array
```

The sums in [`include/matrixmath_rows.h`](include/matrixmath_rows.h) take plain arrays for the same
reason, so they are for both.

## Standards and papers

| Source | What the library takes from it | Where |
|---|---|---|
| Nicholas J. Higham, [Cholesky factorization](https://doi.org/10.1002/wics.18) (WIREs Computational Statistics, 2009; also [free to read](https://eprints.maths.manchester.ac.uk/1199/)), the section "Computation" | the first algorithm, which computes the factor | `matrix_cholesky_into()` |
| the same, the end of the section | the two triangular systems that solve A x = b | `matrix_cholesky_solve_into()` |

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
| [liballocator](https://github.com/adrian-tech-enthusiast/liballocator#installation) | [4.2.2](https://github.com/adrian-tech-enthusiast/liballocator/releases/tag/v4.2.2) or later | gives the memory, and lets your program replace where it comes from |

The build also needs this one, which is only a header. `.github/build.sh` fetches it. A program that
uses libmatrixmath doesn't need it:

| Library | Version | What it does here |
|---|---|---|
| [libnum](https://github.com/adrian-tech-enthusiast/libnum#installation) | [2.2.0](https://github.com/adrian-tech-enthusiast/libnum/releases/tag/v2.2.0) or later | has the loops over arrays of numbers |

Only the tests need [libtest](https://github.com/adrian-tech-enthusiast/libtest), and
`.github/build.sh` fetches it.

## Installation

The newest version is on the
[releases page](https://github.com/adrian-tech-enthusiast/libmatrixmath/releases). These commands
install version 5.1.2:

1. Download the library and its three headers:

   ```bash
   VERSION=v5.1.2
   sudo curl -fL https://github.com/adrian-tech-enthusiast/libmatrixmath/releases/download/$VERSION/libmatrixmath.so.5 -o /usr/local/lib/libmatrixmath.so.5
   sudo ln -sf libmatrixmath.so.5 /usr/local/lib/libmatrixmath.so
   for header in matrixmath matrixmath_rows matrixmath_status_codes; do
     sudo curl -fL https://raw.githubusercontent.com/adrian-tech-enthusiast/libmatrixmath/$VERSION/include/$header.h -o /usr/local/include/$header.h
   done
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
#include <stdio.h>
#include <stdlib.h>
#include <matrixmath.h>

/**
 * Multiply two matrices, and write their product.
 *
 * @return int
 *   EXIT_SUCCESS, or EXIT_FAILURE when memory is missing or the product can't be written.
 */
int main(void) {
  // The values of the two matrices, one row after the other.
  double a_values[] = {1, 2, 3, 4};
  double b_values[] = {5, 6, 7, 8};
  struct matrix *a = matrix_create_from_array(a_values, 2, 2);
  struct matrix *b = matrix_create_from_array(b_values, 2, 2);

  // The product has the rows of the first matrix, and the columns of the second one.
  struct matrix *product = matrix_create_product(a, b);

  // A matrix whose memory is missing is NULL. A product with it is NULL too, and has no text. So
  // one look at the end is enough: the functions take NULL, and refuse it.
  enum matrix_status status = matrix_write_text(product, stdout);
  int exit_status = (status == MATRIX_OK) ? EXIT_SUCCESS : EXIT_FAILURE;
  printf("\n");
  if (status != MATRIX_OK) {
    const char *reason = matrix_status_text(status);
    fprintf(stderr, "Error: %s\n", reason);
  }
  matrix_destroy(&a);
  matrix_destroy(&b);
  matrix_destroy(&product);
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
 * Say why there is no result.
 *
 * @param const char *result
 *   The name of the result.
 * @param enum matrix_status status
 *   How the call ended.
 *
 * @return int
 *   EXIT_FAILURE, for main().
 */
static int report_missing(const char *result, enum matrix_status status) {
  const char *reason = matrix_status_text(status);
  fprintf(stderr, "There is no %s. %s\n", result, reason);
  return EXIT_FAILURE;
}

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
  struct matrix a = {.items = a_values, .row_count = 2, .column_count = 2};
  struct matrix factor = {.items = factor_values, .row_count = 2, .column_count = 2};
  struct vector b = {.items = b_values, .count = 2};
  struct vector x = {.items = x_values, .count = 2};
  struct vector product = {.items = product_values, .count = 2};

  // The factor can also take the place of A, but A is needed again below.
  enum matrix_status status = matrix_cholesky_into(&a, &factor);
  if (status != MATRIX_OK) {
    return report_missing("factor", status);
  }

  // One factor solves the system for as many b as you like.
  status = matrix_cholesky_solve_into(&factor, &b, &x);
  if (status != MATRIX_OK) {
    return report_missing("solution", status);
  }
  printf("x = %g, y = %g\n", x_values[0], x_values[1]);

  // A times the solution is b again, but for the rounding.
  status = matrix_multiply_vector_into(&a, &x, &product);
  if (status != MATRIX_OK) {
    return report_missing("product", status);
  }
  printf("The two sums are %g and %g.\n", product_values[0], product_values[1]);
  return EXIT_SUCCESS;
}
```

It prints x and y, and then the two sums:

```text
x = 1, y = 2
The two sums are 8 and 12.
```

Two mistakes look like right calls, and no function can notice them:

- **A in place of its factor,** when A has only zeros above its diagonal: it's a diagonal matrix, or
  only its lower triangle was stored. The solve then gives a wrong solution.
- **A matrix that is factored twice,** as with a second `matrix_cholesky_into(&a, &a)`: it gives a
  factor of the factor.

### Fit a line

A fit of weights needs sums over the rows of a table. Their functions are in a header of their own,
and take plain arrays, so a part of a longer table needs no copy. This program looks for the line
y = a + b x that comes closest to four points:

```c
#include <stdio.h>
#include <stdlib.h>
#include <matrixmath.h>
#include <matrixmath_rows.h>

/**
 * Find a and b with the method of least squares: X^T X times the two is X^T y.
 *
 * @return int
 *   EXIT_SUCCESS, or EXIT_FAILURE when there is no such line.
 */
int main(void) {
  // One row for each point: a 1 for a, and its x for b.
  const double points[] = {1, 1, 1, 2, 1, 3, 1, 4};
  const double y_values[] = {3.1, 4.9, 7.2, 8.8};
  const double weights[] = {1, 1, 1, 1};
  const struct matrix_rows rows = {.values = points, .row_count = 4, .column_count = 2};

  // Both functions add to what stands in the sums. So these begin with 0, and a second table could
  // follow the first one.
  double square_values[4] = {0};
  double line_values[2] = {0};
  enum matrix_status status = matrix_rows_add_squares(&rows, weights, square_values);
  if (status != MATRIX_OK) {
    const char *reason = matrix_status_text(status);
    fprintf(stderr, "Error: %s\n", reason);
    return EXIT_FAILURE;
  }
  status = matrix_rows_add_multiples(&rows, y_values, line_values);
  if (status != MATRIX_OK) {
    const char *reason = matrix_status_text(status);
    fprintf(stderr, "Error: %s\n", reason);
    return EXIT_FAILURE;
  }

  // The factor takes the place of X^T X, and the solution that of X^T y.
  struct matrix squares = {.items = square_values, .row_count = 2, .column_count = 2};
  struct vector line = {.items = line_values, .count = 2};
  status = matrix_cholesky_into(&squares, &squares);
  if (status != MATRIX_OK) {
    const char *reason = matrix_status_text(status);
    fprintf(stderr, "Error: %s\n", reason);
    return EXIT_FAILURE;
  }
  status = matrix_cholesky_solve_into(&squares, &line, &line);
  if (status != MATRIX_OK) {
    const char *reason = matrix_status_text(status);
    fprintf(stderr, "Error: %s\n", reason);
    return EXIT_FAILURE;
  }
  printf("y = %g + %g x\n", line_values[0], line_values[1]);
  return EXIT_SUCCESS;
}
```

It prints the line:

```text
y = 1.15 + 1.94 x
```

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
| `vector_create()`, `vector_create_with_value()`, `vector_create_from_array()`, `vector_create_copy()` | make vectors |
| `matrix_create()`, `matrix_create_from_array()`, `matrix_create_copy()` | make matrices |
| `vector_has_values()`, `matrix_has_values()` | tell whether an object is there, with its array and its size. Ask it before your program reads `items` itself |
| `matrix_count_values()` | give the number of values, for a loop or a call that takes all of them as one array |
| `vector_read()`, `vector_set()`, `matrix_read()`, `matrix_set()` | read and set one value, and refuse a place that isn't there |
| `matrix_view_row()`, `matrix_get_row()` | give a row as an array: the first one to read it, the second one to change it too |
| `vector_fill()`, `matrix_fill()` | set every value to one number |
| `vector_copy_into()`, `vector_copy_array_into()`, `matrix_copy_into()`, `matrix_copy_array_into()` | copy an object or an array |
| `vector_join_into()` and `vector_create_joined()` | put the values of two vectors behind each other |
| `vector_add_into()` and `vector_create_sum()` | add two vectors |
| `vector_subtract_into()` and `vector_create_difference()` | subtract one vector from another |
| `vector_multiply_values_into()` and `vector_create_value_products()` | multiply each value of a vector by the one at the same place in another, which is also called the Hadamard product |
| `vector_scale_into()` and `vector_create_scaled()` | multiply a vector by a number |
| `vector_dot_product()` | add the products of two vectors |
| `vector_change_each()` | replace each value by the answer of your function |
| `matrix_add_into()` and `matrix_create_sum()` | add two matrices |
| `matrix_subtract_into()` and `matrix_create_difference()` | subtract one matrix from another |
| `matrix_multiply_into()` and `matrix_create_product()` | multiply two matrices |
| `matrix_multiply_vector_into()` and `vector_create_matrix_product()` | multiply a matrix by a vector |
| `matrix_scale_into()` and `matrix_create_scaled()` | multiply a matrix by a number |
| `matrix_transpose_into()` and `matrix_create_transposed()` | swap the rows and the columns |
| `matrix_cholesky_into()`, `matrix_cholesky_solve_into()` | factor a matrix, and solve with the factor |
| `vector_write_text()`, `matrix_write_text()` | write the values to a stream, such as `stdout` or a file, for a person who looks at them |
| `vector_destroy()`, `matrix_destroy()` | free an object, and set your pointer to it to NULL |
| `matrix_status_text()` | give the sentence for a status |

Three more functions are in [`include/matrixmath_rows.h`](include/matrixmath_rows.h). They take the
rows of a table as a plain array, and give the same bits as a plain loop:

| Function | What it does |
|---|---|
| `matrix_rows_multiply_vector_into()` | multiply each row by a vector, such as the weights of a model |
| `matrix_rows_add_multiples()` | add up the rows, each times a factor of its own, such as for a gradient |
| `matrix_rows_add_squares()` | add up the products of each row with itself, each times a factor of its own: the lower triangle that `matrix_cholesky_into()` reads |

The first word of a name is the kind of object that it makes or changes. So
`vector_create_matrix_product()` gives a vector. Where a row has two functions, both calculate the
same: the first one writes into your object, which is its last argument, and returns a status. The
second one returns a new object, or NULL for everything that the first one refuses.

The type of an answer says which kind it is. A `bool` is the answer to a question. A pointer is a
new object or a place, or NULL. An `enum matrix_status` says how a call ended, and is in
[`include/matrixmath_status_codes.h`](include/matrixmath_status_codes.h):

| Status | What it means |
|---|---|
| `MATRIX_OK` | it worked; the only one that is 0 |
| `MATRIX_BAD_ARGUMENT` | an object is missing or has no values, the sizes don't fit, there is no such place, or the result would overwrite a value that is still needed |
| `MATRIX_NOT_FINITE` | a number of a factor or of a solution is infinite or NaN |
| `MATRIX_NOT_POSITIVE_DEFINITE` | the matrix has no Cholesky factor, or is too close to one that has none |
| `MATRIX_WRITE_FAILED` | the stream didn't take the text |

## How it is built

A vector and a matrix hold their values in one array each, a matrix row after row, which is called
row-major order. So the same loops work for both. They come from
[libnum](https://github.com/adrian-tech-enthusiast/libnum), one header with small functions for
numbers, which is compiled into this library. Four loops are its own: the one that calls your
function, the one that multiplies four rows by a vector side by side, the transposed matrix, and the
second half of the solution with a factor. Each file calls only those above it in this table:

| File in `src/` | Its part |
|---|---|
| `status_codes.c` | the sentence for each status |
| `values.c` | whether memory can hold so many values, whether a result may take the place of an operand, and what the library assumes about a `double` |
| `vector_layout.c`, `matrix_layout.c` | the size of an object and the place of each value, and the questions that an operation asks first: has it values, and do the sizes fit? |
| `vector.c`, `matrix.c` | create, fill, copy and free the objects |
| `matrix_rows.c` | the three sums over the rows of a table; the product of a matrix and a vector is one of them |
| `vector_operations.c`, `matrix_operations.c` | calculate with them, and join two vectors |
| `matrix_cholesky.c` | factor a matrix, and solve A x = b with the factor |
| `vector_text.c`, `matrix_text.c` | write them to a stream |

This is the way of `matrix_create_sum(a, b)`, and of most other operations:

1. `matrix_operations.c` lets `matrix.c` create a matrix for the sums, with the size of `a`.
2. It calls `matrix_add_into(a, b, sums)`, which your program can also call with its own matrix.
3. That asks `matrix_layout.c` whether the three have the same size, and whether `sums` can take the
   result: it may be an operand, but not overlap a part of one.
4. It hands the three arrays to `num_add()`, which adds them.

When the third step refuses the call, `matrix_create_sum()` frees its matrix again, and returns
NULL.

## Upgrading

[UPGRADING.md](UPGRADING.md) says what a program has to change for each new major version.

## Contributing

Bug reports and pull requests are welcome.

1. Fork the repository, and create a branch for your change.
2. Make the change with a test for it, and run `.github/build.sh`, which builds the library and runs
   the tests.
3. Open a pull request that says what you changed and why.

What you send in comes under Apache-2.0 too, as section 5 of the license says.

## License

[Apache License 2.0](LICENSE), from version 4.3.0 on. You may use, change and pass on the library,
also in a program that is closed or sold. The license, the copyright lines and [NOTICE](NOTICE) have
to stay with it, and a file that you change has to say so. The versions before stay under the GNU
General Public License v3.0.

To credit the library, name it with its author and its address:

> libmatrixmath by Adrián Morelos,
> https://github.com/adrian-tech-enthusiast/libmatrixmath

[CITATION.cff](CITATION.cff) has the same for a program that writes a list of references.

## Contact

Mr. Adrián Morelos, <adrian.tech.enthusiast@gmail.com>
