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
 * @file test_checks.c
 * @brief What the unit tests share: objects from arrays, checks of whole objects, and lists of
 *   calls.
 */

#include <test.h>
#include "test_checks.h"

/** {@inheritdoc} */
struct vector make_vector(double *values, int count) {
  return (struct vector){.items = values, .count = count};
}

/** {@inheritdoc} */
struct matrix make_matrix(double *values, int rows, int columns) {
  return (struct matrix){.items = values, .rows = rows, .columns = columns};
}

/** {@inheritdoc} */
int check_vector_values(const char *name, const struct vector *vector, const double *expected, int count) {
  if (vector == NULL || vector->count != count) {
    return unit_test_report(name, 0, "gives a vector with the expected number of values");
  }
  return unit_test_array(name, vector->items, expected, (size_t)count, 0.0);
}

/** {@inheritdoc} */
int check_matrix_values(const char *name, const struct matrix *matrix, const struct matrix *expected) {
  if (matrix == NULL || matrix->rows != expected->rows || matrix->columns != expected->columns) {
    return unit_test_report(name, 0, "gives a matrix with the expected rows and columns");
  }
  size_t value_count = (size_t)expected->rows * (size_t)expected->columns;
  return unit_test_array(name, matrix->items, expected->items, value_count, 0.0);
}

/** {@inheritdoc} */
int check_refused_calls(const struct refused_call *calls, size_t count) {
  int failure_count = 0;
  for (size_t i = 0; i < count; i++) {
    failure_count += unit_test_report(calls[i].name, calls[i].status == 1, "is refused");
  }
  return failure_count;
}

/** {@inheritdoc} */
int check_refused_results(const struct refused_result *results, size_t count) {
  int failure_count = 0;
  for (size_t i = 0; i < count; i++) {
    failure_count += unit_test_report(results[i].name, results[i].result == NULL, "gives NULL");
  }
  return failure_count;
}
