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
 * @file empty_object_unit_tests.c
 * @brief The tests with a vector and a matrix that have no values, or have too many.
 */

#include <math.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <test.h>
#include "../include/matrixmath.h"
#include "empty_object_unit_tests.h"
#include "test_checks.h"

/**
 * A question to vector_has_values() or matrix_has_values(), with its answer.
 */
struct question {

  /**
   * What was asked about.
   *
   * @var const char *name.
   */
  const char *name;

  /**
   * What the function answered.
   *
   * @var bool answer.
   */
  bool answer;

  /**
   * What it should answer: 1 for yes, 0 for no.
   *
   * @var bool expected.
   */
  bool expected;
};

/**
 * Give back a value as it is; the callback for vector_change_each().
 *
 * @param double value
 *   The value.
 * @param void *context
 *   Not used.
 *
 * @return double
 *   The same value.
 */
static double keep_value(double value, void *context) {
  (void)context;
  return value;
}

/**
 * Check the functions for vectors that return a status.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_vector_statuses(void) {
  struct vector empty = {.count = 0};
  struct vector dest = {.count = 0};
  double product = EARLIER_VALUE;
  double value = EARLIER_VALUE;
  const struct refused_call calls[] = {
    {"vector_read() without values", vector_read(&empty, 0, &value)},
    {"vector_set() without values", vector_set(&empty, 0, 1.0)},
    {"vector_fill() without values", vector_fill(&empty, 1.0)},
    {"vector_copy_into() without values", vector_copy_into(&empty, &dest)},
    {"vector_copy_array_into() without values", vector_copy_array_into(&product, &empty, 0)},
    {"vector_join_into() without values", vector_join_into(&empty, &empty, &dest)},
    {"vector_change_each() without values", vector_change_each(&empty, keep_value, NULL)},
    {"vector_dot_product() without values", vector_dot_product(&empty, &dest, &product)},
    {"vector_add_into() without values", vector_add_into(&empty, &empty, &dest)},
    {"vector_subtract_into() without values", vector_subtract_into(&empty, &empty, &dest)},
    {"vector_multiply_values_into() without values", vector_multiply_values_into(&empty, &empty, &dest)},
    {"vector_scale_into() without values", vector_scale_into(&empty, 2.0, &dest)},
  };
  size_t failure_count = check_refused_calls(calls, sizeof(calls) / sizeof(calls[0]));
  bool is_nan = isnan(product);
  failure_count += unit_test_report("the number after a refused dot product", "is NaN", is_nan);
  return failure_count;
}

/**
 * Check the functions for vectors that return an object or a place. A vector
 * without values can't be joined to another one either.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_vector_results(void) {
  struct vector empty = {.count = 0};
  double value = 1.0;
  const struct vector one = {.items = &value, .count = 1};
  const struct refused_result results[] = {
    {"vector_create_sum() without values", vector_create_sum(&empty, &empty)},
    {"vector_create_difference() without values", vector_create_difference(&empty, &empty)},
    {"vector_create_value_products() without values", vector_create_value_products(&empty, &empty)},
    {"vector_create_scaled() without values", vector_create_scaled(&empty, 2.0)},
    {"vector_create_copy() without values", vector_create_copy(&empty)},
    {"vector_create_joined() with an empty first vector", vector_create_joined(&empty, &one)},
    {"vector_create_joined() with an empty second vector", vector_create_joined(&one, &empty)},
  };
  return check_refused_results(results, sizeof(results) / sizeof(results[0]));
}

/**
 * Check the functions for matrices that return a status. A matrix needs a row
 * and a column.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_matrix_statuses(void) {
  struct matrix empty = {.row_count = 0};
  struct matrix dest = {.row_count = 0};
  struct matrix without_columns = {.row_count = 2};
  struct matrix without_rows = {.column_count = 2};
  const struct vector b = {.count = 0};
  struct vector solution = {.count = 0};
  double value = 1.0;
  const struct refused_call calls[] = {
    {"matrix_read() without values", matrix_read(&empty, 0, 0, &value)},
    {"matrix_set() without values", matrix_set(&empty, 0, 0, 1.0)},
    {"matrix_fill() without values", matrix_fill(&empty, 1.0)},
    {"matrix_fill() with rows and no columns", matrix_fill(&without_columns, 1.0)},
    {"matrix_fill() with columns and no rows", matrix_fill(&without_rows, 1.0)},
    {"matrix_copy_array_into() without values", matrix_copy_array_into(&value, &empty, 0, 0)},
    {"matrix_copy_into() without values", matrix_copy_into(&empty, &dest)},
    {"matrix_add_into() without values", matrix_add_into(&empty, &empty, &dest)},
    {"matrix_subtract_into() without values", matrix_subtract_into(&empty, &empty, &dest)},
    {"matrix_multiply_into() without values", matrix_multiply_into(&empty, &empty, &dest)},
    {"matrix_scale_into() without values", matrix_scale_into(&empty, 2.0, &dest)},
    {"matrix_multiply_vector_into() without values", matrix_multiply_vector_into(&empty, &b, &solution)},
    {"matrix_transpose_into() without values", matrix_transpose_into(&empty, &dest)},
    {"matrix_cholesky_into() without values", matrix_cholesky_into(&empty, &dest)},
    {"matrix_cholesky_solve_into() without values", matrix_cholesky_solve_into(&empty, &b, &solution)},
  };
  return check_refused_calls(calls, sizeof(calls) / sizeof(calls[0]));
}

/**
 * Check the functions for matrices that return an object or a place.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_matrix_results(void) {
  struct matrix empty = {.row_count = 0};
  const struct vector no_values = {.count = 0};
  const struct refused_result results[] = {
    {"matrix_create_sum() without values", matrix_create_sum(&empty, &empty)},
    {"matrix_create_difference() without values", matrix_create_difference(&empty, &empty)},
    {"matrix_create_product() without values", matrix_create_product(&empty, &empty)},
    {"matrix_create_scaled() without values", matrix_create_scaled(&empty, 2.0)},
    {"vector_create_matrix_product() without values", vector_create_matrix_product(&empty, &no_values)},
    {"matrix_create_transposed() without values", matrix_create_transposed(&empty)},
    {"matrix_view_row() without values", matrix_view_row(&empty, 0)},
    {"matrix_get_row() without values", matrix_get_row(&empty, 0)},
  };
  return check_refused_results(results, sizeof(results) / sizeof(results[0]));
}

/**
 * Check that one value is enough: a vector with one value, and a matrix with
 * one row and one column, are filled.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_single_values(void) {
  double vector_value = 0.0;
  double matrix_value = 0.0;
  struct vector vector = {.items = &vector_value, .count = 1};
  struct matrix matrix = {.items = &matrix_value, .row_count = 1, .column_count = 1};
  enum matrix_status vector_status = vector_fill(&vector, 2.5);
  enum matrix_status matrix_status = matrix_fill(&matrix, 3.5);
  size_t failure_count = unit_test_report("a vector with one value", "is filled", vector_status == MATRIX_OK && vector_value == 2.5);
  failure_count += unit_test_report("a matrix with one value", "is filled", matrix_status == MATRIX_OK && matrix_value == 3.5);
  return failure_count;
}

/**
 * Check objects that have a size, and whose array was forgotten, and one with an
 * array and no size.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_missing_arrays(void) {
  struct vector vector = {.count = 3};
  struct matrix matrix = {.row_count = 2, .column_count = 3};
  double values[] = {1.0, 2.0, 3.0, 4.0, 5.0, 6.0};
  const struct vector three = {.items = values, .count = 3};
  const struct matrix wide = {.items = values, .row_count = 2, .column_count = 3};
  struct vector empty = {.items = values, .count = 0};
  struct vector pair = {.items = values, .count = 2};
  double value = EARLIER_VALUE;
  const struct matrix factor = {.row_count = 2, .column_count = 2};
  const struct refused_call calls[] = {
    {"vector_read() without an array", vector_read(&vector, 0, &value)},
    {"vector_set() without an array", vector_set(&vector, 0, 1.0)},
    {"matrix_read() without an array", matrix_read(&matrix, 0, 0, &value)},
    {"matrix_set() without an array", matrix_set(&matrix, 0, 0, 1.0)},
    {"vector_fill() with an array and a count of 0", vector_fill(&empty, 1.0)},
    {"vector_fill() without an array", vector_fill(&vector, 1.0)},
    {"vector_copy_into() without an array to write", vector_copy_into(&three, &vector)},
    {"vector_copy_into() without an array to read", vector_copy_into(&vector, &vector)},
    {"matrix_fill() without an array", matrix_fill(&matrix, 1.0)},
    {"matrix_copy_into() without an array to write", matrix_copy_into(&wide, &matrix)},
    {"matrix_copy_into() without an array to read", matrix_copy_into(&matrix, &matrix)},
    {"matrix_cholesky_solve_into() without the array of the factor", matrix_cholesky_solve_into(&factor, &pair, &pair)},
  };
  const struct refused_result results[] = {
    {"vector_create_copy() without an array", vector_create_copy(&vector)},
    {"matrix_create_copy() without an array", matrix_create_copy(&matrix)},
    {"matrix_view_row() without an array", matrix_view_row(&matrix, 0)},
    {"matrix_get_row() without an array", matrix_get_row(&matrix, 0)},
    {"matrix_create_transposed() without an array", matrix_create_transposed(&matrix)},
  };
  size_t failure_count = check_refused_calls(calls, sizeof(calls) / sizeof(calls[0]));
  failure_count += check_refused_results(results, sizeof(results) / sizeof(results[0]));
  return failure_count;
}

/**
 * Check what vector_has_values() and matrix_has_values() answered.
 *
 * @param const struct question *questions
 *   The questions.
 * @param size_t count
 *   Their number.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_questions(const struct question *questions, size_t count) {
  size_t failure_count = 0;
  for (size_t i = 0; i < count; i++) {
    const char *expectation = questions[i].expected ? "has values" : "has no values";
    failure_count += unit_test_report(questions[i].name, expectation, questions[i].answer == questions[i].expected);
  }
  return failure_count;
}

/**
 * Check what vector_has_values() answers.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_vector_questions(void) {
  double value = 1.0;
  const struct vector one = {.items = &value, .count = 1};
  const struct vector only_zeros = {.count = 0};
  const struct vector without_array = {.count = 1};
  const struct vector without_count = {.items = &value, .count = 0};
  const struct vector too_large = {.items = &value, .count = SIZE_MAX / sizeof(double) + 1};
  const struct question questions[] = {
    {"a vector with one value", vector_has_values(&one), true},
    {"NULL in place of a vector", vector_has_values(NULL), false},
    {"a vector that was only set to 0", vector_has_values(&only_zeros), false},
    {"a vector without its array", vector_has_values(&without_array), false},
    {"a vector with an array and a count of 0", vector_has_values(&without_count), false},
    {"a vector with more bytes than a size_t can count", vector_has_values(&too_large), false},
  };
  return check_questions(questions, sizeof(questions) / sizeof(questions[0]));
}

/**
 * Check what matrix_has_values() answers. The array has one value, because no
 * value is read here.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_matrix_questions(void) {
  double value = 1.0;
  const struct matrix one = {.items = &value, .row_count = 1, .column_count = 1};
  const struct matrix largest = {.items = &value, .row_count = 1, .column_count = SIZE_MAX / sizeof(double)};
  const struct matrix only_zeros = {.row_count = 0};
  const struct matrix without_array = {.row_count = 9, .column_count = 2};
  const struct matrix without_rows = {.items = &value, .row_count = 0, .column_count = 1};
  const struct matrix without_columns = {.items = &value, .row_count = 1, .column_count = 0};
  const struct matrix too_large = {.items = &value, .row_count = 2, .column_count = SIZE_MAX / sizeof(double)};
  const struct question questions[] = {
    {"a matrix with one value", matrix_has_values(&one), true},
    {"a matrix with as many values as memory can have", matrix_has_values(&largest), true},
    {"NULL in place of a matrix", matrix_has_values(NULL), false},
    {"a matrix that was only set to 0", matrix_has_values(&only_zeros), false},
    {"a matrix without its array", matrix_has_values(&without_array), false},
    {"a matrix without rows", matrix_has_values(&without_rows), false},
    {"a matrix without columns", matrix_has_values(&without_columns), false},
    {"a matrix with more bytes than a size_t can count", matrix_has_values(&too_large), false},
  };
  return check_questions(questions, sizeof(questions) / sizeof(questions[0]));
}

/**
 * Fill a matrix that has more values or bytes than a size_t can count, and ask for its first value.
 * The array has one value: a size that is allowed isn't filled here.
 *
 * @param size_t row_count
 *   The number of rows.
 * @param size_t column_count
 *   The number of columns.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_too_large_size(size_t row_count, size_t column_count) {
  double value = 0.0;
  struct matrix matrix = {.items = &value, .row_count = row_count, .column_count = column_count};
  const double *place = matrix_view_row(&matrix, 0);
  char name[NAME_SIZE];
  (void)snprintf(name, sizeof(name), "a matrix of %zu x %zu", row_count, column_count); // The room is enough for two numbers.
  size_t failure_count = unit_test_report(name, "has no first value", place == NULL);
  enum matrix_status status = matrix_fill(&matrix, 7.0);
  failure_count += unit_test_report(name, "isn't filled", status == MATRIX_BAD_ARGUMENT && value == 0.0);
  return failure_count;
}

/**
 * Check the sizes around the largest one. The number of values of the first goes round to 0, of the
 * second to 2, and its bytes of the third to 8.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_large_sizes(void) {
  size_t most_values = SIZE_MAX / sizeof(double);
  size_t failure_count = check_too_large_size(SIZE_MAX / 2 + 1, 2);
  failure_count += check_too_large_size(2, SIZE_MAX / 2 + 2);
  failure_count += check_too_large_size(most_values + 2, 1);
  failure_count += check_too_large_size(1, most_values + 1);
  failure_count += check_too_large_size(SIZE_MAX, SIZE_MAX);
  double value = 5.0;
  struct matrix high = {.items = &value, .row_count = most_values, .column_count = 1};
  struct matrix wide = {.items = &value, .row_count = 1, .column_count = most_values};
  const double *high_place = matrix_view_row(&high, 0);
  const double *wide_place = matrix_view_row(&wide, 0);
  failure_count += unit_test_report("a matrix with one column and as many rows as memory can have", "has a first value", high_place == &value);
  failure_count += unit_test_report("a matrix with one row and as many columns as memory can have", "has a first value", wide_place == &value);
  return failure_count;
}

/** {@inheritdoc} */
size_t run_empty_object_unit_tests(void) {
  size_t failure_count = check_vector_statuses();
  failure_count += check_vector_results();
  failure_count += check_matrix_statuses();
  failure_count += check_matrix_results();
  failure_count += check_single_values();
  failure_count += check_missing_arrays();
  failure_count += check_vector_questions();
  failure_count += check_matrix_questions();
  failure_count += check_large_sizes();
  return failure_count;
}
