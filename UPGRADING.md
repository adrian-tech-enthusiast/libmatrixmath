# Upgrading libmatrixmath

What a program has to change for each new major version of libmatrixmath, with the newest first.

## From version 4 to version 5

The compiler reports each use of a name that is gone.

### Random values

They come from [libprng](https://github.com/adrian-tech-enthusiast/libprng) 4 or later, and the
numbers are the same. Its function takes the array, so it fills a vector, a matrix or a part of one:

```c
// Version 4
struct random_fill fill = {.minimum = -0.1, .maximum = 0.1, .uniform = uniform, .state = &state};
if (matrix_fill_random(matrix, &fill) != 0) {

// Version 5
size_t count = (size_t)matrix->rows * (size_t)matrix->columns;
if (prng_fill_between(uniform, &state, -0.1, 0.1, matrix->items, count) != PRNG_OK) {
```

`uniform` is your own generator as before, or `prng_uniform` with the address of a `struct prng`.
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
