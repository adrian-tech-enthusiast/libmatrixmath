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
 * @file matrix_operations.c
 * @brief Calculate with matrices: sums, differences, products and the transposed matrix.
 *
 * Each operation comes as a pair. matrix_add_dest() asks matrix_layout.h whether the sizes fit,
 * and lets a loop write into a matrix of the caller. matrix_add() creates the matrix, calls
 * matrix_add_dest(), and frees the matrix again when that refuses the call.
 */

#include <stddef.h>
#include <num.h>
#include "../include/matrixmath.h"
#include "matrix_layout.h"
#include "values.h"
#include "vector_layout.h"

/** {@inheritdoc} */
struct matrix* matrix_add(const struct matrix *a, const struct matrix *b) {
  if (!matrix_internal_has_values(a)) {
    return NULL;
  }
  struct matrix *sums = matrix_create(a->rows, a->columns);
  if (matrix_add_dest(a, b, sums) != 0) {
    matrix_destroy(sums);
    return NULL;
  }
  return sums;
}

/** {@inheritdoc} */
int matrix_add_dest(const struct matrix *a, const struct matrix *b, struct matrix *dest) {
  if (!matrix_internal_can_take_result(dest, a) || !matrix_internal_can_take_result(dest, b)) {
    return 1;
  }
  size_t value_count = matrix_internal_value_count(a);
  num_add(a->items, b->items, dest->items, value_count);
  return 0;
}

/** {@inheritdoc} */
struct matrix* matrix_sub(const struct matrix *a, const struct matrix *b) {
  if (!matrix_internal_has_values(a)) {
    return NULL;
  }
  struct matrix *differences = matrix_create(a->rows, a->columns);
  if (matrix_sub_dest(a, b, differences) != 0) {
    matrix_destroy(differences);
    return NULL;
  }
  return differences;
}

/** {@inheritdoc} */
int matrix_sub_dest(const struct matrix *a, const struct matrix *b, struct matrix *dest) {
  if (!matrix_internal_can_take_result(dest, a) || !matrix_internal_can_take_result(dest, b)) {
    return 1;
  }
  size_t value_count = matrix_internal_value_count(a);
  num_subtract(a->items, b->items, dest->items, value_count);
  return 0;
}

/** {@inheritdoc} */
struct matrix* matrix_mul(const struct matrix *a, const struct matrix *b) {
  if (!matrix_internal_has_values(a) || !matrix_internal_has_values(b)) {
    return NULL;
  }
  struct matrix *product = matrix_create(a->rows, b->columns);
  if (matrix_mul_dest(a, b, product) != 0) {
    matrix_destroy(product);
    return NULL;
  }
  return product;
}

/**
 * Tell whether a matrix can take the product of two others. It can't be one of them, because
 * each of their values is read for several values of the product.
 *
 * @param const struct matrix *dest
 *   The matrix for the product, or NULL.
 * @param const struct matrix *a
 *   The matrix on the left, or NULL.
 * @param const struct matrix *b
 *   The matrix on the right, or NULL.
 *
 * @return int
 *   1 when all have values, the sizes fit, and dest shares no memory with a or b; otherwise 0.
 */
static int can_take_product(const struct matrix *dest, const struct matrix *a, const struct matrix *b) {
  if (!matrix_internal_has_values(dest) || !matrix_internal_has_values(a) || !matrix_internal_has_values(b)) {
    return 0;
  }
  if (a->columns != b->rows || dest->rows != a->rows || dest->columns != b->columns) {
    return 0;
  }
  size_t value_count = matrix_internal_value_count(dest);
  return !matrix_internal_shares_memory(a, dest->items, value_count) && !matrix_internal_shares_memory(b, dest->items, value_count);
}

/**
 * Multiply one row by a matrix.
 *
 * Each value of the product is the sum of the products of the row and a column.
 * They are added row after row of the matrix, for all columns at once. So the
 * memory is read from the beginning to the end, and the additions for one value keep
 * their order. On one machine, a product of two matrices with 100 rows took a fifth of
 * the time that it takes column by column. With 3 rows, it took a sixth more.
 *
 * @param const double *row
 *   The row, with one value for each row of the matrix.
 * @param const struct matrix *matrix
 *   The matrix.
 * @param double *product
 *   The row for the product, with a 0 for each column.
 */
static void multiply_row(const double *row, const struct matrix *matrix, double *product) {
  for (int i = 0; i < matrix->rows; i++) {
    const double *matrix_row = &matrix->items[i * matrix->columns];
    num_add_multiple(row[i], matrix_row, product, (size_t)matrix->columns);
  }
}

/** {@inheritdoc} */
int matrix_mul_dest(const struct matrix *a, const struct matrix *b, struct matrix *dest) {
  if (!can_take_product(dest, a, b)) {
    return 1;
  }
  size_t value_count = matrix_internal_value_count(dest);
  num_fill(0.0, dest->items, value_count);
  for (int row = 0; row < a->rows; row++) {
    const double *a_row = &a->items[row * a->columns];
    double *product_row = &dest->items[row * dest->columns];
    multiply_row(a_row, b, product_row);
  }
  return 0;
}

/** {@inheritdoc} */
struct matrix* matrix_scalar_mul(double scalar, const struct matrix *matrix) {
  if (!matrix_internal_has_values(matrix)) {
    return NULL;
  }
  struct matrix *products = matrix_create(matrix->rows, matrix->columns);
  if (matrix_scalar_mul_dest(scalar, matrix, products) != 0) {
    matrix_destroy(products);
    return NULL;
  }
  return products;
}

/** {@inheritdoc} */
int matrix_scalar_mul_dest(double scalar, const struct matrix *matrix, struct matrix *dest) {
  if (!matrix_internal_can_take_result(dest, matrix)) {
    return 1;
  }
  size_t value_count = matrix_internal_value_count(matrix);
  num_scale(scalar, matrix->items, dest->items, value_count);
  return 0;
}

/** {@inheritdoc} */
struct vector* matrix_mul_vector(const struct matrix *matrix, const struct vector *vector) {
  if (!matrix_internal_has_values(matrix)) {
    return NULL;
  }
  struct vector *product = vector_create(matrix->rows);
  if (matrix_mul_vector_dest(matrix, vector, product) != 0) {
    vector_destroy(product);
    return NULL;
  }
  return product;
}

/**
 * Tell whether a vector can take the product of a matrix and another vector. It can't be the
 * other one, because each value of that is read for all values of the product.
 *
 * @param const struct vector *dest
 *   The vector for the product, or NULL.
 * @param const struct matrix *matrix
 *   The matrix, or NULL.
 * @param const struct vector *vector
 *   The other vector, or NULL.
 *
 * @return int
 *   1 when all have values, the sizes fit, and dest shares no memory with the two others;
 *   otherwise 0.
 */
static int can_take_vector_product(const struct vector *dest, const struct matrix *matrix, const struct vector *vector) {
  if (!vector_internal_has_values(dest) || !matrix_internal_has_values(matrix) || !vector_internal_has_values(vector)) {
    return 0;
  }
  if (matrix->columns != vector->count || dest->count != matrix->rows) {
    return 0;
  }
  if (matrix_internal_shares_memory(matrix, dest->items, (size_t)dest->count)) {
    return 0;
  }
  return !matrixmath_internal_values_overlap(vector->items, (size_t)vector->count, dest->items, (size_t)dest->count);
}

/** {@inheritdoc} */
int matrix_mul_vector_dest(const struct matrix *matrix, const struct vector *vector, struct vector *dest) {
  if (!can_take_vector_product(dest, matrix, vector)) {
    return 1;
  }
  for (int row = 0; row < matrix->rows; row++) {
    const double *values = &matrix->items[row * matrix->columns];
    dest->items[row] = num_sum_products(0.0, values, vector->items, (size_t)vector->count);
  }
  return 0;
}

/** {@inheritdoc} */
struct matrix* matrix_transpose(const struct matrix *matrix) {
  if (!matrix_internal_has_values(matrix)) {
    return NULL;
  }
  struct matrix *transposed = matrix_create(matrix->columns, matrix->rows);
  if (matrix_transpose_dest(matrix, transposed) != 0) {
    matrix_destroy(transposed);
    return NULL;
  }
  return transposed;
}

/**
 * Tell whether a matrix can take the transposed form of another one. It can't be that one,
 * because a value would take the place of another one that isn't read yet.
 *
 * @param const struct matrix *dest
 *   The matrix for the result, or NULL.
 * @param const struct matrix *matrix
 *   The other matrix, or NULL.
 *
 * @return int
 *   1 when both have values, dest has as many rows as the other one has columns, and the
 *   other way round, and they share no memory; otherwise 0.
 */
static int can_take_transposed(const struct matrix *dest, const struct matrix *matrix) {
  if (!matrix_internal_has_values(dest) || !matrix_internal_has_values(matrix)) {
    return 0;
  }
  if (dest->rows != matrix->columns || dest->columns != matrix->rows) {
    return 0;
  }
  size_t value_count = matrix_internal_value_count(dest);
  return !matrix_internal_shares_memory(matrix, dest->items, value_count);
}

/** {@inheritdoc} */
int matrix_transpose_dest(const struct matrix *matrix, struct matrix *dest) {
  if (!can_take_transposed(dest, matrix)) {
    return 1;
  }
  for (int row = 0; row < matrix->rows; row++) {
    const double *values = &matrix->items[row * matrix->columns];
    for (int column = 0; column < matrix->columns; column++) {
      int index = (column * dest->columns) + row;
      dest->items[index] = values[column];
    }
  }
  return 0;
}
