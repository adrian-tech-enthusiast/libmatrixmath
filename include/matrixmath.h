/*
  +----------------------------------------------------------------------+
  | Copyright 2024-2026 Adrián Morelos                                   |
  +----------------------------------------------------------------------+
  | This source file is subject to the Apache License 2.0 that is        |
  | bundled with this package in the file LICENSE, and is available      |
  | through the World Wide Web at                                        |
  | <https://www.apache.org/licenses/LICENSE-2.0>.                       |
  |                                                                      |
  | SPDX-License-Identifier: Apache-2.0                                  |
  +----------------------------------------------------------------------+
  | Author: Adrián Morelos <https://github.com/adrian-tech-enthusiast>   |
  +----------------------------------------------------------------------+
*/

/**
 * @file matrixmath.h
 * @brief Linear algebra with vectors and matrices of doubles.
 *
 * - **One array:** a vector and a matrix hold their values in one array, a matrix row
 *   after row, which is called row-major order.
 * - **Memory:** every vector and matrix that a function returns comes from
 *   liballocator, and goes back with vector_destroy() or matrix_destroy().
 * - **The destination may be an operand:** each function whose name ends in
 *   `_dest`, vector_copy() and matrix_copy() also take the same vector or matrix as
 *   an operand and as dest. Two objects that share only a part of their values are
 *   refused: a result would take the place of a value that isn't read yet, or change
 *   an operand that the caller wants to keep.
 * - **Four exceptions:** matrix_mul_dest(), matrix_mul_vector_dest() and
 *   matrix_transpose_dest() read their operands until the end, and
 *   matrix_cholesky_solve_dest() reads the factor until the end. So dest may share
 *   no memory with these.
 * - **Sums:** each sum of products begins with 0. So a product of -0 and 1 comes out
 *   as 0, without its sign.
 * - **A missing object:** where a function takes a vector or a matrix, NULL is
 *   refused, and so is a struct that was only set to 0, one without its array, and
 *   a matrix with more values than an int can count. A refused call returns NULL
 *   or 1, and the functions that print do nothing then. vector_has_values() and
 *   matrix_has_values() ask the same question for a program. vector_destroy() and
 *   matrix_destroy() take NULL, and else only what a function of this library
 *   returned.
 * - **Large results:** the functions calculate as IEEE 754 says. A result that is
 *   too large for a double is an infinity, a NaN stays a NaN, and neither is a
 *   failure. Only the Cholesky functions refuse them, and say so.
 *
 * @see https://doi.org/10.1002/wics.18
 *   Nicholas J. Higham, "Cholesky factorization", 2009. Also at
 *   https://eprints.maths.manchester.ac.uk/1199/
 */

#ifndef MATRIXMATH_H
#define MATRIXMATH_H

/**
 * A generator of random numbers, which the caller brings. The library has none
 * of its own.
 *
 * @param void *state
 *   The generator's state, as the caller gave it in struct random_fill.
 *
 * @return double
 *   The next number: 0 or more, and less than 1.
 */
typedef double (*vector_uniform_function)(void *state);

/**
 * How to fill a vector or a matrix with random values.
 *
 * Each value is minimum + u * (maximum - minimum), where u is the generator's
 * next number. So it is minimum or more, and less than maximum: a value that is
 * rounded up to maximum becomes the largest double below it.
 *
 * A fill is refused when the generator is missing, when a limit isn't finite,
 * when minimum isn't less than maximum, and when their difference is too large
 * for a double. So a struct whose limits are left out is refused too.
 */
struct random_fill {

  /**
   * The smallest value.
   *
   * @var double minimum.
   */
  double minimum;

  /**
   * The limit that every value stays below.
   *
   * @var double maximum.
   */
  double maximum;

  /**
   * The caller's generator.
   *
   * @var vector_uniform_function uniform.
   */
  vector_uniform_function uniform;

  /**
   * What the generator gets with each call. It may be NULL when the generator
   * needs nothing.
   *
   * @var void *state.
   */
  void *state;
};

/**
 * What vector_walk() does with each value.
 *
 * @param double value
 *   The value in the vector.
 *
 * @return double
 *   The value that takes its place.
 */
typedef double (*vector_walk_function)(double value);

/**
 * A vector: a list of numbers.
 *
 * The values stand in one block, one after the other, so items[i] reads and
 * writes a value without a call.
 */
struct vector {

  /**
   * The values.
   *
   * @var double *items.
   */
  double *items;

  /**
   * The number of values. Every function uses all of them.
   *
   * @var int count.
   */
  int count;
};

/**
 * Create a vector whose values are all 0.
 *
 * @param int count
 *   The number of values.
 *
 * @return struct vector*
 *   The vector, or NULL when count is less than 1 or when there is no memory.
 */
struct vector* vector_create(int count);

/**
 * Create a vector whose values are all the same.
 *
 * @param int count
 *   The number of values.
 * @param double value
 *   The value.
 *
 * @return struct vector*
 *   The vector, or NULL when count is less than 1 or when there is no memory.
 */
struct vector* vector_create_with_value(int count, double value);

/**
 * Create a vector of random values.
 *
 * @param int count
 *   The number of values.
 * @param const struct random_fill *fill
 *   The limits of the values, and the generator.
 *
 * @return struct vector*
 *   The vector. NULL when count is less than 1, when there is no memory, when
 *   fill is NULL or refused, or when the generator gives a number outside of its
 *   range.
 */
struct vector* vector_create_random(int count, const struct random_fill *fill);

/**
 * Tell whether a vector is there and has values.
 *
 * A count alone doesn't say that the array is there. So ask this before your
 * program reads items itself.
 *
 * @param const struct vector *vector
 *   The vector, or NULL.
 *
 * @return int
 *   1 when it has its array and at least one value, otherwise 0. A struct that
 *   was only set to 0 has neither.
 */
int vector_has_values(const struct vector *vector);

/**
 * Find one value of a vector.
 *
 * @param const struct vector *vector
 *   The vector.
 * @param int index
 *   The position of the value: 0 for the first one.
 *
 * @return double*
 *   The place of the value in the vector, or NULL when vector is NULL or has no
 *   such position.
 */
double* vector_get(const struct vector *vector, int index);

/**
 * Set one value of a vector.
 *
 * @param struct vector *vector
 *   The vector.
 * @param int index
 *   The position of the value: 0 for the first one.
 * @param double value
 *   The value.
 *
 * @return double*
 *   The place of the value in the vector, or NULL when vector is NULL or has no
 *   such position. Nothing changes then.
 */
double* vector_set(struct vector *vector, int index, double value);

/**
 * Set every value of a vector to one number.
 *
 * @param struct vector *vector
 *   The vector.
 * @param double value
 *   The number.
 *
 * @return int
 *   0, or 1 when vector is NULL.
 */
int vector_fill(struct vector *vector, double value);

/**
 * Fill a vector with random values.
 *
 * @param struct vector *vector
 *   The vector.
 * @param const struct random_fill *fill
 *   The limits of the values, and the generator.
 *
 * @return int
 *   0. 1 when vector is NULL, or when fill is NULL or refused: no value changes
 *   then. Also 1 when the generator gives a number outside of its range: the
 *   values before it are new then, and the others are as they were.
 */
int vector_fill_random(struct vector *vector, const struct random_fill *fill);

/**
 * Copy the values of a vector into another one of the same size.
 *
 * @param const struct vector *source
 *   The vector to copy.
 * @param struct vector *dest
 *   The vector that gets the values. It may be source itself.
 *
 * @return int
 *   0, or 1 when one of them is NULL, when their sizes differ, or when they
 *   overlap. Nothing changes then.
 */
int vector_copy(const struct vector *source, struct vector *dest);

/**
 * Create a vector with the same values as another one.
 *
 * @param const struct vector *vector
 *   The vector to copy.
 *
 * @return struct vector*
 *   A new vector, or NULL when vector is NULL or when there is no memory.
 */
struct vector* vector_clone(const struct vector *vector);

/**
 * Join two vectors: the values of a, and then those of b.
 *
 * @param const struct vector *a
 *   The first vector.
 * @param const struct vector *b
 *   The second vector.
 *
 * @return struct vector*
 *   A new vector, or NULL when a or b is NULL, when an int can't count the values
 *   of both, or when there is no memory.
 */
struct vector* vector_concatenate(const struct vector *a, const struct vector *b);

/**
 * Add two vectors, value by value: a + b.
 *
 * @param const struct vector *a
 *   The first vector.
 * @param const struct vector *b
 *   The second vector, of the same size.
 *
 * @return struct vector*
 *   A new vector, or NULL when a or b is NULL, when their sizes differ, or when
 *   there is no memory.
 */
struct vector* vector_add(const struct vector *a, const struct vector *b);

/**
 * Add two vectors, value by value, into a vector of the caller: a + b.
 *
 * @param const struct vector *a
 *   The first vector.
 * @param const struct vector *b
 *   The second vector, of the same size.
 * @param struct vector *dest
 *   The vector for the sums, of the same size. It may be a or b.
 *
 * @return int
 *   0, or 1 when one of them is NULL, when their sizes differ, or when dest
 *   overlaps a or b. Nothing changes then.
 */
int vector_add_dest(const struct vector *a, const struct vector *b, struct vector *dest);

/**
 * Subtract a vector from another one, value by value: a - b.
 *
 * @param const struct vector *a
 *   The vector to subtract from.
 * @param const struct vector *b
 *   The vector to subtract, of the same size.
 *
 * @return struct vector*
 *   A new vector, or NULL when a or b is NULL, when their sizes differ, or when
 *   there is no memory.
 */
struct vector* vector_sub(const struct vector *a, const struct vector *b);

/**
 * Subtract a vector from another one, value by value, into a vector of the
 * caller: a - b.
 *
 * @param const struct vector *a
 *   The vector to subtract from.
 * @param const struct vector *b
 *   The vector to subtract, of the same size.
 * @param struct vector *dest
 *   The vector for the differences, of the same size. It may be a or b.
 *
 * @return int
 *   0, or 1 when one of them is NULL, when their sizes differ, or when dest
 *   overlaps a or b. Nothing changes then.
 */
int vector_sub_dest(const struct vector *a, const struct vector *b, struct vector *dest);

/**
 * Calculate the dot product of two vectors: the sum of a[i] * b[i].
 *
 * The products are added one after the other, from the first to the last.
 *
 * @param const struct vector *a
 *   The first vector.
 * @param const struct vector *b
 *   The second vector, of the same size.
 * @param double *result
 *   Where the sum goes.
 *
 * @return int
 *   0, or 1 when one of them is NULL or when the sizes differ. Nothing changes
 *   then.
 */
int vector_dot_product(const struct vector *a, const struct vector *b, double *result);

/**
 * Multiply two vectors, value by value: the Hadamard product.
 *
 * With a = [1, 2, 3] and b = [9, 10, 11], it is
 * [1 * 9, 2 * 10, 3 * 11] = [9, 20, 33].
 *
 * @param const struct vector *a
 *   The first vector.
 * @param const struct vector *b
 *   The second vector, of the same size.
 *
 * @return struct vector*
 *   A new vector, or NULL when a or b is NULL, when their sizes differ, or when
 *   there is no memory.
 */
struct vector* vector_hadamard_product(const struct vector *a, const struct vector *b);

/**
 * Multiply two vectors, value by value, into a vector of the caller: the Hadamard
 * product.
 *
 * @param const struct vector *a
 *   The first vector.
 * @param const struct vector *b
 *   The second vector, of the same size.
 * @param struct vector *dest
 *   The vector for the products, of the same size. It may be a or b.
 *
 * @return int
 *   0, or 1 when one of them is NULL, when their sizes differ, or when dest
 *   overlaps a or b. Nothing changes then.
 */
int vector_hadamard_product_dest(const struct vector *a, const struct vector *b, struct vector *dest);

/**
 * Multiply every value of a vector by one number.
 *
 * @param double scalar
 *   The number.
 * @param const struct vector *vector
 *   The vector.
 *
 * @return struct vector*
 *   A new vector, or NULL when vector is NULL or when there is no memory.
 */
struct vector* vector_scalar_mul(double scalar, const struct vector *vector);

/**
 * Multiply every value of a vector by one number, into a vector of the caller.
 *
 * @param double scalar
 *   The number.
 * @param const struct vector *vector
 *   The vector.
 * @param struct vector *dest
 *   The vector for the products, of the same size. It may be the first one.
 *
 * @return int
 *   0, or 1 when one of them is NULL, when their sizes differ, or when they
 *   overlap. Nothing changes then.
 */
int vector_scalar_mul_dest(double scalar, const struct vector *vector, struct vector *dest);

/**
 * Subtract every value of a vector from one number: scalar - vector[i].
 *
 * @param double scalar
 *   The number to subtract from.
 * @param const struct vector *vector
 *   The vector whose values are subtracted.
 *
 * @return struct vector*
 *   A new vector, or NULL when vector is NULL or when there is no memory.
 */
struct vector* vector_scalar_sub(double scalar, const struct vector *vector);

/**
 * Subtract every value of a vector from one number, into a vector of the caller:
 * scalar - vector[i].
 *
 * @param double scalar
 *   The number to subtract from.
 * @param const struct vector *vector
 *   The vector whose values are subtracted.
 * @param struct vector *dest
 *   The vector for the differences, of the same size. It may be the first one.
 *
 * @return int
 *   0, or 1 when one of them is NULL, when their sizes differ, or when they
 *   overlap. Nothing changes then.
 */
int vector_scalar_sub_dest(double scalar, const struct vector *vector, struct vector *dest);

/**
 * Change every value of a vector with a function, from the first value to the
 * last.
 *
 * @param struct vector *vector
 *   The vector.
 * @param vector_walk_function callback
 *   The function. It is called once for each value.
 *
 * @return int
 *   0, or 1 when vector or callback is NULL.
 */
int vector_walk(struct vector *vector, vector_walk_function callback);

/**
 * Print the values of a vector to the standard output, inside of a line: the caller
 * prints what stands before and behind them.
 *
 * The text is "[4.0000000000000, 3.0000000000000]". Each value is rounded to 13
 * decimals, so a very small one is printed as 0. A write that fails isn't told.
 * After setlocale(), the decimal sign is that of the language, which may be a comma
 * too.
 *
 * @param const struct vector *vector
 *   The vector, or NULL, which prints nothing.
 */
void vector_print_values(const struct vector *vector);

/**
 * Print a vector on a line of its own, for a look at its values. The line is the text
 * of vector_print_values().
 *
 * @param const struct vector *vector
 *   The vector, or NULL, which prints nothing.
 */
void vector_print(const struct vector *vector);

/**
 * Free a vector and its values.
 *
 * @param struct vector *vector
 *   The vector, or NULL, which changes nothing.
 */
void vector_destroy(struct vector *vector);

/**
 * A matrix: a table of numbers.
 *
 * The values stand in one block, row after row, so the value in a row and a
 * column is items[row * columns + column].
 */
struct matrix {

  /**
   * The values: rows * columns of them.
   *
   * @var double *items.
   */
  double *items;

  /**
   * The number of rows.
   *
   * @var int rows.
   */
  int rows;

  /**
   * The number of columns.
   *
   * @var int columns.
   */
  int columns;
};

/**
 * Create a matrix whose values are all 0.
 *
 * @param int rows
 *   The number of rows.
 * @param int columns
 *   The number of columns.
 *
 * @return struct matrix*
 *   The matrix, or NULL when rows or columns is less than 1, when an int can't
 *   count the values, or when there is no memory.
 */
struct matrix* matrix_create(int rows, int columns);

/**
 * Create a matrix of random values.
 *
 * @param int rows
 *   The number of rows.
 * @param int columns
 *   The number of columns.
 * @param const struct random_fill *fill
 *   The limits of the values, and the generator. The values are drawn row after
 *   row.
 *
 * @return struct matrix*
 *   The matrix. NULL when matrix_create() refuses the size, when there is no
 *   memory, when fill is NULL or refused, or when the generator gives a number
 *   outside of its range.
 */
struct matrix* matrix_create_random(int rows, int columns, const struct random_fill *fill);

/**
 * Create a matrix from an array of values.
 *
 * @param const double *array
 *   The values, row after row: rows * columns of them.
 * @param int rows
 *   The number of rows.
 * @param int columns
 *   The number of columns.
 *
 * @return struct matrix*
 *   The matrix, or NULL when array is NULL, when matrix_create() refuses the
 *   size, or when there is no memory.
 */
struct matrix* matrix_from_array(const double *array, int rows, int columns);

/**
 * Tell whether a matrix is there and has values, as vector_has_values() does for a
 * vector.
 *
 * @param const struct matrix *matrix
 *   The matrix, or NULL.
 *
 * @return int
 *   1 when it has its array, at least one row and one column, and not more values
 *   than an int can count; otherwise 0. A struct that was only set to 0 has
 *   neither an array nor a size.
 */
int matrix_has_values(const struct matrix *matrix);

/**
 * Find one value of a matrix.
 *
 * @param const struct matrix *matrix
 *   The matrix.
 * @param int row
 *   The row of the value: 0 for the first one.
 * @param int column
 *   The column of the value: 0 for the first one.
 *
 * @return double*
 *   The place of the value in the matrix, or NULL when matrix is NULL or has no
 *   such position.
 */
double* matrix_get(const struct matrix *matrix, int row, int column);

/**
 * Set one value of a matrix.
 *
 * @param struct matrix *matrix
 *   The matrix.
 * @param int row
 *   The row of the value: 0 for the first one.
 * @param int column
 *   The column of the value: 0 for the first one.
 * @param double value
 *   The value.
 *
 * @return double*
 *   The place of the value in the matrix, or NULL when matrix is NULL or has no
 *   such position. Nothing changes then.
 */
double* matrix_set(struct matrix *matrix, int row, int column, double value);

/**
 * Set every value of a matrix to one number.
 *
 * @param struct matrix *matrix
 *   The matrix.
 * @param double value
 *   The number.
 *
 * @return int
 *   0, or 1 when matrix is NULL.
 */
int matrix_fill(struct matrix *matrix, double value);

/**
 * Fill a matrix with random values.
 *
 * @param struct matrix *matrix
 *   The matrix.
 * @param const struct random_fill *fill
 *   The limits of the values, and the generator. The values are drawn row after
 *   row.
 *
 * @return int
 *   0. 1 when matrix is NULL, or when fill is NULL or refused: no value changes
 *   then. Also 1 when the generator gives a number outside of its range: the
 *   values before it are new then, and the others are as they were.
 */
int matrix_fill_random(struct matrix *matrix, const struct random_fill *fill);

/**
 * Set the values of a matrix from an array.
 *
 * @param struct matrix *matrix
 *   The matrix.
 * @param const double *array
 *   The values, row after row: rows * columns of them.
 * @param int rows
 *   The number of rows in the array. The matrix must have as many.
 * @param int columns
 *   The number of columns in the array. The matrix must have as many.
 *
 * @return int
 *   0, or 1 when matrix or array is NULL, when the matrix has another size, or
 *   when the array overlaps the values of the matrix. Nothing changes then.
 */
int matrix_fill_from_array(struct matrix *matrix, const double *array, int rows, int columns);

/**
 * Copy the values of a matrix into another one of the same size.
 *
 * @param const struct matrix *source
 *   The matrix to copy.
 * @param struct matrix *dest
 *   The matrix that gets the values. It may be source itself.
 *
 * @return int
 *   0, or 1 when one of them is NULL, when their sizes differ, or when they
 *   overlap. Nothing changes then.
 */
int matrix_copy(const struct matrix *source, struct matrix *dest);

/**
 * Add two matrices, value by value: a + b.
 *
 * @param const struct matrix *a
 *   The first matrix.
 * @param const struct matrix *b
 *   The second matrix, of the same size.
 *
 * @return struct matrix*
 *   A new matrix, or NULL when a or b is NULL, when their sizes differ, or when
 *   there is no memory.
 */
struct matrix* matrix_add(const struct matrix *a, const struct matrix *b);

/**
 * Add two matrices, value by value, into a matrix of the caller: a + b.
 *
 * @param const struct matrix *a
 *   The first matrix.
 * @param const struct matrix *b
 *   The second matrix, of the same size.
 * @param struct matrix *dest
 *   The matrix for the sums, of the same size. It may be a or b.
 *
 * @return int
 *   0, or 1 when one of them is NULL, when their sizes differ, or when dest
 *   overlaps a or b. Nothing changes then.
 */
int matrix_add_dest(const struct matrix *a, const struct matrix *b, struct matrix *dest);

/**
 * Subtract a matrix from another one, value by value: a - b.
 *
 * @param const struct matrix *a
 *   The matrix to subtract from.
 * @param const struct matrix *b
 *   The matrix to subtract, of the same size.
 *
 * @return struct matrix*
 *   A new matrix, or NULL when a or b is NULL, when their sizes differ, or when
 *   there is no memory.
 */
struct matrix* matrix_sub(const struct matrix *a, const struct matrix *b);

/**
 * Subtract a matrix from another one, value by value, into a matrix of the
 * caller: a - b.
 *
 * @param const struct matrix *a
 *   The matrix to subtract from.
 * @param const struct matrix *b
 *   The matrix to subtract, of the same size.
 * @param struct matrix *dest
 *   The matrix for the differences, of the same size. It may be a or b.
 *
 * @return int
 *   0, or 1 when one of them is NULL, when their sizes differ, or when dest
 *   overlaps a or b. Nothing changes then.
 */
int matrix_sub_dest(const struct matrix *a, const struct matrix *b, struct matrix *dest);

/**
 * Multiply two matrices: a * b.
 *
 * Each value is the sum of the products of a row of a and a column of b. They
 * are added one after the other, from the first to the last.
 *
 * @param const struct matrix *a
 *   The matrix on the left.
 * @param const struct matrix *b
 *   The matrix on the right, with as many rows as a has columns.
 *
 * @return struct matrix*
 *   A new matrix with the rows of a and the columns of b, or NULL when a or b is
 *   NULL, when their sizes don't fit, or when matrix_create() can't make it.
 */
struct matrix* matrix_mul(const struct matrix *a, const struct matrix *b);

/**
 * Multiply two matrices into a matrix of the caller: a * b. The sums are those of
 * matrix_mul().
 *
 * @param const struct matrix *a
 *   The matrix on the left.
 * @param const struct matrix *b
 *   The matrix on the right, with as many rows as a has columns.
 * @param struct matrix *dest
 *   The matrix for the product, with the rows of a and the columns of b. It may be
 *   neither a nor b, because their values are needed until the end.
 *
 * @return int
 *   0, or 1 when one of them is NULL, when their sizes don't fit, or when dest
 *   shares memory with a or b. Nothing changes then.
 */
int matrix_mul_dest(const struct matrix *a, const struct matrix *b, struct matrix *dest);

/**
 * Multiply every value of a matrix by one number.
 *
 * @param double scalar
 *   The number.
 * @param const struct matrix *matrix
 *   The matrix.
 *
 * @return struct matrix*
 *   A new matrix, or NULL when matrix is NULL or when there is no memory.
 */
struct matrix* matrix_scalar_mul(double scalar, const struct matrix *matrix);

/**
 * Multiply every value of a matrix by one number, into a matrix of the caller.
 *
 * @param double scalar
 *   The number.
 * @param const struct matrix *matrix
 *   The matrix.
 * @param struct matrix *dest
 *   The matrix for the products, of the same size. It may be the first one.
 *
 * @return int
 *   0, or 1 when one of them is NULL, when their sizes differ, or when they
 *   overlap. Nothing changes then.
 */
int matrix_scalar_mul_dest(double scalar, const struct matrix *matrix, struct matrix *dest);

/**
 * Multiply a matrix by a vector: matrix * vector.
 *
 * Each value is the sum of the products of a row and the vector. They are added
 * one after the other, from the first to the last.
 *
 * @param const struct matrix *matrix
 *   The matrix.
 * @param const struct vector *vector
 *   The vector, with as many values as the matrix has columns.
 *
 * @return struct vector*
 *   A new vector with one value for each row, or NULL when one of them is NULL,
 *   when their sizes don't fit, or when there is no memory.
 */
struct vector* matrix_mul_vector(const struct matrix *matrix, const struct vector *vector);

/**
 * Multiply a matrix by a vector, into another vector of the caller: matrix * vector.
 * The sums are those of matrix_mul_vector().
 *
 * @param const struct matrix *matrix
 *   The matrix.
 * @param const struct vector *vector
 *   The vector, with as many values as the matrix has columns.
 * @param struct vector *dest
 *   The vector for the product, with one value for each row. It may not be the
 *   first one, because the values of that are needed until the end.
 *
 * @return int
 *   0, or 1 when one of them is NULL, when their sizes don't fit, or when dest
 *   shares memory with the matrix or the vector. Nothing changes then.
 */
int matrix_mul_vector_dest(const struct matrix *matrix, const struct vector *vector, struct vector *dest);

/**
 * Transpose a matrix: its rows become the columns.
 *
 * @param const struct matrix *matrix
 *   The matrix.
 *
 * @return struct matrix*
 *   A new matrix, or NULL when matrix is NULL or when there is no memory.
 */
struct matrix* matrix_transpose(const struct matrix *matrix);

/**
 * Transpose a matrix into a matrix of the caller: the rows of the first one become
 * the columns of the second one.
 *
 * @param const struct matrix *matrix
 *   The matrix.
 * @param struct matrix *dest
 *   The matrix for the result, with as many rows as the first one has columns, and
 *   as many columns as that one has rows. It may not be the first one, also when
 *   that is square.
 *
 * @return int
 *   0, or 1 when one of them is NULL, when their sizes don't fit, or when they
 *   share memory. Nothing changes then.
 */
int matrix_transpose_dest(const struct matrix *matrix, struct matrix *dest);

/**
 * Factor a symmetric positive-definite matrix: the Cholesky factorization.
 *
 * Formula: A = L * L^T, where L is lower triangular and has positive values on
 * its diagonal.
 *
 * This is the first algorithm in the section "Computation" of Higham (2009),
 * which writes A = R^T * R and calculates R column after column. L is the
 * transpose of R, so here it is calculated row after row, which is called the
 * Cholesky-Banachiewicz algorithm.
 *
 * Only the lower triangle of a is read, so nobody notices an a that isn't
 * symmetric, or one that is a factor already. A second call with dest = a gives a
 * factor of the factor.
 *
 * A singular matrix has a pivot of 0, but rounding often leaves a tiny number there.
 * So a pivot up to n * DBL_EPSILON * A(i, i) is refused, for a matrix with n rows: a
 * smaller one has no right digit. dpstrf() of LAPACK has a limit of this form too, with
 * the largest value of the diagonal. Here it is the one of the same row, so rows of very
 * different sizes pass.
 *
 * That finds most singular matrices, but not each one: the rounding of the earlier rows
 * can leave a larger pivot. How often that happens depends on the values.
 *
 * @param const struct matrix *a
 *   The matrix A, with as many rows as columns.
 * @param struct matrix *dest
 *   The matrix for L, of the same size, with zeros above the diagonal. It may be
 *   a.
 *
 * @return int
 *   0. 1 when a or dest is NULL, when a isn't square, when the sizes differ, or
 *   when the two overlap: nothing changes then. Also 1 when a pivot isn't finite, or
 *   isn't above that limit. Then A isn't positive-definite, or is so close to a
 *   matrix that isn't that a double can't tell, or it has a NaN or an infinity in
 *   its lower triangle. The first rows of dest are new then, and the last of them only
 *   on the left of its diagonal. So dest holds nothing of use, also when it is a.
 */
int matrix_cholesky_dest(const struct matrix *a, struct matrix *dest);

/**
 * Solve A x = b with the Cholesky factor of A.
 *
 * Formula: L y = b, and then L^T x = y. These are the two steps at the end of the
 * section "Computation" of Higham (2009).
 *
 * @param const struct matrix *factor
 *   The factor L, as matrix_cholesky_dest() writes it. A matrix that can't be one
 *   is refused, such as a full A in its place. An A with zeros above its diagonal
 *   isn't noticed, because it looks like a factor: a diagonal one, or one of which
 *   only the lower triangle was stored.
 * @param const struct vector *b
 *   The right-hand side, with one value for each row of the factor.
 * @param struct vector *dest
 *   The vector for the solution x, of the same size. It may be b, and it may not
 *   overlap the factor at all.
 *
 * @return int
 *   0, and every value of x is finite. 1 when one of them is NULL, when factor
 *   isn't square, when the sizes don't fit, when dest overlaps the factor or b, when
 *   a value on the diagonal isn't a finite positive number, or when a value above it
 *   isn't 0: nothing changes then. Also 1 when a value of x isn't finite, because it
 *   is too large, or because factor or b has a NaN or an infinity: dest holds no
 *   solution then.
 */
int matrix_cholesky_solve_dest(const struct matrix *factor, const struct vector *b, struct vector *dest);

/**
 * Turn a matrix with one row or one column into a vector.
 *
 * @param const struct matrix *matrix
 *   The matrix.
 *
 * @return struct vector*
 *   A new vector with the values of the matrix. NULL when matrix is NULL, when it
 *   has more than one row and more than one column, or when there is no memory.
 */
struct vector* matrix_to_vector(const struct matrix *matrix);

/**
 * Turn a vector into a matrix with one column.
 *
 * @param const struct vector *vector
 *   The vector.
 *
 * @return struct matrix*
 *   A new matrix with one row for each value, or NULL when vector is NULL or when
 *   there is no memory.
 */
struct matrix* vector_to_matrix(const struct vector *vector);

/**
 * Print a matrix to the standard output, for a look at its values.
 *
 * Each row has a line of its own, between a line "[" and a line "]". Each value
 * is rounded to 13 decimals, so a very small one is printed as 0. A write that
 * fails isn't told. After setlocale(), the decimal sign is that of the language.
 *
 * @param const struct matrix *matrix
 *   The matrix, or NULL, which prints nothing.
 */
void matrix_print(const struct matrix *matrix);

/**
 * Free a matrix and its values.
 *
 * @param struct matrix *matrix
 *   The matrix, or NULL, which changes nothing.
 */
void matrix_destroy(struct matrix *matrix);

#endif // MATRIXMATH_H
