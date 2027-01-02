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
 * It is for programs that calculate with objects of their own. A library that takes numbers from a
 * program is better off with a plain array and a count, as in matrixmath_rows.h.
 *
 * - One array: a vector and a matrix hold their values in one array, a matrix row after row, which
 *   is called row-major order.
 * - Two forms: a function with _create_ in its name makes a new object, and the program destroys
 *   it. One that ends in _into writes into an object of the program, and its status says what went
 *   wrong. Both calculate the same.
 * - Memory: every object comes from liballocator, and goes back with vector_destroy() or
 *   matrix_destroy(). A create function gives NULL when there is no memory, and for everything that
 *   its _into function refuses.
 * - The result may replace an operand: a function that ends in _into also takes the same object as
 *   an operand and for the result. Two objects that share only a part of their values are refused:
 *   a result would take the place of a value that isn't read yet.
 * - Some results need a place of their own, because the operands are read until the end: those of
 *   vector_join_into(), matrix_multiply_into(), matrix_multiply_vector_into() and
 *   matrix_transpose_into(). For matrix_cholesky_solve_into() this holds for its factor.
 * - A missing object: NULL is refused, and so is a struct that was only set to 0, one without its
 *   array, and one with more values than the memory can hold. vector_has_values() and
 *   matrix_has_values() ask the same question for a program.
 * - After a refusal, no array has changed, unless the function says otherwise. A single number that
 *   a function gives through a pointer is NaN then.
 * - Sums: each sum of products begins with 0. So a product of -0 and 1 comes out as 0, without its
 *   sign.
 * - Large results: the functions calculate as IEEE 754 says. A result that is too large for a
 *   double is an infinity, a NaN stays a NaN, and neither is a failure. Only the Cholesky functions
 *   refuse them, and say so.
 * - Threads: the library keeps nothing between two calls, so several threads can use it at the same
 *   time, each with places of its own for the results.
 *
 * @see https://doi.org/10.1002/wics.18
 *   Nicholas J. Higham, "Cholesky factorization", 2009. Also at
 *   https://eprints.maths.manchester.ac.uk/1199/
 */

#ifndef MATRIXMATH_H
#define MATRIXMATH_H

#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include "matrixmath_status_codes.h"

/**
 * A vector: a list of numbers.
 *
 * The values stand in one block, one after the other, so items[i] reads and writes a value without
 * a call.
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
   * @var size_t count.
   */
  size_t count;
};

/**
 * A matrix: a table of numbers.
 *
 * The values stand in one block, row after row, so the value in a row and a column is items[row *
 * column_count + column].
 */
struct matrix {

  /**
   * The values: row_count * column_count of them.
   *
   * @var double *items.
   */
  double *items;

  /**
   * The number of rows.
   *
   * @var size_t row_count.
   */
  size_t row_count;

  /**
   * The number of columns.
   *
   * @var size_t column_count.
   */
  size_t column_count;
};

/**
 * What vector_change_each() does with a value.
 *
 * @param double value
 *   The value in the vector.
 * @param void *context
 *   What the program gave to vector_change_each().
 *
 * @return double
 *   The value that takes its place.
 */
typedef double (*vector_change_function)(double value, void *context);

/**
 * Create a vector whose values are all 0.
 *
 * @param size_t count
 *   The number of values, at least 1.
 *
 * @return struct vector*
 *   The vector, or NULL when count is 0 or when there is no memory.
 */
struct vector* vector_create(size_t count);

/**
 * Create a vector whose values are all the same.
 *
 * @param size_t count
 *   The number of values, at least 1.
 * @param double value
 *   The value.
 *
 * @return struct vector*
 *   The vector, or NULL when count is 0 or when there is no memory.
 */
struct vector* vector_create_with_value(size_t count, double value);

/**
 * Create a vector from an array of values. With the items of a matrix, it makes a vector of a row,
 * or of the whole matrix.
 *
 * @param const double *values
 *   The values, which are copied.
 * @param size_t count
 *   How many, at least 1.
 *
 * @return struct vector*
 *   The vector, or NULL when values is NULL, when count is 0 or when there is no memory.
 */
struct vector* vector_create_from_array(const double *values, size_t count);

/**
 * Tell whether a vector is there and has values.
 *
 * A count alone doesn't say that the array is there. So ask this before your program reads items
 * itself.
 *
 * @param const struct vector *vector
 *   The vector, or NULL.
 *
 * @return bool
 *   True when it has its array and at least one value. A struct that was only set to 0 has neither.
 */
bool vector_has_values(const struct vector *vector);

/**
 * Read one value of a vector.
 *
 * @param const struct vector *vector
 *   The vector.
 * @param size_t index
 *   The place of the value: 0 for the first one.
 * @param double *value_out
 *   Receives the value, and NaN when there is no such place.
 *
 * @return enum matrix_status
 *   MATRIX_OK, or MATRIX_BAD_ARGUMENT when there is no vector, no such place or no value_out.
 */
enum matrix_status vector_read(const struct vector *vector, size_t index, double *value_out);

/**
 * Set one value of a vector.
 *
 * @param struct vector *vector
 *   The vector.
 * @param size_t index
 *   The place of the value: 0 for the first one.
 * @param double value
 *   The value.
 *
 * @return enum matrix_status
 *   MATRIX_OK, or MATRIX_BAD_ARGUMENT when there is no vector or no such place.
 */
enum matrix_status vector_set(struct vector *vector, size_t index, double value);

/**
 * Set every value of a vector to one number.
 *
 * @param struct vector *vector
 *   The vector.
 * @param double value
 *   The number.
 *
 * @return enum matrix_status
 *   MATRIX_OK, or MATRIX_BAD_ARGUMENT when there is no vector.
 */
enum matrix_status vector_fill(struct vector *vector, double value);

/**
 * Copy the values of a vector into another one.
 *
 * @param const struct vector *source
 *   The vector to copy.
 * @param struct vector *copy_out
 *   Receives the values. It has the same size, and it may be source itself.
 *
 * @return enum matrix_status
 *   MATRIX_OK, or MATRIX_BAD_ARGUMENT when one of them is missing, when their sizes differ, or when
 *   they overlap.
 */
enum matrix_status vector_copy_into(const struct vector *source, struct vector *copy_out);

/**
 * Create a vector with the same values as another one.
 *
 * @param const struct vector *source
 *   The vector to copy.
 *
 * @return struct vector*
 *   The copy, or NULL.
 */
struct vector* vector_create_copy(const struct vector *source);

/**
 * Copy an array of values into a vector.
 *
 * @param const double *values
 *   The values.
 * @param struct vector *copy_out
 *   Receives them.
 * @param size_t count
 *   How many values the array has. The vector has as many.
 *
 * @return enum matrix_status
 *   MATRIX_OK, or MATRIX_BAD_ARGUMENT when one of them is missing, when the vector has another
 *   size, or when the array overlaps its values and isn't the same one.
 */
enum matrix_status vector_copy_array_into(const double *values, struct vector *copy_out, size_t count);

/**
 * Join two vectors: the values of the first one, and then those of the second one.
 *
 * @param const struct vector *first
 *   The first vector.
 * @param const struct vector *second
 *   The second vector.
 * @param struct vector *joined_out
 *   Receives the values of both. It has as many as the two together, and shares no memory with
 *   them.
 *
 * @return enum matrix_status
 *   MATRIX_OK, or MATRIX_BAD_ARGUMENT when one of them is missing, when the sizes don't fit, or
 *   when joined_out shares memory with one of the others.
 */
enum matrix_status vector_join_into(const struct vector *first, const struct vector *second, struct vector *joined_out);

/**
 * Create a vector with the values of two others, as vector_join_into() does.
 *
 * @param const struct vector *first
 *   The first vector.
 * @param const struct vector *second
 *   The second vector.
 *
 * @return struct vector*
 *   The vector, or NULL.
 */
struct vector* vector_create_joined(const struct vector *first, const struct vector *second);

/**
 * Add two vectors, value by value: first + second.
 *
 * @param const struct vector *first
 *   The first vector.
 * @param const struct vector *second
 *   The second vector, of the same size.
 * @param struct vector *sums_out
 *   Receives the sums. It has the same size, and it may be one of the two.
 *
 * @return enum matrix_status
 *   MATRIX_OK, or MATRIX_BAD_ARGUMENT when one of them is missing, when their sizes differ, or when
 *   sums_out overlaps one of the others.
 */
enum matrix_status vector_add_into(const struct vector *first, const struct vector *second, struct vector *sums_out);

/**
 * Create the sum of two vectors, as vector_add_into() calculates it.
 *
 * @param const struct vector *first
 *   The first vector.
 * @param const struct vector *second
 *   The second vector, of the same size.
 *
 * @return struct vector*
 *   The sums, or NULL.
 */
struct vector* vector_create_sum(const struct vector *first, const struct vector *second);

/**
 * Subtract a vector from another one, value by value: first - second.
 *
 * @param const struct vector *first
 *   The vector to subtract from.
 * @param const struct vector *second
 *   The vector to subtract, of the same size.
 * @param struct vector *differences_out
 *   Receives the differences. It has the same size, and it may be one of the two.
 *
 * @return enum matrix_status
 *   MATRIX_OK, or MATRIX_BAD_ARGUMENT when one of them is missing, when their sizes differ, or when
 *   differences_out overlaps one of the others.
 */
enum matrix_status vector_subtract_into(const struct vector *first, const struct vector *second, struct vector *differences_out);

/**
 * Create the difference of two vectors, as vector_subtract_into() calculates it.
 *
 * @param const struct vector *first
 *   The vector to subtract from.
 * @param const struct vector *second
 *   The vector to subtract, of the same size.
 *
 * @return struct vector*
 *   The differences, or NULL.
 */
struct vector* vector_create_difference(const struct vector *first, const struct vector *second);

/**
 * Multiply two vectors, value by value: the Hadamard product.
 *
 * With [1, 2, 3] and [9, 10, 11] it is [1 * 9, 2 * 10, 3 * 11] = [9, 20, 33]. vector_dot_product()
 * adds the products up.
 *
 * @param const struct vector *first
 *   The first vector.
 * @param const struct vector *second
 *   The second vector, of the same size.
 * @param struct vector *products_out
 *   Receives the products. It has the same size, and it may be one of the two.
 *
 * @return enum matrix_status
 *   MATRIX_OK, or MATRIX_BAD_ARGUMENT when one of them is missing, when their sizes differ, or when
 *   products_out overlaps one of the others.
 */
enum matrix_status vector_multiply_values_into(const struct vector *first, const struct vector *second, struct vector *products_out);

/**
 * Create the products of two vectors, as vector_multiply_values_into() calculates them.
 *
 * @param const struct vector *first
 *   The first vector.
 * @param const struct vector *second
 *   The second vector, of the same size.
 *
 * @return struct vector*
 *   The products, or NULL.
 */
struct vector* vector_create_value_products(const struct vector *first, const struct vector *second);

/**
 * Multiply every value of a vector by one number.
 *
 * @param const struct vector *vector
 *   The vector.
 * @param double factor
 *   The number.
 * @param struct vector *products_out
 *   Receives the products. It has the same size, and it may be the first one.
 *
 * @return enum matrix_status
 *   MATRIX_OK, or MATRIX_BAD_ARGUMENT when one of them is missing, when their sizes differ, or when
 *   they overlap.
 */
enum matrix_status vector_scale_into(const struct vector *vector, double factor, struct vector *products_out);

/**
 * Create a vector with every value of another one times a number, as vector_scale_into() does.
 *
 * @param const struct vector *vector
 *   The vector.
 * @param double factor
 *   The number.
 *
 * @return struct vector*
 *   The products, or NULL.
 */
struct vector* vector_create_scaled(const struct vector *vector, double factor);

/**
 * Calculate the dot product of two vectors: the sum of first[i] * second[i].
 *
 * The products are added one after the other, from the first to the last.
 *
 * @param const struct vector *first
 *   The first vector.
 * @param const struct vector *second
 *   The second vector, of the same size.
 * @param double *product_out
 *   Receives the sum, and NaN after a refusal. It may be one of the values of the two vectors,
 *   because it is written last.
 *
 * @return enum matrix_status
 *   MATRIX_OK, or MATRIX_BAD_ARGUMENT when one of them is missing or when the sizes differ.
 */
enum matrix_status vector_dot_product(const struct vector *first, const struct vector *second, double *product_out);

/**
 * Change every value of a vector with a function, from the first value to the last.
 *
 * @param struct vector *vector
 *   The vector.
 * @param vector_change_function change
 *   The function. It is called once for each value.
 * @param void *context
 *   What the function gets with each call. It may be NULL when the function needs nothing.
 *
 * @return enum matrix_status
 *   MATRIX_OK, or MATRIX_BAD_ARGUMENT when there is no vector or no function.
 */
enum matrix_status vector_change_each(struct vector *vector, vector_change_function change, void *context);

/**
 * Write the values of a vector to a stream, for a person who looks at them.
 *
 * The text is "[4.0000000000000, 3.0000000000000]", without a line break, so the program can write
 * something in front of it and behind it. Each value is rounded to 13 decimals, so a very small one
 * is written as 0. After setlocale(), the decimal sign is that of the language, which may be a
 * comma too.
 *
 * @param const struct vector *vector
 *   The vector.
 * @param FILE *stream
 *   The stream, such as stdout.
 *
 * @return enum matrix_status
 *   MATRIX_OK. MATRIX_BAD_ARGUMENT when there is no vector or no stream. MATRIX_WRITE_FAILED when
 *   the stream didn't take all of the text. A stream keeps the last part of its text for a while,
 *   so a full disk can show only when the program calls fflush() or fclose().
 */
enum matrix_status vector_write_text(const struct vector *vector, FILE *stream);

/**
 * Free a vector and its values, and set the pointer of the program to NULL.
 *
 * @param struct vector **vector
 *   The address of the pointer. NULL is allowed, and so is a pointer that is NULL: nothing happens
 *   then.
 */
void vector_destroy(struct vector **vector);

/**
 * Create a matrix whose values are all 0.
 *
 * @param size_t row_count
 *   The number of rows, at least 1.
 * @param size_t column_count
 *   The number of columns, at least 1.
 *
 * @return struct matrix*
 *   The matrix, or NULL when one of the two is 0, when no memory can hold so many values, or when
 *   there is no memory.
 */
struct matrix* matrix_create(size_t row_count, size_t column_count);

/**
 * Create a matrix from an array of values. With the items of a vector, its count and 1, it makes a
 * matrix with one column.
 *
 * @param const double *values
 *   The values, row after row, which are copied: row_count * column_count of them.
 * @param size_t row_count
 *   The number of rows, at least 1.
 * @param size_t column_count
 *   The number of columns, at least 1.
 *
 * @return struct matrix*
 *   The matrix, or NULL when values is NULL, or when matrix_create() can't make it.
 */
struct matrix* matrix_create_from_array(const double *values, size_t row_count, size_t column_count);

/**
 * Tell whether a matrix is there and has values, as vector_has_values() does for a vector.
 *
 * @param const struct matrix *matrix
 *   The matrix, or NULL.
 *
 * @return bool
 *   True when it has its array, at least one row and one column, and not more values than the
 *   memory can hold. A struct that was only set to 0 has neither an array nor a size.
 */
bool matrix_has_values(const struct matrix *matrix);

/**
 * Count the values of a matrix.
 *
 * @param const struct matrix *matrix
 *   The matrix, or NULL.
 *
 * @return size_t
 *   Its rows times its columns, or 0 when matrix_has_values() says no.
 */
size_t matrix_count_values(const struct matrix *matrix);

/**
 * Read one value of a matrix.
 *
 * @param const struct matrix *matrix
 *   The matrix.
 * @param size_t row
 *   The row of the value: 0 for the first one.
 * @param size_t column
 *   The column of the value: 0 for the first one.
 * @param double *value_out
 *   Receives the value, and NaN when there is no such place.
 *
 * @return enum matrix_status
 *   MATRIX_OK, or MATRIX_BAD_ARGUMENT when there is no matrix, no such place or no value_out.
 */
enum matrix_status matrix_read(const struct matrix *matrix, size_t row, size_t column, double *value_out);

/**
 * Set one value of a matrix.
 *
 * @param struct matrix *matrix
 *   The matrix.
 * @param size_t row
 *   The row of the value: 0 for the first one.
 * @param size_t column
 *   The column of the value: 0 for the first one.
 * @param double value
 *   The value.
 *
 * @return enum matrix_status
 *   MATRIX_OK, or MATRIX_BAD_ARGUMENT when there is no matrix or no such place.
 */
enum matrix_status matrix_set(struct matrix *matrix, size_t row, size_t column, double value);

/**
 * Find a row of a matrix that is only read, as an array.
 *
 * @param const struct matrix *matrix
 *   The matrix.
 * @param size_t row
 *   The row: 0 for the first one.
 *
 * @return const double*
 *   The first of its column_count values, or NULL when there is no such row. The address is good
 *   until the matrix is destroyed.
 */
const double* matrix_view_row(const struct matrix *matrix, size_t row);

/**
 * Find a row of a matrix, as an array that the program may change.
 *
 * @param struct matrix *matrix
 *   The matrix.
 * @param size_t row
 *   The row: 0 for the first one.
 *
 * @return double*
 *   The first of its column_count values, or NULL when there is no such row. The address is good
 *   until the matrix is destroyed.
 */
double* matrix_get_row(struct matrix *matrix, size_t row);

/**
 * Set every value of a matrix to one number.
 *
 * @param struct matrix *matrix
 *   The matrix.
 * @param double value
 *   The number.
 *
 * @return enum matrix_status
 *   MATRIX_OK, or MATRIX_BAD_ARGUMENT when there is no matrix.
 */
enum matrix_status matrix_fill(struct matrix *matrix, double value);

/**
 * Copy the values of a matrix into another one.
 *
 * @param const struct matrix *source
 *   The matrix to copy.
 * @param struct matrix *copy_out
 *   Receives the values. It has the same size, and it may be source itself.
 *
 * @return enum matrix_status
 *   MATRIX_OK, or MATRIX_BAD_ARGUMENT when one of them is missing, when their sizes differ, or when
 *   they overlap.
 */
enum matrix_status matrix_copy_into(const struct matrix *source, struct matrix *copy_out);

/**
 * Create a matrix with the same values as another one.
 *
 * @param const struct matrix *source
 *   The matrix to copy.
 *
 * @return struct matrix*
 *   The copy, or NULL.
 */
struct matrix* matrix_create_copy(const struct matrix *source);

/**
 * Copy an array of values into a matrix.
 *
 * @param const double *values
 *   The values, row after row: row_count * column_count of them.
 * @param struct matrix *copy_out
 *   Receives them.
 * @param size_t row_count
 *   The number of rows in the array. The matrix has as many.
 * @param size_t column_count
 *   The number of columns in the array. The matrix has as many.
 *
 * @return enum matrix_status
 *   MATRIX_OK, or MATRIX_BAD_ARGUMENT when one of them is missing, when the matrix has another
 *   size, or when the array overlaps its values and isn't the same one.
 */
enum matrix_status matrix_copy_array_into(const double *values, struct matrix *copy_out, size_t row_count, size_t column_count);

/**
 * Add two matrices, value by value: first + second.
 *
 * @param const struct matrix *first
 *   The first matrix.
 * @param const struct matrix *second
 *   The second matrix, of the same size.
 * @param struct matrix *sums_out
 *   Receives the sums. It has the same size, and it may be one of the two.
 *
 * @return enum matrix_status
 *   MATRIX_OK, or MATRIX_BAD_ARGUMENT when one of them is missing, when their sizes differ, or when
 *   sums_out overlaps one of the others.
 */
enum matrix_status matrix_add_into(const struct matrix *first, const struct matrix *second, struct matrix *sums_out);

/**
 * Create the sum of two matrices, as matrix_add_into() calculates it.
 *
 * @param const struct matrix *first
 *   The first matrix.
 * @param const struct matrix *second
 *   The second matrix, of the same size.
 *
 * @return struct matrix*
 *   The sums, or NULL.
 */
struct matrix* matrix_create_sum(const struct matrix *first, const struct matrix *second);

/**
 * Subtract a matrix from another one, value by value: first - second.
 *
 * @param const struct matrix *first
 *   The matrix to subtract from.
 * @param const struct matrix *second
 *   The matrix to subtract, of the same size.
 * @param struct matrix *differences_out
 *   Receives the differences. It has the same size, and it may be one of the two.
 *
 * @return enum matrix_status
 *   MATRIX_OK, or MATRIX_BAD_ARGUMENT when one of them is missing, when their sizes differ, or when
 *   differences_out overlaps one of the others.
 */
enum matrix_status matrix_subtract_into(const struct matrix *first, const struct matrix *second, struct matrix *differences_out);

/**
 * Create the difference of two matrices, as matrix_subtract_into() calculates it.
 *
 * @param const struct matrix *first
 *   The matrix to subtract from.
 * @param const struct matrix *second
 *   The matrix to subtract, of the same size.
 *
 * @return struct matrix*
 *   The differences, or NULL.
 */
struct matrix* matrix_create_difference(const struct matrix *first, const struct matrix *second);

/**
 * Multiply two matrices: left * right.
 *
 * Each value is the sum of the products of a row of the left one and a column of the right one.
 * They are added one after the other, from the first to the last.
 *
 * @param const struct matrix *left
 *   The matrix on the left.
 * @param const struct matrix *right
 *   The matrix on the right, with as many rows as the left one has columns.
 * @param struct matrix *product_out
 *   Receives the product. It has the rows of the left one and the columns of the right one, and
 *   shares no memory with them, because their values are needed until the end.
 *
 * @return enum matrix_status
 *   MATRIX_OK, or MATRIX_BAD_ARGUMENT when one of them is missing, when their sizes don't fit, or
 *   when product_out shares memory with one of the others.
 */
enum matrix_status matrix_multiply_into(const struct matrix *left, const struct matrix *right, struct matrix *product_out);

/**
 * Create the product of two matrices, as matrix_multiply_into() calculates it.
 *
 * @param const struct matrix *left
 *   The matrix on the left.
 * @param const struct matrix *right
 *   The matrix on the right, with as many rows as the left one has columns.
 *
 * @return struct matrix*
 *   The product, or NULL.
 */
struct matrix* matrix_create_product(const struct matrix *left, const struct matrix *right);

/**
 * Multiply a matrix by a vector: matrix * vector.
 *
 * Each value is the sum of the products of a row and the vector. They are added one after the
 * other, from the first to the last.
 *
 * @param const struct matrix *matrix
 *   The matrix.
 * @param const struct vector *vector
 *   The vector, with as many values as the matrix has columns.
 * @param struct vector *product_out
 *   Receives the product. It has one value for each row, and shares no memory with the others,
 *   because their values are needed until the end.
 *
 * @return enum matrix_status
 *   MATRIX_OK, or MATRIX_BAD_ARGUMENT when one of them is missing, when their sizes don't fit, or
 *   when product_out shares memory with one of the others.
 */
enum matrix_status matrix_multiply_vector_into(const struct matrix *matrix, const struct vector *vector, struct vector *product_out);

/**
 * Create the product of a matrix and a vector, as matrix_multiply_vector_into() calculates it.
 *
 * @param const struct matrix *matrix
 *   The matrix.
 * @param const struct vector *vector
 *   The vector, with as many values as the matrix has columns.
 *
 * @return struct vector*
 *   The product, with one value for each row, or NULL.
 */
struct vector* vector_create_matrix_product(const struct matrix *matrix, const struct vector *vector);

/**
 * Multiply every value of a matrix by one number.
 *
 * @param const struct matrix *matrix
 *   The matrix.
 * @param double factor
 *   The number.
 * @param struct matrix *products_out
 *   Receives the products. It has the same size, and it may be the first one.
 *
 * @return enum matrix_status
 *   MATRIX_OK, or MATRIX_BAD_ARGUMENT when one of them is missing, when their sizes differ, or when
 *   they overlap.
 */
enum matrix_status matrix_scale_into(const struct matrix *matrix, double factor, struct matrix *products_out);

/**
 * Create a matrix with every value of another one times a number, as matrix_scale_into() does.
 *
 * @param const struct matrix *matrix
 *   The matrix.
 * @param double factor
 *   The number.
 *
 * @return struct matrix*
 *   The products, or NULL.
 */
struct matrix* matrix_create_scaled(const struct matrix *matrix, double factor);

/**
 * Transpose a matrix: its rows become the columns.
 *
 * @param const struct matrix *matrix
 *   The matrix.
 * @param struct matrix *transposed_out
 *   Receives the values. It has as many rows as the first one has columns, and as many columns as
 *   that one has rows. It shares no memory with the first one, also when that is square.
 *
 * @return enum matrix_status
 *   MATRIX_OK, or MATRIX_BAD_ARGUMENT when one of them is missing, when their sizes don't fit, or
 *   when they share memory.
 */
enum matrix_status matrix_transpose_into(const struct matrix *matrix, struct matrix *transposed_out);

/**
 * Create the transpose of a matrix, as matrix_transpose_into() does.
 *
 * @param const struct matrix *matrix
 *   The matrix.
 *
 * @return struct matrix*
 *   The transpose, or NULL.
 */
struct matrix* matrix_create_transposed(const struct matrix *matrix);

/**
 * Factor a symmetric positive-definite matrix: the Cholesky factorization.
 *
 * Formula: A = L * L^T, where L is lower triangular and has positive values on its diagonal.
 *
 * This is the first algorithm in the section "Computation" of Higham (2009), which writes A = R^T *
 * R and calculates R column after column. L is the transpose of R, so here it is calculated row
 * after row, which is called the Cholesky-Banachiewicz algorithm.
 *
 * Only the lower triangle of A is read, so nobody notices a matrix that isn't symmetric, or one
 * that is a factor already. A second call with the same matrix for both gives a factor of the
 * factor.
 *
 * A singular matrix has a pivot of 0, but rounding often leaves a tiny number there. So a pivot up
 * to n * DBL_EPSILON * A(i, i) is refused, for a matrix with n rows: a smaller one has no right
 * digit. dpstrf() of LAPACK has a limit of this form too, with the largest value of the diagonal.
 * Here it is the one of the same row, so rows of very different sizes pass.
 *
 * That finds most singular matrices, but not each one: the rounding of the earlier rows can leave a
 * larger pivot. How often that happens depends on the values. And a matrix that was made by a
 * subtraction can pass, although it has no answer, such as a covariance as the mean of the squares
 * less the square of the mean: its diagonal is only rounding itself then. The program knows how
 * large the numbers were before the subtraction, and has to compare the pivots with them.
 *
 * @param const struct matrix *matrix
 *   The matrix A, with as many rows as columns.
 * @param struct matrix *factor_out
 *   Receives L, with zeros above the diagonal. It has the same size, and it may be A itself.
 *
 * @return enum matrix_status
 *   MATRIX_OK. MATRIX_BAD_ARGUMENT when one of them is missing, when A isn't square, when the sizes
 *   differ, or when the two overlap. MATRIX_NOT_POSITIVE_DEFINITE when a pivot isn't above that
 *   limit, and MATRIX_NOT_FINITE when one is infinite or NaN. After these two, the first rows of
 *   factor_out are new, and the last of them only on the left of its diagonal. So it holds nothing
 *   of use, also when it is A.
 */
enum matrix_status matrix_cholesky_into(const struct matrix *matrix, struct matrix *factor_out);

/**
 * Solve A x = b with the Cholesky factor of A.
 *
 * Formula: L y = b, and then L^T x = y. These are the two steps at the end of the section
 * "Computation" of Higham (2009).
 *
 * @param const struct matrix *factor
 *   The factor L, as matrix_cholesky_into() writes it. A matrix that can't be one is refused, such
 *   as a full A in its place. An A with zeros above its diagonal isn't noticed, because it looks
 *   like a factor: a diagonal one, or one of which only the lower triangle was stored.
 * @param const struct vector *right_side
 *   The right-hand side b, with one value for each row of the factor.
 * @param struct vector *solution_out
 *   Receives the solution x. It has the same size, and it may be b. It shares no memory with the
 *   factor.
 *
 * @return enum matrix_status
 *   MATRIX_OK, and every value of x is finite. MATRIX_BAD_ARGUMENT when one of them is missing,
 *   when the sizes don't fit, when solution_out overlaps one of the others, or when the factor
 *   isn't one: it isn't square, a value on its diagonal isn't a finite positive number, or one
 *   above it isn't 0. MATRIX_NOT_FINITE when a value of x isn't finite, because it is too large, or
 *   because the factor or b has an infinity or a NaN. Then solution_out holds no solution.
 */
enum matrix_status matrix_cholesky_solve_into(const struct matrix *factor, const struct vector *right_side, struct vector *solution_out);

/**
 * Write the values of a matrix to a stream, for a person who looks at them.
 *
 * Each row has a line of its own, between a line "[" and the "]" at the end. Behind that stands no
 * line break, as in vector_write_text(), whose values look the same.
 *
 * @param const struct matrix *matrix
 *   The matrix.
 * @param FILE *stream
 *   The stream, such as stdout.
 *
 * @return enum matrix_status
 *   MATRIX_OK. MATRIX_BAD_ARGUMENT when there is no matrix or no stream. MATRIX_WRITE_FAILED when
 *   the stream didn't take all of the text, as for vector_write_text().
 */
enum matrix_status matrix_write_text(const struct matrix *matrix, FILE *stream);

/**
 * Free a matrix and its values, and set the pointer of the program to NULL.
 *
 * @param struct matrix **matrix
 *   The address of the pointer. NULL is allowed, and so is a pointer that is NULL: nothing happens
 *   then.
 */
void matrix_destroy(struct matrix **matrix);

#endif // MATRIXMATH_H
