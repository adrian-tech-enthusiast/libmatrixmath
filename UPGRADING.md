# Upgrading libmatrixmath

What a program has to change for each new major version of libmatrixmath, with the newest first.

## From version 4 to version 5

The results are the same as before, bit for bit. The compiler reports each use of a name that is
gone, and each call with other arguments.

**Look at each comparison with 1 first.** A function that refused a call gave 1 for every reason.
Now it says which one it was, so `status == 1` finds only some of the refusals. A comparison with 0
is still right, because `MATRIX_OK` is 0.

### Names

A function with `_create_` in its name makes a new object, and one that ends in `_into` writes into
yours. The first word is the kind of object that it makes or changes.

| Version 4 | Version 5 |
|---|---|
| `matrix_from_array(values, rows, columns)` | `matrix_create_from_array(values, rows, columns)` |
| `vector_clone(vector)` | `vector_create_copy(vector)`; `matrix_create_copy(matrix)` is new |
| `vector_copy(source, copy)`, `matrix_copy(source, copy)` | `vector_copy_into(source, copy)`, `matrix_copy_into(source, copy)` |
| `matrix_cholesky_dest(a, factor)` | `matrix_cholesky_into(a, factor)` |
| `matrix_cholesky_solve_dest(factor, b, x)` | `matrix_cholesky_solve_into(factor, b, x)` |
| `matrix_fill_from_array(matrix, values, rows, columns)` | `matrix_copy_array_into(values, matrix, rows, columns)`: the array comes first |
| `vector_concatenate(a, b)` | `vector_create_joined(a, b)`; `vector_join_into(a, b, joined)` is new |
| `vector_add(a, b)`, `vector_add_dest(a, b, sums)` | `vector_create_sum(a, b)`, `vector_add_into(a, b, sums)` |
| `vector_sub(a, b)`, `vector_sub_dest(a, b, differences)` | `vector_create_difference(a, b)`, `vector_subtract_into(a, b, differences)` |
| `vector_hadamard_product(a, b)`, `vector_hadamard_product_dest(a, b, products)` | `vector_create_value_products(a, b)`, `vector_multiply_values_into(a, b, products)` |
| `vector_scalar_mul(2.0, vector)`, `vector_scalar_mul_dest(2.0, vector, products)` | `vector_create_scaled(vector, 2.0)`, `vector_scale_into(vector, 2.0, products)`: the object comes first |
| `matrix_add(a, b)`, `matrix_add_dest(a, b, sums)` | `matrix_create_sum(a, b)`, `matrix_add_into(a, b, sums)` |
| `matrix_sub(a, b)`, `matrix_sub_dest(a, b, differences)` | `matrix_create_difference(a, b)`, `matrix_subtract_into(a, b, differences)` |
| `matrix_mul(a, b)`, `matrix_mul_dest(a, b, product)` | `matrix_create_product(a, b)`, `matrix_multiply_into(a, b, product)` |
| `matrix_mul_vector(matrix, vector)`, `matrix_mul_vector_dest(matrix, vector, product)` | `vector_create_matrix_product(matrix, vector)`, `matrix_multiply_vector_into(matrix, vector, product)` |
| `matrix_scalar_mul(2.0, matrix)`, `matrix_scalar_mul_dest(2.0, matrix, products)` | `matrix_create_scaled(matrix, 2.0)`, `matrix_scale_into(matrix, 2.0, products)`: the object comes first |
| `matrix_transpose(matrix)`, `matrix_transpose_dest(matrix, transposed)` | `matrix_create_transposed(matrix)`, `matrix_transpose_into(matrix, transposed)` |
| `vector_walk(vector, function)`, with `double function(double value)` | `vector_change_each(vector, function, context)`, with `double function(double value, void *context)`; give NULL when it needs no context |

Three functions have no successor of their own:

| Version 4 | Version 5 |
|---|---|
| `matrix_to_vector(matrix)` | `vector_create_from_array(matrix->items, matrix_count_values(matrix))`. It takes any part of the array, so one row works too |
| `vector_to_matrix(vector)` | `matrix_create_from_array(vector->items, vector->count, 1)` |
| `vector_scalar_sub(1.0, vector)`, `vector_scalar_sub_dest(1.0, vector, differences)` | `vector_change_each()` with a function of yours, or the loop below |

```c
for (size_t i = 0; i < vector->count; i++) {
  differences->items[i] = 1.0 - vector->items[i];
}
```

### One value, one row, and the number of values

| Version 4 | Version 5 |
|---|---|
| `double *place = matrix_get(matrix, row, column);` and `*place` | `matrix_read(matrix, row, column, &value)`, which gives a status. A value that isn't there is NaN |
| `double *place = vector_get(vector, i);` and `*place` | `vector_read(vector, i, &value)`, in the same way |
| `if (matrix_set(matrix, row, column, 1.0) == NULL)`, and the same with `vector_set()` | `if (matrix_set(matrix, row, column, 1.0) != MATRIX_OK)` |
| `*matrix_get(matrix, row, column) += 1.0;` | `double *values = matrix_get_row(matrix, row);` and `values[column] += 1.0;` |
| `&matrix->items[row * matrix->columns]` | `matrix_view_row(matrix, row)` to read it, `matrix_get_row(matrix, row)` to change it; both give NULL for a row that isn't there |
| `matrix->rows * matrix->columns` | `matrix_count_values(matrix)`, which is 0 for a matrix without values |

**Search for `!vector_set(` and `!matrix_set(`.** Version 4 gave NULL when there was no such place, so
`if (!matrix_set(…))` found a mistake. `MATRIX_OK` is 0, so the same line finds each call that
worked, and the compiler doesn't report it.

### Text

The text goes to any stream, and a status says whether the stream took it. It is the same as before,
but for its end: no line break follows it, so the program writes one where it needs it.

| Version 4 | Version 5 |
|---|---|
| `vector_print_values(vector);` | `vector_write_text(vector, stdout)` |
| `vector_print(vector);` | `vector_write_text(vector, stdout)`, and then `printf("\n");` |
| `matrix_print(matrix);` | `matrix_write_text(matrix, stdout)`, and then `printf("\n");` |
| A missing object or one without values printed nothing | It gives `MATRIX_BAD_ARGUMENT`, and writes nothing |
| A full disk wasn't told | `MATRIX_WRITE_FAILED`. The last part of a text can wait in the stream, so look at `fflush()` or `fclose()` too |

### Types and statuses

| Version 4 | Version 5 |
|---|---|
| `int` for a count, a row, a column and a position | `size_t`. Show one with `%zu` and not with `%d`, and look at each loop that counts down: a `size_t` is never below 0 |
| `matrix->rows`, `matrix->columns` | `matrix->row_count`, `matrix->column_count`. Only the members of the struct have other names: a file of yours that has the words "rows" and "columns" stays as it is |
| `vector_destroy(vector)`, `matrix_destroy(matrix)` | `vector_destroy(&vector)`, `matrix_destroy(&matrix)`: your pointer is NULL afterwards |
| `if (matrix_cholesky_dest(a, factor) != 0)` | `if (matrix_cholesky_into(a, factor) != MATRIX_OK)`, and `matrix_status_text()` has a sentence for the message |
| `vector_has_values()` and `matrix_has_values()` gave an `int` | They give a `bool` |

Four answers are different:

| Version 4 | Version 5 |
|---|---|
| A refused dot product left the number as it was | The number is NaN, so that nobody goes on with an earlier one |
| The Cholesky factorization gave 1 for each matrix without a factor | It gives `MATRIX_NOT_FINITE` when a pivot is infinite or NaN, and `MATRIX_NOT_POSITIVE_DEFINITE` for the others |
| The solve with a factor gave 1 for a wrong call and for a solution that isn't finite | It gives `MATRIX_BAD_ARGUMENT` for the one, and `MATRIX_NOT_FINITE` for the other |
| A matrix or a vector with more than 2,147,483,647 values was refused | It is allowed, as long as a `size_t` can hold the number of its bytes |

The library has three headers now. `matrixmath.h` includes `matrixmath_status_codes.h`, and
`matrixmath_rows.h` has the new sums over the rows of a table, which take a plain array. Install all
three.

The file of the library has its main version in its name now: `libmatrixmath.so.5`, with
`libmatrixmath.so` as a link to it. The README has both commands. A program that is linked again
looks for `libmatrixmath.so.5` then, and never starts with another main version.

### Random values

They come from [libprng](https://github.com/adrian-tech-enthusiast/libprng) 4 or later, and the
numbers are the same. Its function takes the array, so it fills a vector, a matrix or a part of one:

```c
// Version 4
struct random_fill fill = {.minimum = -0.1, .maximum = 0.1, .uniform = uniform, .state = &state};
if (matrix_fill_random(matrix, &fill) != 0) {

// Version 5
size_t count = matrix_count_values(matrix);
if (prng_fill_between(uniform, &state, -0.1, 0.1, matrix->items, count) != PRNG_OK) {
```

`uniform` is your own generator as before, or `prng_uniform` with the address of a `struct prng`.
The same call stands for `vector_fill_random()`, with `vector->items` and `vector->count`.
`vector_create_random()` and `matrix_create_random()` are two calls now: create the object, and then
fill it. `struct random_fill` and `vector_uniform_function` are gone with the four functions.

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
