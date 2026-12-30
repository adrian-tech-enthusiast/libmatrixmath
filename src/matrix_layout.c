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
 * @file matrix_layout.c
 * @brief The size of a matrix, and its values one by one: they stand row after row in one array.
 *
 * matrix_get() and matrix_set() stand here, and not beside matrix_fill(): a program calls them for
 * each value, and the compiler can place the questions about the size in them only when both are in
 * one file. On one machine, a call took about 12 cycles so, and 18 with the questions in a file of
 * their own.
 */

#include <limits.h>
#include <stddef.h>
#include "values.h"
#include "matrix_layout.h"

/** {@inheritdoc} */
int matrix_internal_size_is_allowed(int rows, int columns) {
  long long value_count = (long long)rows * columns;
  return rows > 0 && columns > 0 && value_count <= INT_MAX;
}

/** {@inheritdoc} */
int matrix_internal_has_values(const struct matrix *matrix) {
  return matrix != NULL && matrix->items != NULL && matrix_internal_size_is_allowed(matrix->rows, matrix->columns);
}

/** {@inheritdoc} */
size_t matrix_internal_value_count(const struct matrix *matrix) {
  return (size_t)matrix->rows * (size_t)matrix->columns;
}

/** {@inheritdoc} */
int matrix_internal_has_same_size(const struct matrix *a, const struct matrix *b) {
  if (!matrix_internal_has_values(a) || !matrix_internal_has_values(b)) {
    return 0;
  }
  return a->rows == b->rows && a->columns == b->columns;
}

/** {@inheritdoc} */
int matrix_internal_can_take_result(const struct matrix *dest, const struct matrix *operand) {
  if (!matrix_internal_has_same_size(dest, operand)) {
    return 0;
  }
  size_t value_count = matrix_internal_value_count(dest);
  return matrixmath_internal_values_can_replace(operand->items, dest->items, value_count);
}

/** {@inheritdoc} */
int matrix_internal_shares_memory(const struct matrix *matrix, const double *values, size_t count) {
  size_t value_count = matrix_internal_value_count(matrix);
  return matrixmath_internal_values_overlap(matrix->items, value_count, values, count);
}

/**
 * Tell whether a matrix is there and has a position.
 *
 * @param const struct matrix *matrix
 *   The matrix, or NULL.
 * @param int row
 *   The row.
 * @param int column
 *   The column.
 *
 * @return int
 *   1 when it has, otherwise 0.
 */
static int has_position(const struct matrix *matrix, int row, int column) {
  if (!matrix_internal_has_values(matrix) || row < 0 || column < 0) {
    return 0;
  }
  return row < matrix->rows && column < matrix->columns;
}

/** {@inheritdoc} */
double* matrix_get(const struct matrix *matrix, int row, int column) {
  if (!has_position(matrix, row, column)) {
    return NULL;
  }
  int index = (row * matrix->columns) + column;
  return &matrix->items[index];
}

/** {@inheritdoc} */
double* matrix_set(struct matrix *matrix, int row, int column, double value) {
  if (!has_position(matrix, row, column)) {
    return NULL;
  }
  int index = (row * matrix->columns) + column;
  matrix->items[index] = value;
  return &matrix->items[index];
}
