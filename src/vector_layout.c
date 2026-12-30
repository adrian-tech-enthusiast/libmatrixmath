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
 * @brief The size of a vector, and its values one by one.
 *
 * vector_get() and vector_set() stand here, and not beside vector_fill(): a program calls them for
 * each value, and the compiler can place the question about the size in them only when both are in
 * one file. On one machine, a call took about 12 cycles so, and 18 with the question in a file of
 * its own.
 */

#include <stddef.h>
#include "values.h"
#include "vector_layout.h"

/** {@inheritdoc} */
int vector_internal_has_values(const struct vector *vector) {
  return vector != NULL && vector->items != NULL && vector->count > 0;
}

/** {@inheritdoc} */
int vector_internal_has_same_size(const struct vector *a, const struct vector *b) {
  return vector_internal_has_values(a) && vector_internal_has_values(b) && a->count == b->count;
}

/** {@inheritdoc} */
int vector_internal_can_take_result(const struct vector *dest, const struct vector *operand) {
  if (!vector_internal_has_same_size(dest, operand)) {
    return 0;
  }
  return matrixmath_internal_values_can_replace(operand->items, dest->items, (size_t)dest->count);
}

/**
 * Tell whether a vector is there and has a position.
 *
 * @param const struct vector *vector
 *   The vector, or NULL.
 * @param int index
 *   The position.
 *
 * @return int
 *   1 when it has, otherwise 0.
 */
static int has_position(const struct vector *vector, int index) {
  return vector_internal_has_values(vector) && index >= 0 && index < vector->count;
}

/** {@inheritdoc} */
double* vector_get(const struct vector *vector, int index) {
  if (!has_position(vector, index)) {
    return NULL;
  }
  return &vector->items[index];
}

/** {@inheritdoc} */
double* vector_set(struct vector *vector, int index, double value) {
  if (!has_position(vector, index)) {
    return NULL;
  }
  vector->items[index] = value;
  return &vector->items[index];
}
