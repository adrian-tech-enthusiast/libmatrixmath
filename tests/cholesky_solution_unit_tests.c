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
 * @file cholesky_solution_unit_tests.c
 * @brief The tests of the solve with a Cholesky factor.
 */

#include <math.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <test.h>
#include "../include/matrixmath.h"
#include "cholesky_solution_unit_tests.h"
#include "test_checks.h"

/**
 * A system with two unknowns that has to be refused.
 */
struct refused_system {

  /**
   * The name of the check.
   *
   * @var const char *name.
   */
  const char *name;

  /**
   * The factor, row after row.
   *
   * @var double factor[4].
   */
  double factor[4];

  /**
   * The right-hand side.
   *
   * @var double b[2].
   */
  double b[2];

  /**
   * 1 when it is noticed before the first step, so that nothing changes; otherwise 0.
   *
   * @var int is_early.
   */
  int is_early;
};

/**
 * The systems. With an infinity on the diagonal, the solution is 0: finite, and wrong. So the
 * diagonal has to be looked at first.
 */
static const struct refused_system refused_systems[] = {
  {"the matrix A in place of its factor", {2.0, 1.0, 1.0, 2.0}, {3.0, 3.0}, 1},
  {"a NaN above the diagonal", {1.0, NAN, 0.0, 1.0}, {1.0, 1.0}, 1},
  {"an infinity first on the diagonal", {INFINITY, 0.0, 0.0, 1.0}, {1.0, 1.0}, 1},
  {"an infinity last on the diagonal", {1.0, 0.0, 0.0, INFINITY}, {1.0, 1.0}, 1},
  {"a value below 0 on the diagonal", {1.0, 0.0, 0.0, -1.0}, {1.0, 1.0}, 1},
  {"a NaN below the diagonal", {1.0, 0.0, NAN, 1.0}, {1.0, 1.0}, 0},
  {"an infinity below the diagonal", {1.0, 0.0, INFINITY, 1.0}, {1.0, 1.0}, 0},
  {"a NaN in b", {1.0, 0.0, 0.0, 1.0}, {1.0, NAN}, 0},
  {"an infinity in b", {1.0, 0.0, 0.0, 1.0}, {INFINITY, 1.0}, 0},
  {"a first value that is too large", {1e-200, 0.0, 0.0, 1.0}, {1.0, 1.0}, 0},
  {"a last value that is too large", {1.0, 0.0, 0.0, 1e-200}, {1.0, 1.0}, 0},
};

/**
 * Solve each system that has to be refused.
 *
 * @return int
 *   The number of failures.
 */
static int check_refused_systems(void) {
  int failure_count = 0;
  for (size_t i = 0; i < sizeof(refused_systems) / sizeof(refused_systems[0]); i++) {
    struct refused_system test = refused_systems[i];
    double values[] = {EARLIER_VALUE, EARLIER_VALUE};
    const struct matrix factor = {.items = test.factor, .rows = 2, .columns = 2};
    const struct vector b = {.items = test.b, .count = 2};
    struct vector solution = {.items = values, .count = 2};
    int result = matrix_cholesky_solve_dest(&factor, &b, &solution);
    int is_unchanged = values[0] == EARLIER_VALUE && values[1] == EARLIER_VALUE;
    int is_refused = result == 1 && (is_unchanged != 0 || test.is_early == 0);
    failure_count += unit_test_report(test.name, is_refused, "is refused by the solve");
  }
  return failure_count;
}

/**
 * Solve with a factor of 3 rows that has a wrong value on its diagonal: the
 * solution stays as it was.
 *
 * @param int row
 *   The row of the wrong value.
 * @param double wrong_value
 *   The value.
 *
 * @return int
 *   The number of failures.
 */
static int check_diagonal_value(int row, double wrong_value) {
  double factor_values[] = {2.0, 0.0, 0.0, 6.0, 1.0, 0.0, -8.0, 5.0, 3.0};
  double b_values[] = {-20.0, -43.0, 192.0};
  double values[] = {EARLIER_VALUE, EARLIER_VALUE, EARLIER_VALUE};
  const double unchanged[] = {EARLIER_VALUE, EARLIER_VALUE, EARLIER_VALUE};
  factor_values[row * 3 + row] = wrong_value;
  const struct matrix factor = {.items = factor_values, .rows = 3, .columns = 3};
  const struct vector b = {.items = b_values, .count = 3};
  struct vector solution = {.items = values, .count = 3};
  int result = matrix_cholesky_solve_dest(&factor, &b, &solution);
  char name[NAME_SIZE];
  (void)snprintf(name, sizeof(name), "a factor with %g on the diagonal of row %d", wrong_value, row); // The room is enough for each case.
  int failure_count = unit_test_report(name, result == 1, "is refused by the solve");
  failure_count += check_vector_values(name, &solution, unchanged, 3);
  return failure_count;
}

/**
 * Solve with a factor of 3 rows that has one value above its diagonal: the
 * solution stays as it was.
 *
 * @param int row
 *   The row of the value.
 * @param int column
 *   The column of the value.
 *
 * @return int
 *   The number of failures.
 */
static int check_value_above_diagonal(int row, int column) {
  double factor_values[] = {2.0, 0.0, 0.0, 6.0, 1.0, 0.0, -8.0, 5.0, 3.0};
  double b_values[] = {-20.0, -43.0, 192.0};
  double values[] = {EARLIER_VALUE, EARLIER_VALUE, EARLIER_VALUE};
  const double unchanged[] = {EARLIER_VALUE, EARLIER_VALUE, EARLIER_VALUE};
  factor_values[row * 3 + column] = 4.0;
  const struct matrix factor = {.items = factor_values, .rows = 3, .columns = 3};
  const struct vector b = {.items = b_values, .count = 3};
  struct vector solution = {.items = values, .count = 3};
  int result = matrix_cholesky_solve_dest(&factor, &b, &solution);
  char name[NAME_SIZE];
  (void)snprintf(name, sizeof(name), "a factor with a 4 in row %d and column %d", row, column); // The room is enough for each case.
  int failure_count = unit_test_report(name, result == 1, "is refused by the solve");
  failure_count += check_vector_values(name, &solution, unchanged, 3);
  return failure_count;
}

/**
 * Solve with each value on the diagonal that no factor has, in each row, and with a
 * value at each place above the diagonal.
 *
 * @return int
 *   The number of failures.
 */
static int check_diagonal(void) {
  int failure_count = 0;
  for (int row = 0; row < 3; row++) {
    failure_count += check_diagonal_value(row, 0.0);
    failure_count += check_diagonal_value(row, NAN);
    failure_count += check_diagonal_value(row, INFINITY);
  }
  failure_count += check_value_above_diagonal(0, 1);
  failure_count += check_value_above_diagonal(0, 2);
  failure_count += check_value_above_diagonal(1, 2);
  return failure_count;
}

/**
 * Solve the smallest systems whose factor or whose b is infinite, in the place
 * of b.
 *
 * @return int
 *   The number of failures.
 */
static int check_infinite_single_unknowns(void) {
  double one = 1.0;
  double infinite_value = INFINITY;
  double finite_b_value = 1.0;
  double infinite_b_value = INFINITY;
  const struct matrix infinite_factor = {.items = &infinite_value, .rows = 1, .columns = 1};
  const struct matrix factor = {.items = &one, .rows = 1, .columns = 1};
  struct vector finite_b = {.items = &finite_b_value, .count = 1};
  struct vector infinite_b = {.items = &infinite_b_value, .count = 1};
  int factor_result = matrix_cholesky_solve_dest(&infinite_factor, &finite_b, &finite_b);
  int b_result = matrix_cholesky_solve_dest(&factor, &infinite_b, &infinite_b);
  int failure_count = unit_test_report("L = [inf] with b = [1]", factor_result == 1 && finite_b_value == 1.0, "is refused by the solve, and b stays");
  failure_count += unit_test_report("L = [1] with b = [inf]", b_result == 1, "is refused by the solve");
  return failure_count;
}

/**
 * Solve with objects that are missing or don't fit to a factor of 2 rows: the
 * solution stays as it was.
 *
 * @return int
 *   The number of failures.
 */
static int check_refused_sizes(void) {
  double factor_values[] = {1.0, 0.0, 0.0, 1.0, 0.0, 0.0};
  double b_values[] = {1.0, 1.0, 1.0};
  double values[] = {EARLIER_VALUE, EARLIER_VALUE, EARLIER_VALUE};
  const double unchanged[] = {EARLIER_VALUE, EARLIER_VALUE, EARLIER_VALUE};
  const struct matrix factor = {.items = factor_values, .rows = 2, .columns = 2};
  const struct matrix high = {.items = factor_values, .rows = 3, .columns = 2};
  const struct matrix wide = {.items = factor_values, .rows = 2, .columns = 3};
  const struct vector b = {.items = b_values, .count = 2};
  const struct vector short_b = {.items = b_values, .count = 1};
  const struct vector long_b = {.items = b_values, .count = 3};
  struct vector solution = {.items = values, .count = 2};
  struct vector short_solution = {.items = values, .count = 1};
  struct vector long_solution = {.items = values, .count = 3};
  const struct refused_call calls[] = {
    {"the solve without a factor", matrix_cholesky_solve_dest(NULL, &b, &solution)},
    {"the solve without b", matrix_cholesky_solve_dest(&factor, NULL, &solution)},
    {"the solve without a solution", matrix_cholesky_solve_dest(&factor, &b, NULL)},
    {"the solve with a factor of 3x2", matrix_cholesky_solve_dest(&high, &long_b, &long_solution)},
    {"the solve with a factor of 2x3", matrix_cholesky_solve_dest(&wide, &b, &solution)},
    {"the solve with a b that is too short", matrix_cholesky_solve_dest(&factor, &short_b, &solution)},
    {"the solve with a b that is too long", matrix_cholesky_solve_dest(&factor, &long_b, &solution)},
    {"the solve with a solution that is too short", matrix_cholesky_solve_dest(&factor, &b, &short_solution)},
    {"the solve with a solution that is too long", matrix_cholesky_solve_dest(&factor, &b, &long_solution)},
    {"the solve with both too short", matrix_cholesky_solve_dest(&factor, &short_b, &short_solution)},
    {"the solve with both too long", matrix_cholesky_solve_dest(&factor, &long_b, &long_solution)},
  };
  int failure_count = check_refused_calls(calls, sizeof(calls) / sizeof(calls[0]));
  failure_count += check_vector_values("the solution after the refused calls", &long_solution, unchanged, 3);
  return failure_count;
}

/**
 * Factor a matrix and solve with the factor: A = [4, 12, -16; 12, 37, -43;
 * -16, -43, 98] and b = [-20, -43, 192] have the solution [1, 2, 3].
 *
 * @return int
 *   The number of failures.
 */
static int check_solution(void) {
  double a_values[] = {4.0, 12.0, -16.0, 12.0, 37.0, -43.0, -16.0, -43.0, 98.0};
  double factor_values[9] = {0.0};
  double b_values[] = {-20.0, -43.0, 192.0};
  double values[] = {EARLIER_VALUE, EARLIER_VALUE, EARLIER_VALUE};
  const double expected[] = {1.0, 2.0, 3.0};
  const struct matrix a = {.items = a_values, .rows = 3, .columns = 3};
  struct matrix factor = {.items = factor_values, .rows = 3, .columns = 3};
  const struct vector b = {.items = b_values, .count = 3};
  struct vector solution = {.items = values, .count = 3};
  int factor_result = matrix_cholesky_dest(&a, &factor);
  int result = matrix_cholesky_solve_dest(&factor, &b, &solution);
  int failure_count = unit_test_report("a system with three unknowns", factor_result == 0 && result == 0, "is solved");
  failure_count += check_vector_values("the solution of three unknowns", &solution, expected, 3);
  return failure_count;
}

/**
 * Solve in the place of b, with a factor that is written down: L = [2, 0; 1, 2]
 * and b = [8, 12] have the solution [1, 2].
 *
 * @return int
 *   The number of failures.
 */
static int check_solution_in_place(void) {
  double factor_values[] = {2.0, 0.0, 1.0, 2.0};
  double values[] = {8.0, 12.0};
  const double expected[] = {1.0, 2.0};
  const struct matrix factor = {.items = factor_values, .rows = 2, .columns = 2};
  struct vector vector = {.items = values, .count = 2};
  int result = matrix_cholesky_solve_dest(&factor, &vector, &vector);
  int failure_count = unit_test_report("a system in the place of b", result == 0, "is solved");
  failure_count += check_vector_values("the solution in the place of b", &vector, expected, 2);
  return failure_count;
}

/** {@inheritdoc} */
int run_cholesky_solution_unit_tests(void) {
  int failure_count = check_refused_systems();
  failure_count += check_diagonal();
  failure_count += check_infinite_single_unknowns();
  failure_count += check_refused_sizes();
  failure_count += check_solution();
  failure_count += check_solution_in_place();
  return (failure_count == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}
