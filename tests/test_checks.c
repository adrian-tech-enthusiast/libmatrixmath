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

#include <stddef.h>
#include <stdbool.h>
#include <test.h>
#include "test_checks.h"

/** {@inheritdoc} */
struct vector make_vector(double *values, size_t count) {
  return (struct vector){.items = values, .count = count};
}

/** {@inheritdoc} */
struct matrix make_matrix(double *values, size_t row_count, size_t column_count) {
  return (struct matrix){.items = values, .row_count = row_count, .column_count = column_count};
}

/** {@inheritdoc} */
size_t check_vector_values(const char *name, const struct vector *vector, const double *expected, size_t count) {
  if (vector == NULL || vector->count != count) {
    return unit_test_report(name, "gives a vector with the expected number of values", false);
  }
  return unit_test_array(name, vector->items, expected, count);
}

/** {@inheritdoc} */
size_t check_matrix_values(const char *name, const struct matrix *matrix, const struct matrix *expected) {
  if (matrix == NULL || matrix->row_count != expected->row_count || matrix->column_count != expected->column_count) {
    return unit_test_report(name, "gives a matrix with the expected rows and columns", false);
  }
  size_t value_count = expected->row_count * expected->column_count;
  return unit_test_array(name, matrix->items, expected->items, value_count);
}

/** {@inheritdoc} */
size_t check_refused_calls(const struct refused_call *calls, size_t count) {
  size_t failure_count = 0;
  for (size_t i = 0; i < count; i++) {
    failure_count += unit_test_report(calls[i].name, "is refused", calls[i].status == MATRIX_BAD_ARGUMENT);
  }
  return failure_count;
}

/** {@inheritdoc} */
size_t check_refused_results(const struct refused_result *results, size_t count) {
  size_t failure_count = 0;
  for (size_t i = 0; i < count; i++) {
    failure_count += unit_test_report(results[i].name, "gives NULL", results[i].result == NULL);
  }
  return failure_count;
}
