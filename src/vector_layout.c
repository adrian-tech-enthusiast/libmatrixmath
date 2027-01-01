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
 * @file vector_layout.c
 * @brief The size of a vector and the place of each value.
 */

#include <math.h>
#include <stdbool.h>
#include <stddef.h>
#include <allocator_overlap.h>
#include "values.h"
#include "vector_layout.h"

/** {@inheritdoc} */
bool vector_has_values(const struct vector *vector) {
  return vector != NULL && vector->items != NULL && matrixmath_internal_can_hold(vector->count);
}

/** {@inheritdoc} */
bool vector_internal_has_same_size(const struct vector *first, const struct vector *second) {
  return vector_has_values(first) && vector_has_values(second) && first->count == second->count;
}

/** {@inheritdoc} */
bool vector_internal_can_take_results(const struct vector *results, const struct vector *operand) {
  return vector_internal_has_same_size(results, operand) && matrixmath_internal_can_replace(operand->items, results->items, results->count);
}

/** {@inheritdoc} */
bool vector_internal_can_take_both(const struct vector *first, const struct vector *second, const struct vector *joined) {
  if (!vector_has_values(first) || !vector_has_values(second) || !vector_has_values(joined)) {
    return false;
  }

  // The sum always fits: a count of values has at most an eighth of the largest size_t.
  if (joined->count != first->count + second->count) {
    return false;
  }
  const struct allocator_block blocks[] = {
    allocator_read_doubles(first->items, first->count),
    allocator_read_doubles(second->items, second->count),
    allocator_written_doubles(joined->items, joined->count),
  };
  return allocator_are_apart(blocks, sizeof(blocks) / sizeof(blocks[0]));
}

/** {@inheritdoc} */
enum matrix_status vector_read(const struct vector *vector, size_t index, double *value_out) {
  if (value_out == NULL) {
    return MATRIX_BAD_ARGUMENT;
  }
  if (!vector_has_values(vector) || index >= vector->count) {
    *value_out = NAN;
    return MATRIX_BAD_ARGUMENT;
  }
  *value_out = vector->items[index];
  return MATRIX_OK;
}

/** {@inheritdoc} */
enum matrix_status vector_set(struct vector *vector, size_t index, double value) {
  if (!vector_has_values(vector) || index >= vector->count) {
    return MATRIX_BAD_ARGUMENT;
  }
  vector->items[index] = value;
  return MATRIX_OK;
}
