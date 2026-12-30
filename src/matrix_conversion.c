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
 * @file matrix_conversion.c
 * @brief Make a vector from a matrix, and a matrix from a vector.
 */

#include <stddef.h>
#include <num.h>
#include "../include/matrixmath.h"
#include "matrix_layout.h"
#include "vector_layout.h"

/** {@inheritdoc} */
struct vector* matrix_to_vector(const struct matrix *matrix) {
  if (!matrix_internal_has_values(matrix) || (matrix->rows > 1 && matrix->columns > 1)) {
    return NULL;
  }

  // One of the two is 1.
  int count = matrix->rows * matrix->columns;
  struct vector *vector = vector_create(count);
  if (vector == NULL) {
    return NULL;
  }
  num_copy(matrix->items, vector->items, (size_t)count);
  return vector;
}

/** {@inheritdoc} */
struct matrix* vector_to_matrix(const struct vector *vector) {
  if (!vector_internal_has_values(vector)) {
    return NULL;
  }
  return matrix_from_array(vector->items, vector->count, 1);
}
