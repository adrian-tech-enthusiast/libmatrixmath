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
 * @file random_fill.c
 * @brief Fill a vector or a matrix with random numbers from the caller's generator.
 *
 * Here is all that struct random_fill promises: which limits are refused, which
 * numbers of the generator, and how each number gets into the range.
 */

#include <math.h>
#include <stddef.h>
#include <num.h>
#include "../include/matrixmath.h"
#include "matrix_layout.h"
#include "vector_layout.h"

/**
 * Tell whether a fill has a generator and a range to fill.
 *
 * The difference of two finite numbers can be too large for a double, and a limit
 * that is infinite or NaN makes it infinite or NaN. So one look at it is enough.
 *
 * @param const struct random_fill *fill
 *   The fill, or NULL.
 *
 * @return int
 *   1 when the generator is there and maximum - minimum is a finite positive
 *   number, otherwise 0.
 */
static int random_fill_is_allowed(const struct random_fill *fill) {
  if (fill == NULL || fill->uniform == NULL) {
    return 0;
  }
  double range = fill->maximum - fill->minimum;
  return num_is_finite_positive(range);
}

/**
 * Move a number of the generator into the range of a fill.
 *
 * @param const struct random_fill *fill
 *   The fill.
 * @param double number
 *   The number: 0 or more, and less than 1.
 *
 * @return double
 *   The value: minimum or more, and less than maximum.
 */
static double scale_into_range(const struct random_fill *fill, double number) {
  double range = fill->maximum - fill->minimum;
  double value = fill->minimum + number * range;
  if (value < fill->maximum) {
    return value;
  }

  // The sum was rounded up to the limit.
  return nextafter(fill->maximum, fill->minimum);
}

/**
 * Fill an array with random numbers, from the first value to the last.
 *
 * @param double *values
 *   The values.
 * @param size_t count
 *   The number of values.
 * @param const struct random_fill *fill
 *   The fill, or NULL.
 *
 * @return int
 *   0, or 1 when the fill is refused, or when its generator gives a number outside of
 *   its range. The values before that one are new then.
 */
static int fill_values(double *values, size_t count, const struct random_fill *fill) {
  if (!random_fill_is_allowed(fill)) {
    return 1;
  }
  for (size_t i = 0; i < count; i++) {
    double number = fill->uniform(fill->state);
    if (!num_is_probability_below_one(number)) {
      return 1;
    }
    values[i] = scale_into_range(fill, number);
  }
  return 0;
}

/** {@inheritdoc} */
int vector_fill_random(struct vector *vector, const struct random_fill *fill) {
  if (!vector_internal_has_values(vector)) {
    return 1;
  }
  return fill_values(vector->items, (size_t)vector->count, fill);
}

/** {@inheritdoc} */
int matrix_fill_random(struct matrix *matrix, const struct random_fill *fill) {
  if (!matrix_internal_has_values(matrix)) {
    return 1;
  }
  size_t value_count = matrix_internal_value_count(matrix);
  return fill_values(matrix->items, value_count, fill);
}

/** {@inheritdoc} */
struct vector* vector_create_random(int count, const struct random_fill *fill) {
  struct vector *vector = vector_create(count);
  if (vector == NULL) {
    return NULL;
  }
  if (vector_fill_random(vector, fill) != 0) {
    vector_destroy(vector);
    return NULL;
  }
  return vector;
}

/** {@inheritdoc} */
struct matrix* matrix_create_random(int rows, int columns, const struct random_fill *fill) {
  struct matrix *matrix = matrix_create(rows, columns);
  if (matrix == NULL) {
    return NULL;
  }
  if (matrix_fill_random(matrix, fill) != 0) {
    matrix_destroy(matrix);
    return NULL;
  }
  return matrix;
}
