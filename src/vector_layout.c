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

#include <stdbool.h>
#include <stddef.h>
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
double* vector_get(const struct vector *vector, size_t index) {
  if (!vector_has_values(vector) || index >= vector->count) {
    return NULL;
  }
  return &vector->items[index];
}

/** {@inheritdoc} */
double* vector_set(struct vector *vector, size_t index, double value) {
  if (vector_get(vector, index) == NULL) {
    return NULL;
  }
  vector->items[index] = value;
  return &vector->items[index];
}
