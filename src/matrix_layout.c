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
size_t matrix_internal_count_values(const struct matrix *matrix) {
  return matrix->row_count * matrix->column_count;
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
  size_t count = matrix_internal_count_values(results);
  return matrixmath_internal_can_replace(operand->items, results->items, count);
}

/** {@inheritdoc} */
double* matrix_get(const struct matrix *matrix, size_t row, size_t column) {
  if (!matrix_has_values(matrix) || row >= matrix->row_count || column >= matrix->column_count) {
    return NULL;
  }
  size_t index = (row * matrix->column_count) + column;
  return &matrix->items[index];
}

/** {@inheritdoc} */
double* matrix_set(struct matrix *matrix, size_t row, size_t column, double value) {
  if (matrix_get(matrix, row, column) == NULL) {
    return NULL;
  }
  size_t index = (row * matrix->column_count) + column;
  matrix->items[index] = value;
  return &matrix->items[index];
}
