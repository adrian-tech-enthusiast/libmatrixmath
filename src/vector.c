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
 * @file vector.c
 * @brief Create, fill, copy and free vectors.
 */

#include <stddef.h>
#include <allocator.h>
#include <num.h>
#include "../include/matrixmath.h"
#include "values.h"
#include "vector_layout.h"

/** {@inheritdoc} */
struct vector* vector_create(size_t count) {
  if (!matrixmath_internal_can_hold(count)) {
    return NULL;
  }
  struct vector *vector = allocator_allocate(1, sizeof(*vector));
  if (vector == NULL) {
    return NULL;
  }
  vector->count = count;
  vector->items = allocator_allocate_zeroed(count, sizeof(double));
  if (vector->items == NULL) {
    vector_destroy(&vector);
  }
  return vector;
}

/** {@inheritdoc} */
struct vector* vector_create_with_value(size_t count, double value) {
  struct vector *vector = vector_create(count);
  if (vector != NULL) {
    num_fill(value, vector->items, count);
  }
  return vector;
}

/** {@inheritdoc} */
struct vector* vector_create_from_array(const double *values, size_t count) {
  if (values == NULL) {
    return NULL;
  }
  struct vector *vector = vector_create(count);
  if (vector != NULL) {
    num_copy(values, vector->items, count);
  }
  return vector;
}

/** {@inheritdoc} */
enum matrix_status vector_fill(struct vector *vector, double value) {
  if (!vector_has_values(vector)) {
    return MATRIX_BAD_ARGUMENT;
  }
  num_fill(value, vector->items, vector->count);
  return MATRIX_OK;
}

/** {@inheritdoc} */
enum matrix_status vector_copy_into(const struct vector *source, struct vector *copy_out) {
  if (!vector_internal_can_take_results(copy_out, source)) {
    return MATRIX_BAD_ARGUMENT;
  }
  num_copy(source->items, copy_out->items, source->count);
  return MATRIX_OK;
}

/** {@inheritdoc} */
struct vector* vector_create_copy(const struct vector *source) {
  if (!vector_has_values(source)) {
    return NULL;
  }
  return vector_create_from_array(source->items, source->count);
}

/** {@inheritdoc} */
enum matrix_status vector_copy_array_into(const double *values, struct vector *copy_out, size_t count) {
  if (!vector_has_values(copy_out) || values == NULL || count != copy_out->count) {
    return MATRIX_BAD_ARGUMENT;
  }
  if (!matrixmath_internal_can_replace(values, copy_out->items, count)) {
    return MATRIX_BAD_ARGUMENT;
  }
  num_copy(values, copy_out->items, count);
  return MATRIX_OK;
}

/** {@inheritdoc} */
void vector_destroy(struct vector **vector) {
  if (vector == NULL || *vector == NULL) {
    return;
  }

  // The values are missing when their allocation failed; freeing NULL is fine.
  allocator_free((*vector)->items);
  allocator_free(*vector);
  *vector = NULL;
}
