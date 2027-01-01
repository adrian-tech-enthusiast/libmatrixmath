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
 * @file test_checks.h
 * @brief What the unit tests share: objects from arrays, checks of whole objects, and lists of
 *   calls.
 */

#ifndef TEST_CHECKS_H
#define TEST_CHECKS_H

#include <stddef.h>
#include "../include/matrixmath.h"

/**
 * What stands in a destination before a call. No result of the tests has it.
 */
#define EARLIER_VALUE 99.0

/**
 * The room for the name of a check.
 */
#define NAME_SIZE 160

/**
 * A call that has to be refused, and what it returned.
 */
struct refused_call {

  /**
   * The call, such as "vector_fill() without a vector".
   *
   * @var const char *name.
   */
  const char *name;

  /**
   * What it returned.
   *
   * @var enum matrix_status status.
   */
  enum matrix_status status;
};

/**
 * A call that has to return NULL, and what it returned.
 */
struct refused_result {

  /**
   * The call, such as "vector_create_sum() without the first vector".
   *
   * @var const char *name.
   */
  const char *name;

  /**
   * What it returned.
   *
   * @var const void *result.
   */
  const void *result;
};

/**
 * Give a vector whose values stay in the caller's array.
 *
 * @param double *values
 *   The values.
 * @param size_t count
 *   How many there are.
 *
 * @return struct vector
 *   The vector. Nobody destroys it.
 */
struct vector make_vector(double *values, size_t count);

/**
 * Give a matrix whose values stay in the caller's array.
 *
 * @param double *values
 *   The values, row after row.
 * @param size_t row_count
 *   The number of rows.
 * @param size_t column_count
 *   The number of columns.
 *
 * @return struct matrix
 *   The matrix. Nobody destroys it.
 */
struct matrix make_matrix(double *values, size_t row_count, size_t column_count);

/**
 * Check that a vector has exactly the expected values, and as many of them.
 *
 * @param const char *name
 *   Where the vector comes from.
 * @param const struct vector *vector
 *   The vector, or NULL, which fails.
 * @param const double *expected
 *   The values it has to have.
 * @param size_t count
 *   How many there are.
 *
 * @return size_t
 *   The number of failures.
 */
size_t check_vector_values(const char *name, const struct vector *vector, const double *expected, size_t count);

/**
 * Check that a matrix has the expected size and values.
 *
 * @param const char *name
 *   Where the matrix comes from.
 * @param const struct matrix *matrix
 *   The matrix, or NULL, which fails.
 * @param const struct matrix *expected
 *   The rows, the columns and the values it has to have.
 *
 * @return size_t
 *   The number of failures.
 */
size_t check_matrix_values(const char *name, const struct matrix *matrix, const struct matrix *expected);

/**
 * Check that each call returned MATRIX_BAD_ARGUMENT.
 *
 * @param const struct refused_call *calls
 *   The calls.
 * @param size_t count
 *   How many there are.
 *
 * @return size_t
 *   The number of failures.
 */
size_t check_refused_calls(const struct refused_call *calls, size_t count);

/**
 * Check that each call returned NULL.
 *
 * @param const struct refused_result *results
 *   The calls.
 * @param size_t count
 *   How many there are.
 *
 * @return size_t
 *   The number of failures.
 */
size_t check_refused_results(const struct refused_result *results, size_t count);

#endif // TEST_CHECKS_H
