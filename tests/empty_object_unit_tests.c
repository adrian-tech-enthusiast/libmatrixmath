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

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <test.h>
#include "../include/matrixmath.h"
#include "empty_object_unit_tests.h"
#include "stub_generator.h"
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
   * @var int answer.
   */
  int answer;

  /**
   * What it should answer: 1 for yes, 0 for no.
   *
   * @var int expected.
   */
  int expected;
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
 * @return int
 *   The number of failures.
 */
static int check_vector_statuses(void) {
  struct vector empty = {.count = 0};
  struct vector dest = {.count = 0};
  struct stub_generator_state state = {0};
  const struct random_fill fill = {.minimum = 0.0, .maximum = 1.0, .uniform = stub_uniform, .state = &state};
  double product = EARLIER_VALUE;
  const struct refused_call calls[] = {
    {"vector_fill() without values", vector_fill(&empty, 1.0)},
    {"vector_fill_random() without values", vector_fill_random(&empty, &fill)},
    {"vector_copy() without values", vector_copy(&empty, &dest)},
    {"vector_walk() without values", vector_walk(&empty, keep_value)},
    {"vector_dot_product() without values", vector_dot_product(&empty, &dest, &product)},
    {"vector_add_dest() without values", vector_add_dest(&empty, &empty, &dest)},
    {"vector_sub_dest() without values", vector_sub_dest(&empty, &empty, &dest)},
    {"vector_hadamard_product_dest() without values", vector_hadamard_product_dest(&empty, &empty, &dest)},
    {"vector_scalar_mul_dest() without values", vector_scalar_mul_dest(2.0, &empty, &dest)},
    {"vector_scalar_sub_dest() without values", vector_scalar_sub_dest(2.0, &empty, &dest)},
  };
  int failure_count = check_refused_calls(calls, sizeof(calls) / sizeof(calls[0]));
  failure_count += unit_test_value("the number after a refused dot product", product, EARLIER_VALUE, 0.0);
  return failure_count;
}

/**
 * Check the functions for vectors that return an object or a place. A vector
 * without values can't be joined to another one either.
 *
 * @return int
 *   The number of failures.
 */
static int check_vector_results(void) {
  struct vector empty = {.count = 0};
  double value = 1.0;
  const struct vector one = {.items = &value, .count = 1};
  const struct refused_result results[] = {
    {"vector_add() without values", vector_add(&empty, &empty)},
    {"vector_sub() without values", vector_sub(&empty, &empty)},
    {"vector_hadamard_product() without values", vector_hadamard_product(&empty, &empty)},
    {"vector_scalar_mul() without values", vector_scalar_mul(2.0, &empty)},
    {"vector_scalar_sub() without values", vector_scalar_sub(2.0, &empty)},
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
 * @return int
 *   The number of failures.
 */
static int check_matrix_statuses(void) {
  struct matrix empty = {.rows = 0};
  struct matrix dest = {.rows = 0};
  struct matrix without_columns = {.rows = 2};
  struct matrix without_rows = {.columns = 2};
  const struct vector b = {.count = 0};
  struct vector solution = {.count = 0};
  struct stub_generator_state state = {0};
  const struct random_fill fill = {.minimum = 0.0, .maximum = 1.0, .uniform = stub_uniform, .state = &state};
  double value = 1.0;
  const struct refused_call calls[] = {
    {"matrix_fill() without values", matrix_fill(&empty, 1.0)},
    {"matrix_fill() with rows and no columns", matrix_fill(&without_columns, 1.0)},
    {"matrix_fill() with columns and no rows", matrix_fill(&without_rows, 1.0)},
    {"matrix_fill_random() without values", matrix_fill_random(&empty, &fill)},
    {"matrix_fill_from_array() without values", matrix_fill_from_array(&empty, &value, 0, 0)},
    {"matrix_copy() without values", matrix_copy(&empty, &dest)},
    {"matrix_add_dest() without values", matrix_add_dest(&empty, &empty, &dest)},
    {"matrix_sub_dest() without values", matrix_sub_dest(&empty, &empty, &dest)},
    {"matrix_mul_dest() without values", matrix_mul_dest(&empty, &empty, &dest)},
    {"matrix_scalar_mul_dest() without values", matrix_scalar_mul_dest(2.0, &empty, &dest)},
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
 * @return int
 *   The number of failures.
 */
static int check_matrix_results(void) {
  struct matrix empty = {.rows = 0};
  const struct vector no_values = {.count = 0};
  const struct refused_result results[] = {
    {"matrix_add() without values", matrix_add(&empty, &empty)},
    {"matrix_sub() without values", matrix_sub(&empty, &empty)},
    {"matrix_mul() without values", matrix_mul(&empty, &empty)},
    {"matrix_scalar_mul() without values", matrix_scalar_mul(2.0, &empty)},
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
 * @return int
 *   The number of failures.
 */
static int check_single_values(void) {
  double vector_value = 0.0;
  double matrix_value = 0.0;
  struct vector vector = {.items = &vector_value, .count = 1};
  struct matrix matrix = {.items = &matrix_value, .rows = 1, .columns = 1};
  int vector_status = vector_fill(&vector, 2.5);
  int matrix_status = matrix_fill(&matrix, 3.5);
  int failure_count = unit_test_report("a vector with one value", vector_status == 0 && vector_value == 2.5, "is filled");
  failure_count += unit_test_report("a matrix with one value", matrix_status == 0 && matrix_value == 3.5, "is filled");
  return failure_count;
}

/**
 * Check objects that have a size, and whose array was forgotten, and one with an
 * array and no size.
 *
 * @return int
 *   The number of failures.
 */
static int check_missing_arrays(void) {
  struct vector vector = {.count = 3};
  struct matrix matrix = {.rows = 2, .columns = 3};
  double values[] = {1.0, 2.0, 3.0, 4.0, 5.0, 6.0};
  const struct vector three = {.items = values, .count = 3};
  const struct matrix wide = {.items = values, .rows = 2, .columns = 3};
  struct vector empty = {.items = values, .count = 0};
  struct vector pair = {.items = values, .count = 2};
  const struct matrix factor = {.rows = 2, .columns = 2};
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
  int failure_count = check_refused_calls(calls, sizeof(calls) / sizeof(calls[0]));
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
 * @return int
 *   The number of failures.
 */
static int check_questions(const struct question *questions, size_t count) {
  int failure_count = 0;
  for (size_t i = 0; i < count; i++) {
    const char *expectation = (questions[i].expected == 1) ? "has values" : "has no values";
    failure_count += unit_test_report(questions[i].name, questions[i].answer == questions[i].expected, expectation);
  }
  return failure_count;
}

/**
 * Check what vector_has_values() answers.
 *
 * @return int
 *   The number of failures.
 */
static int check_vector_questions(void) {
  double value = 1.0;
  const struct vector one = {.items = &value, .count = 1};
  const struct vector only_zeros = {.count = 0};
  const struct vector without_array = {.count = 1};
  const struct vector without_count = {.items = &value, .count = 0};
  const struct vector negative = {.items = &value, .count = -1};
  const struct question questions[] = {
    {"a vector with one value", vector_has_values(&one), 1},
    {"NULL in place of a vector", vector_has_values(NULL), 0},
    {"a vector that was only set to 0", vector_has_values(&only_zeros), 0},
    {"a vector without its array", vector_has_values(&without_array), 0},
    {"a vector with an array and a count of 0", vector_has_values(&without_count), 0},
    {"a vector with a count below 0", vector_has_values(&negative), 0},
  };
  return check_questions(questions, sizeof(questions) / sizeof(questions[0]));
}

/**
 * Check what matrix_has_values() answers. The array has one value, because no
 * value is read here.
 *
 * @return int
 *   The number of failures.
 */
static int check_matrix_questions(void) {
  double value = 1.0;
  const struct matrix one = {.items = &value, .rows = 1, .columns = 1};
  const struct matrix largest = {.items = &value, .rows = 1, .columns = INT_MAX};
  const struct matrix only_zeros = {.rows = 0};
  const struct matrix without_array = {.rows = 9, .columns = 2};
  const struct matrix without_rows = {.items = &value, .rows = 0, .columns = 1};
  const struct matrix without_columns = {.items = &value, .rows = 1, .columns = 0};
  const struct matrix negative = {.items = &value, .rows = -1, .columns = -1};
  const struct matrix too_large = {.items = &value, .rows = 2, .columns = INT_MAX};
  const struct question questions[] = {
    {"a matrix with one value", matrix_has_values(&one), 1},
    {"a matrix with INT_MAX values", matrix_has_values(&largest), 1},
    {"NULL in place of a matrix", matrix_has_values(NULL), 0},
    {"a matrix that was only set to 0", matrix_has_values(&only_zeros), 0},
    {"a matrix without its array", matrix_has_values(&without_array), 0},
    {"a matrix without rows", matrix_has_values(&without_rows), 0},
    {"a matrix without columns", matrix_has_values(&without_columns), 0},
    {"a matrix with -1 row and -1 column", matrix_has_values(&negative), 0},
    {"a matrix with more than INT_MAX values", matrix_has_values(&too_large), 0},
  };
  return check_questions(questions, sizeof(questions) / sizeof(questions[0]));
}

/**
 * Fill a matrix whose size an int can't count, and ask for its first value. The
 * array has one value: a size that is allowed isn't filled here.
 *
 * @param int rows
 *   The number of rows.
 * @param int columns
 *   The number of columns.
 *
 * @return int
 *   The number of failures.
 */
static int check_too_large_size(int rows, int columns) {
  double value = 0.0;
  struct matrix matrix = {.items = &value, .rows = rows, .columns = columns};
  const double *place = matrix_get(&matrix, 0, 0);
  char name[NAME_SIZE];
  (void)snprintf(name, sizeof(name), "a matrix of %d x %d", rows, columns); // The room is enough for two numbers.
  int failure_count = unit_test_report(name, place == NULL, "has no first value");
  int status = matrix_fill(&matrix, 7.0);
  failure_count += unit_test_report(name, status == 1 && value == 0.0, "isn't filled");
  return failure_count;
}

/**
 * Check the sizes around the largest one. The products of the first three go round
 * to 0, to a number below 0, and to 1 when only 32 bits of them are kept.
 *
 * @return int
 *   The number of failures.
 */
static int check_large_sizes(void) {
  int failure_count = check_too_large_size(65536, 65536);
  failure_count += check_too_large_size(65536, 32768);
  failure_count += check_too_large_size(641, 6700417);
  failure_count += check_too_large_size(INT_MAX, INT_MAX);
  double value = 5.0;
  struct matrix high = {.items = &value, .rows = INT_MAX, .columns = 1};
  struct matrix wide = {.items = &value, .rows = 1, .columns = INT_MAX};
  const double *high_place = matrix_get(&high, 0, 0);
  const double *wide_place = matrix_get(&wide, 0, 0);
  failure_count += unit_test_report("a matrix with INT_MAX rows and one column", high_place == &value, "has a first value");
  failure_count += unit_test_report("a matrix with one row and INT_MAX columns", wide_place == &value, "has a first value");
  return failure_count;
}

/** {@inheritdoc} */
int run_empty_object_unit_tests(void) {
  int failure_count = check_vector_statuses();
  failure_count += check_vector_results();
  failure_count += check_matrix_statuses();
  failure_count += check_matrix_results();
  failure_count += check_single_values();
  failure_count += check_missing_arrays();
  failure_count += check_vector_questions();
  failure_count += check_matrix_questions();
  failure_count += check_large_sizes();
  return (failure_count == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}
