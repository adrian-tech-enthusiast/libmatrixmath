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
 * @file cholesky_factor_unit_tests.c
 * @brief The tests of the Cholesky factorization.
 */

#include <float.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <test.h>
#include "../include/matrixmath.h"
#include "cholesky_factor_unit_tests.h"
#include "test_checks.h"

/**
 * The most values that a matrix here has.
 */
#define MOST_VALUES 9

/**
 * The number of rows of the Hilbert matrix.
 */
#define HILBERT_SIZE 8

/**
 * A matrix that has a factor.
 */
struct factor_case {

  /**
   * The name of the check.
   *
   * @var const char *name.
   */
  const char *name;

  /**
   * The number of rows, and of columns.
   *
   * @var int size.
   */
  int size;

  /**
   * The matrix, row after row.
   *
   * @var double a[MOST_VALUES].
   */
  double a[MOST_VALUES];

  /**
   * Its factor, row after row.
   *
   * @var double expected[MOST_VALUES].
   */
  double expected[MOST_VALUES];
};

/**
 * The matrices with a factor. The third one has other values above the diagonal
 * than below it: only those below are read.
 */
static const struct factor_case factor_cases[] = {
  {"the factor of a 3x3 matrix", 3, {4.0, 12.0, -16.0, 12.0, 37.0, -43.0, -16.0, -43.0, 98.0}, {2.0, 0.0, 0.0, 6.0, 1.0, 0.0, -8.0, 5.0, 3.0}},
  {"the factor of a 1x1 matrix", 1, {4.0}, {2.0}},
  {"the factor of the lower triangle", 3, {4.0, 99.0, 99.0, 12.0, 37.0, 99.0, -16.0, -43.0, 98.0}, {2.0, 0.0, 0.0, 6.0, 1.0, 0.0, -8.0, 5.0, 3.0}},
};

/**
 * Factor each matrix, first into another one and then in its own place.
 *
 * @return int
 *   The number of failures.
 */
static int check_factors(void) {
  int failure_count = 0;
  for (size_t i = 0; i < sizeof(factor_cases) / sizeof(factor_cases[0]); i++) {
    struct factor_case test = factor_cases[i];
    double values[MOST_VALUES] = {EARLIER_VALUE, EARLIER_VALUE, EARLIER_VALUE};
    struct matrix a = {.items = test.a, .rows = test.size, .columns = test.size};
    struct matrix dest = {.items = values, .rows = test.size, .columns = test.size};
    const struct matrix expected = {.items = test.expected, .rows = test.size, .columns = test.size};
    int dest_result = matrix_cholesky_dest(&a, &dest);
    int own_result = matrix_cholesky_dest(&a, &a);
    failure_count += unit_test_report(test.name, dest_result == 0 && own_result == 0, "is found");
    failure_count += check_matrix_values(test.name, &dest, &expected);
    char own_name[NAME_SIZE];
    (void)snprintf(own_name, sizeof(own_name), "%s, in the place of the matrix", test.name); // The room is enough for each name.
    failure_count += check_matrix_values(own_name, &a, &expected);
  }
  return failure_count;
}

/**
 * Factor matrices that are missing or have a size that doesn't fit: nothing
 * changes.
 *
 * @return int
 *   The number of failures.
 */
static int check_refused_sizes(void) {
  double a_values[] = {4.0, 12.0, 12.0, 37.0, 2.0, 5.0};
  double values[] = {EARLIER_VALUE, EARLIER_VALUE, EARLIER_VALUE, EARLIER_VALUE, EARLIER_VALUE, EARLIER_VALUE};
  double unchanged_values[] = {EARLIER_VALUE, EARLIER_VALUE, EARLIER_VALUE, EARLIER_VALUE, EARLIER_VALUE, EARLIER_VALUE};
  const struct matrix a = {.items = a_values, .rows = 2, .columns = 2};
  const struct matrix wide = {.items = a_values, .rows = 2, .columns = 3};
  const struct matrix high = {.items = a_values, .rows = 3, .columns = 2};
  struct matrix dest = {.items = values, .rows = 2, .columns = 2};
  struct matrix wide_dest = {.items = values, .rows = 2, .columns = 3};
  struct matrix high_dest = {.items = values, .rows = 3, .columns = 2};
  struct matrix row_dest = {.items = values, .rows = 1, .columns = 4};
  const struct matrix unchanged = {.items = unchanged_values, .rows = 2, .columns = 3};
  const struct refused_call calls[] = {
    {"matrix_cholesky_dest() without a matrix", matrix_cholesky_dest(NULL, &dest)},
    {"matrix_cholesky_dest() without a destination", matrix_cholesky_dest(&a, NULL)},
    {"matrix_cholesky_dest() of a 2x3 matrix", matrix_cholesky_dest(&wide, &wide_dest)},
    {"matrix_cholesky_dest() of a 3x2 matrix", matrix_cholesky_dest(&high, &high_dest)},
    {"matrix_cholesky_dest() of 2x2 into 1x4", matrix_cholesky_dest(&a, &row_dest)},
    {"matrix_cholesky_dest() of 2x2 into 2x3", matrix_cholesky_dest(&a, &wide_dest)},
    {"matrix_cholesky_dest() of 2x2 into 3x2", matrix_cholesky_dest(&a, &high_dest)},
  };
  int failure_count = check_refused_calls(calls, sizeof(calls) / sizeof(calls[0]));
  failure_count += check_matrix_values("the destination after the refused calls", &wide_dest, &unchanged);
  return failure_count;
}

/**
 * Factor matrices that aren't positive definite, the last one in its own place.
 *
 * @return int
 *   The number of failures.
 */
static int check_not_positive_definite(void) {
  double indefinite_values[] = {1.0, 2.0, 2.0, 1.0};
  double semidefinite_values[] = {1.0, 1.0, 1.0, 1.0};
  double zeros[4] = {0.0};
  double negative_values[] = {-4.0, 0.0, 0.0, -4.0};
  double own_values[] = {1.0, 2.0, 2.0, 1.0};
  double values[4] = {0.0};
  const struct matrix indefinite = {.items = indefinite_values, .rows = 2, .columns = 2};
  const struct matrix semidefinite = {.items = semidefinite_values, .rows = 2, .columns = 2};
  const struct matrix zero_matrix = {.items = zeros, .rows = 2, .columns = 2};
  const struct matrix negative = {.items = negative_values, .rows = 2, .columns = 2};
  struct matrix own = {.items = own_values, .rows = 2, .columns = 2};
  struct matrix dest = {.items = values, .rows = 2, .columns = 2};
  const struct refused_call calls[] = {
    {"a matrix whose second pivot is below 0", matrix_cholesky_dest(&indefinite, &dest)},
    {"a matrix whose second pivot is 0", matrix_cholesky_dest(&semidefinite, &dest)},
    {"a matrix of zeros", matrix_cholesky_dest(&zero_matrix, &dest)},
    {"a matrix whose first pivot is below 0", matrix_cholesky_dest(&negative, &dest)},
    {"a matrix in its own place, whose second pivot is below 0", matrix_cholesky_dest(&own, &own)},
  };
  return check_refused_calls(calls, sizeof(calls) / sizeof(calls[0]));
}

/**
 * A value that isn't finite, and its place in a 3x3 matrix.
 */
struct non_finite_case {

  /**
   * The row.
   *
   * @var int row.
   */
  int row;

  /**
   * The column.
   *
   * @var int column.
   */
  int column;

  /**
   * The value.
   *
   * @var double value.
   */
  double value;
};

/**
 * The values: on the diagonal, and below it in each row.
 */
static const struct non_finite_case non_finite_cases[] = {
  {0, 0, NAN},
  {0, 0, INFINITY},
  {1, 1, NAN},
  {1, 1, INFINITY},
  {2, 2, NAN},
  {2, 2, INFINITY},
  {1, 0, NAN},
  {1, 0, INFINITY},
  {2, 0, NAN},
  {2, 0, INFINITY},
  {2, 1, NAN},
  {2, 1, -INFINITY},
};

/**
 * Factor a 3x3 matrix with one value that isn't finite.
 *
 * @return int
 *   The number of failures.
 */
static int check_non_finite_values(void) {
  int failure_count = 0;
  for (size_t i = 0; i < sizeof(non_finite_cases) / sizeof(non_finite_cases[0]); i++) {
    const struct non_finite_case *test = &non_finite_cases[i];
    double a_values[] = {4.0, 12.0, -16.0, 12.0, 37.0, -43.0, -16.0, -43.0, 98.0};
    double values[MOST_VALUES] = {0.0};
    a_values[test->row * 3 + test->column] = test->value;
    const struct matrix a = {.items = a_values, .rows = 3, .columns = 3};
    struct matrix dest = {.items = values, .rows = 3, .columns = 3};
    int result = matrix_cholesky_dest(&a, &dest);
    char name[NAME_SIZE];
    (void)snprintf(name, sizeof(name), "a matrix with %g in row %d and column %d", test->value, test->row, test->column); // The room is enough for each case.
    failure_count += unit_test_report(name, result == 1, "is refused");
  }
  return failure_count;
}

/**
 * A matrix whose last pivot is near the limit that the rounding sets.
 */
struct limit_case {

  /**
   * The name of the check.
   *
   * @var const char *name.
   */
  const char *name;

  /**
   * The number of rows and of columns.
   *
   * @var int size.
   */
  int size;

  /**
   * The matrix, row after row.
   *
   * @var double a[MOST_VALUES].
   */
  double a[MOST_VALUES];

  /**
   * 0 when it has a factor, 1 when it is refused.
   *
   * @var int expected.
   */
  int expected;
};

/**
 * The matrices. In the first two, one row is the sum of the two others, so they are
 * singular, and the rounding leaves a last pivot above 0. For the next three, it is
 * 2 and 3 times DBL_EPSILON, and the limit is as many times DBL_EPSILON as the
 * matrix has rows. The rows of the sixth one belong to numbers of the size of
 * 1e-100, 1 and 1e100.
 */
static const struct limit_case limit_cases[] = {
  {"a singular matrix with a last pivot above 0", 3, {4.69, 3.41, 8.1, 3.41, 3.74, 7.15, 8.1, 7.15, 15.25}, 1},
  {"another singular matrix with a last pivot above 0", 3, {0.66, 0.37, 1.03, 0.37, 4.22, 4.59, 1.03, 4.59, 5.62}, 1},
  {"a pivot at the limit of 2 rows", 2, {1.0, 1.0 - DBL_EPSILON, 1.0 - DBL_EPSILON, 1.0}, 1},
  {"a pivot above the limit of 2 rows", 2, {1.0, 1.0 - 1.5 * DBL_EPSILON, 1.0 - 1.5 * DBL_EPSILON, 1.0}, 0},
  {"the same pivot in a matrix of 3 rows", 3, {1.0, 1.0 - 1.5 * DBL_EPSILON, 0.0, 1.0 - 1.5 * DBL_EPSILON, 1.0, 0.0, 0.0, 0.0, 1.0}, 1},
  {"rows of very different sizes", 3, {1e-200, 0.5e-100, 0.5, 0.5e-100, 1.0, 0.5e100, 0.5, 0.5e100, 1e200}, 0},
  {"the smallest number above 0", 1, {DBL_TRUE_MIN}, 0},
  {"the largest number", 1, {DBL_MAX}, 0},
};

/**
 * Factor each of these matrices.
 *
 * @return int
 *   The number of failures.
 */
static int check_limit(void) {
  int failure_count = 0;
  for (size_t i = 0; i < sizeof(limit_cases) / sizeof(limit_cases[0]); i++) {
    struct limit_case test = limit_cases[i];
    double values[MOST_VALUES] = {0.0};
    const struct matrix a = {.items = test.a, .rows = test.size, .columns = test.size};
    struct matrix dest = {.items = values, .rows = test.size, .columns = test.size};
    int result = matrix_cholesky_dest(&a, &dest);
    const char *answer = (test.expected == 0) ? "has a factor" : "is refused";
    failure_count += unit_test_report(test.name, result == test.expected, answer);
  }
  return failure_count;
}

/**
 * Factor the Hilbert matrix, and solve with it. The value in row i and column j is
 * 1 / (i + j + 1), so its rows are nearly the same: it is hard, but it has a factor.
 * Its solution loses about ten digits. Each b(i) is the sum of the row i, so every
 * value of the solution is 1.
 *
 * @return int
 *   The number of failures.
 */
static int check_hilbert_matrix(void) {
  double a_values[HILBERT_SIZE * HILBERT_SIZE];
  double b_values[HILBERT_SIZE] = {0.0};
  double expected[HILBERT_SIZE];
  for (int i = 0; i < HILBERT_SIZE; i++) {
    expected[i] = 1.0;
    for (int j = 0; j < HILBERT_SIZE; j++) {
      double value = 1.0 / (i + j + 1);
      a_values[i * HILBERT_SIZE + j] = value;
      b_values[i] += value;
    }
  }
  struct matrix matrix = {.items = a_values, .rows = HILBERT_SIZE, .columns = HILBERT_SIZE};
  struct vector vector = {.items = b_values, .count = HILBERT_SIZE};
  int factor_result = matrix_cholesky_dest(&matrix, &matrix);
  int solve_result = matrix_cholesky_solve_dest(&matrix, &vector, &vector);
  int failure_count = unit_test_report("the Hilbert matrix with 8 rows", factor_result == 0 && solve_result == 0, "has a factor and a solution");
  failure_count += unit_test_array("the solution with the Hilbert matrix", b_values, expected, HILBERT_SIZE, 1e-5);
  return failure_count;
}

/** {@inheritdoc} */
int run_cholesky_factor_unit_tests(void) {
  int failure_count = check_factors();
  failure_count += check_refused_sizes();
  failure_count += check_not_positive_definite();
  failure_count += check_non_finite_values();
  failure_count += check_limit();
  failure_count += check_hilbert_matrix();
  return (failure_count == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}
