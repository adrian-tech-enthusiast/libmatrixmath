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
 * @file matrix.c
 * @brief Create, fill, copy and free matrices.
 */

#include <stddef.h>
#include <allocator.h>
#include <num.h>
#include "../include/matrixmath.h"
#include "values.h"
#include "matrix_layout.h"

/** {@inheritdoc} */
struct matrix* matrix_create(int rows, int columns) {
  if (!matrix_internal_size_is_allowed(rows, columns)) {
    return NULL;
  }
  struct matrix *matrix = allocator_allocate(1, sizeof(*matrix));
  if (matrix == NULL) {
    return NULL;
  }
  matrix->rows = rows;
  matrix->columns = columns;
  size_t value_count = matrix_internal_value_count(matrix);
  matrix->items = allocator_allocate_zeroed(value_count, sizeof(double));
  if (matrix->items == NULL) {
    matrix_destroy(matrix);
    return NULL;
  }
  return matrix;
}

/** {@inheritdoc} */
struct matrix* matrix_from_array(const double *array, int rows, int columns) {
  if (array == NULL) {
    return NULL;
  }
  struct matrix *matrix = matrix_create(rows, columns);
  if (matrix == NULL) {
    return NULL;
  }
  size_t value_count = matrix_internal_value_count(matrix);
  num_copy(array, matrix->items, value_count);
  return matrix;
}

/** {@inheritdoc} */
int matrix_fill(struct matrix *matrix, double value) {
  if (!matrix_internal_has_values(matrix)) {
    return 1;
  }
  size_t value_count = matrix_internal_value_count(matrix);
  num_fill(value, matrix->items, value_count);
  return 0;
}

/** {@inheritdoc} */
int matrix_fill_from_array(struct matrix *matrix, const double *array, int rows, int columns) {
  if (!matrix_internal_has_values(matrix) || array == NULL) {
    return 1;
  }
  if (rows != matrix->rows || columns != matrix->columns) {
    return 1;
  }
  size_t value_count = matrix_internal_value_count(matrix);
  if (!matrixmath_internal_values_can_replace(array, matrix->items, value_count)) {
    return 1;
  }
  num_copy(array, matrix->items, value_count);
  return 0;
}

/** {@inheritdoc} */
int matrix_copy(const struct matrix *source, struct matrix *dest) {
  if (!matrix_internal_can_take_result(dest, source)) {
    return 1;
  }
  size_t value_count = matrix_internal_value_count(source);
  num_copy(source->items, dest->items, value_count);
  return 0;
}

/** {@inheritdoc} */
void matrix_destroy(struct matrix *matrix) {
  if (matrix == NULL) {
    return;
  }

  // The values are missing when their allocation failed; freeing NULL is fine.
  allocator_free(matrix->items);
  allocator_free(matrix);
}
