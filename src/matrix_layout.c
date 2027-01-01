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
 * @brief The size of a matrix and the place of each value.
 */

#include <math.h>
#include <stdbool.h>
#include <stddef.h>
#include <allocator_size.h>
#include "values.h"
#include "matrix_layout.h"

/** {@inheritdoc} */
bool matrix_has_values(const struct matrix *matrix) {
  if (matrix == NULL || matrix->items == NULL) {
    return false;
  }
  size_t count = allocator_size_multiply(matrix->row_count, matrix->column_count);
  return matrixmath_internal_can_hold(count);
}

/** {@inheritdoc} */
size_t matrix_count_values(const struct matrix *matrix) {
  return matrix_has_values(matrix) ? matrix->row_count * matrix->column_count : 0;
}

/** {@inheritdoc} */
bool matrix_internal_has_same_size(const struct matrix *first, const struct matrix *second) {
  if (!matrix_has_values(first) || !matrix_has_values(second)) {
    return false;
  }
  return first->row_count == second->row_count && first->column_count == second->column_count;
}

/** {@inheritdoc} */
bool matrix_internal_can_take_results(const struct matrix *results, const struct matrix *operand) {
  if (!matrix_internal_has_same_size(results, operand)) {
    return false;
  }
  size_t count = matrix_count_values(results);
  return matrixmath_internal_can_replace(operand->items, results->items, count);
}

/**
 * Tell whether a matrix has a place.
 *
 * @param const struct matrix *matrix
 *   The matrix, or NULL.
 * @param size_t row
 *   The row: 0 for the first one.
 * @param size_t column
 *   The column: 0 for the first one.
 *
 * @return bool
 *   True when it has values, and that row and that column.
 */
static bool has_place(const struct matrix *matrix, size_t row, size_t column) {
  return matrix_has_values(matrix) && row < matrix->row_count && column < matrix->column_count;
}

/** {@inheritdoc} */
enum matrix_status matrix_read(const struct matrix *matrix, size_t row, size_t column, double *value_out) {
  if (value_out == NULL) {
    return MATRIX_BAD_ARGUMENT;
  }
  if (!has_place(matrix, row, column)) {
    *value_out = NAN;
    return MATRIX_BAD_ARGUMENT;
  }
  size_t index = (row * matrix->column_count) + column;
  *value_out = matrix->items[index];
  return MATRIX_OK;
}

/** {@inheritdoc} */
enum matrix_status matrix_set(struct matrix *matrix, size_t row, size_t column, double value) {
  if (!has_place(matrix, row, column)) {
    return MATRIX_BAD_ARGUMENT;
  }
  size_t index = (row * matrix->column_count) + column;
  matrix->items[index] = value;
  return MATRIX_OK;
}

/** {@inheritdoc} */
const double* matrix_view_row(const struct matrix *matrix, size_t row) {
  if (!has_place(matrix, row, 0)) {
    return NULL;
  }
  return &matrix->items[row * matrix->column_count];
}

/** {@inheritdoc} */
double* matrix_get_row(struct matrix *matrix, size_t row) {
  if (!has_place(matrix, row, 0)) {
    return NULL;
  }
  return &matrix->items[row * matrix->column_count];
}
