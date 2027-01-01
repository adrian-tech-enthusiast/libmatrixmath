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
#include <allocator_size.h>
#include <num.h>
#include "../include/matrixmath.h"
#include "values.h"
#include "matrix_layout.h"

/** {@inheritdoc} */
struct matrix* matrix_create(size_t row_count, size_t column_count) {
  size_t count = allocator_size_multiply(row_count, column_count);
  if (!matrixmath_internal_can_hold(count)) {
    return NULL;
  }
  struct matrix *matrix = allocator_allocate(1, sizeof(*matrix));
  if (matrix == NULL) {
    return NULL;
  }
  matrix->row_count = row_count;
  matrix->column_count = column_count;
  matrix->items = allocator_allocate_zeroed(count, sizeof(double));
  if (matrix->items == NULL) {
    matrix_destroy(&matrix);
  }
  return matrix;
}

/** {@inheritdoc} */
struct matrix* matrix_create_from_array(const double *values, size_t row_count, size_t column_count) {
  if (values == NULL) {
    return NULL;
  }
  struct matrix *matrix = matrix_create(row_count, column_count);
  if (matrix != NULL) {
    size_t count = matrix_internal_count_values(matrix);
    num_copy(values, matrix->items, count);
  }
  return matrix;
}

/** {@inheritdoc} */
enum matrix_status matrix_fill(struct matrix *matrix, double value) {
  if (!matrix_has_values(matrix)) {
    return MATRIX_BAD_ARGUMENT;
  }
  size_t count = matrix_internal_count_values(matrix);
  num_fill(value, matrix->items, count);
  return MATRIX_OK;
}

/** {@inheritdoc} */
enum matrix_status matrix_copy_array_into(const double *values, struct matrix *copy_out, size_t row_count, size_t column_count) {
  if (!matrix_has_values(copy_out) || values == NULL) {
    return MATRIX_BAD_ARGUMENT;
  }
  if (row_count != copy_out->row_count || column_count != copy_out->column_count) {
    return MATRIX_BAD_ARGUMENT;
  }
  size_t count = matrix_internal_count_values(copy_out);
  if (!matrixmath_internal_can_replace(values, copy_out->items, count)) {
    return MATRIX_BAD_ARGUMENT;
  }
  num_copy(values, copy_out->items, count);
  return MATRIX_OK;
}

/** {@inheritdoc} */
enum matrix_status matrix_copy_into(const struct matrix *source, struct matrix *copy_out) {
  if (!matrix_internal_can_take_results(copy_out, source)) {
    return MATRIX_BAD_ARGUMENT;
  }
  size_t count = matrix_internal_count_values(source);
  num_copy(source->items, copy_out->items, count);
  return MATRIX_OK;
}

/** {@inheritdoc} */
struct matrix* matrix_create_copy(const struct matrix *source) {
  if (!matrix_has_values(source)) {
    return NULL;
  }
  return matrix_create_from_array(source->items, source->row_count, source->column_count);
}

/** {@inheritdoc} */
void matrix_destroy(struct matrix **matrix) {
  if (matrix == NULL || *matrix == NULL) {
    return;
  }

  // The values are missing when their allocation failed; freeing NULL is fine.
  allocator_free((*matrix)->items);
  allocator_free(*matrix);
  *matrix = NULL;
}
