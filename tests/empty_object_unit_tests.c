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
 * Give back a value as it is; the callback for vector_walk().
 *
 * @param double value
 *   The value.
 *
 * @return double
 *   The same value.
 */
static double keep_value(double value) {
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
  const struct refused_call calls[] = {
    {"vector_fill() without values", vector_fill(&empty, 1.0)},
    {"vector_copy() without values", vector_copy(&empty, &dest)},
    {"vector_walk() without values", vector_walk(&empty, keep_value)},
    {"vector_dot_product() without values", vector_dot_product(&empty, &dest, &product)},
    {"vector_add_dest() without values", vector_add_dest(&empty, &empty, &dest)},
    {"vector_sub_dest() without values", vector_sub_dest(&empty, &empty, &dest)},
    {"vector_hadamard_product_dest() without values", vector_hadamard_product_dest(&empty, &empty, &dest)},
    {"vector_scalar_mul_dest() without values", vector_scalar_mul_dest(&empty, 2.0, &dest)},
    {"vector_scalar_sub_dest() without values", vector_scalar_sub_dest(&empty, 2.0, &dest)},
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
    {"vector_add() without values", vector_add(&empty, &empty)},
    {"vector_sub() without values", vector_sub(&empty, &empty)},
    {"vector_hadamard_product() without values", vector_hadamard_product(&empty, &empty)},
    {"vector_scalar_mul() without values", vector_scalar_mul(&empty, 2.0)},
    {"vector_scalar_sub() without values", vector_scalar_sub(&empty, 2.0)},
    {"vector_clone() without values", vector_clone(&empty)},
    {"vector_concatenate() with an empty first vector", vector_concatenate(&empty, &one)},
    {"vector_concatenate() with an empty second vector", vector_concatenate(&one, &empty)},
    {"vector_get() without values", vector_get(&empty, 0)},
    {"vector_set() without values", vector_set(&empty, 0, 1.0)},
    {"vector_to_matrix() without values", vector_to_matrix(&empty)},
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
    {"matrix_fill() without values", matrix_fill(&empty, 1.0)},
    {"matrix_fill() with rows and no columns", matrix_fill(&without_columns, 1.0)},
    {"matrix_fill() with columns and no rows", matrix_fill(&without_rows, 1.0)},
    {"matrix_fill_from_array() without values", matrix_fill_from_array(&empty, &value, 0, 0)},
    {"matrix_copy() without values", matrix_copy(&empty, &dest)},
    {"matrix_add_dest() without values", matrix_add_dest(&empty, &empty, &dest)},
    {"matrix_sub_dest() without values", matrix_sub_dest(&empty, &empty, &dest)},
    {"matrix_mul_dest() without values", matrix_mul_dest(&empty, &empty, &dest)},
    {"matrix_scalar_mul_dest() without values", matrix_scalar_mul_dest(&empty, 2.0, &dest)},
    {"matrix_mul_vector_dest() without values", matrix_mul_vector_dest(&empty, &b, &solution)},
    {"matrix_transpose_dest() without values", matrix_transpose_dest(&empty, &dest)},
    {"matrix_cholesky_dest() without values", matrix_cholesky_dest(&empty, &dest)},
    {"matrix_cholesky_solve_dest() without values", matrix_cholesky_solve_dest(&empty, &b, &solution)},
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
    {"matrix_add() without values", matrix_add(&empty, &empty)},
    {"matrix_sub() without values", matrix_sub(&empty, &empty)},
    {"matrix_mul() without values", matrix_mul(&empty, &empty)},
    {"matrix_scalar_mul() without values", matrix_scalar_mul(&empty, 2.0)},
    {"matrix_mul_vector() without values", matrix_mul_vector(&empty, &no_values)},
    {"matrix_transpose() without values", matrix_transpose(&empty)},
    {"matrix_to_vector() without values", matrix_to_vector(&empty)},
    {"matrix_get() without values", matrix_get(&empty, 0, 0)},
    {"matrix_set() without values", matrix_set(&empty, 0, 0, 1.0)},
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
  const struct matrix factor = {.row_count = 2, .column_count = 2};
  const struct refused_call calls[] = {
    {"vector_fill() with an array and a count of 0", vector_fill(&empty, 1.0)},
    {"vector_fill() without an array", vector_fill(&vector, 1.0)},
    {"vector_copy() without an array to write", vector_copy(&three, &vector)},
    {"vector_copy() without an array to read", vector_copy(&vector, &vector)},
    {"matrix_fill() without an array", matrix_fill(&matrix, 1.0)},
    {"matrix_copy() without an array to write", matrix_copy(&wide, &matrix)},
    {"matrix_copy() without an array to read", matrix_copy(&matrix, &matrix)},
    {"matrix_cholesky_solve_dest() without the array of the factor", matrix_cholesky_solve_dest(&factor, &pair, &pair)},
  };
  const struct refused_result results[] = {
    {"vector_get() without an array", vector_get(&vector, 0)},
    {"vector_set() without an array", vector_set(&vector, 0, 1.0)},
    {"vector_clone() without an array", vector_clone(&vector)},
    {"matrix_get() without an array", matrix_get(&matrix, 0, 0)},
    {"matrix_set() without an array", matrix_set(&matrix, 0, 0, 1.0)},
    {"matrix_transpose() without an array", matrix_transpose(&matrix)},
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
  const double *place = matrix_get(&matrix, 0, 0);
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
  const double *high_place = matrix_get(&high, 0, 0);
  const double *wide_place = matrix_get(&wide, 0, 0);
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
