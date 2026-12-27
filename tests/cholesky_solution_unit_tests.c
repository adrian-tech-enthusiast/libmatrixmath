/**
 * @file cholesky_solution_unit_tests.c
 * @brief The tests of what the solve with a Cholesky factor refuses.
 */

#include <math.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <test.h>
#include "../include/matrixmath.h"
#include "cholesky_solution_unit_tests.h"

/**
 * What stands in the solution before a call.
 */
#define EARLIER_VALUE 99.0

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
 * Solve one system.
 *
 * @param const struct refused_system *test
 *   The system.
 * @param const struct matrix *factor
 *   Its factor, or NULL when the memory is missing.
 * @param struct vector *b
 *   A vector for its right-hand side, or NULL when the memory is missing.
 * @param struct vector *solution
 *   A vector for the solution, or NULL when the memory is missing.
 *
 * @return int
 *   1 when the call is refused, and changes nothing when it has to, otherwise 0.
 */
static int is_system_refused(const struct refused_system *test, const struct matrix *factor, struct vector *b, struct vector *solution) {
  if (factor == NULL || b == NULL || solution == NULL) {
    return 0;
  }
  b->items[0] = test->b[0];
  b->items[1] = test->b[1];
  int status = matrix_cholesky_solve_dest(factor, b, solution);
  int is_unchanged = solution->items[0] == EARLIER_VALUE && solution->items[1] == EARLIER_VALUE;
  return status == 1 && (is_unchanged || test->is_early == 0);
}

/**
 * Solve every system.
 *
 * @return int
 *   EXIT_SUCCESS or EXIT_FAILURE.
 */
static int check_refused_systems(void) {
  int failure_count = 0;
  for (size_t i = 0; i < sizeof(refused_systems) / sizeof(refused_systems[0]); i++) {
    const struct refused_system *test = &refused_systems[i];
    struct matrix *factor = matrix_from_array(test->factor, 2, 2);
    struct vector *b = vector_create(2);
    struct vector *solution = vector_create_with_value(2, EARLIER_VALUE);
    int is_refused = is_system_refused(test, factor, b, solution);
    int status = unit_test_report(test->name, is_refused, "is refused by the solve");
    failure_count += (status == EXIT_SUCCESS) ? 0 : 1;
    matrix_destroy(factor);
    vector_destroy(b);
    vector_destroy(solution);
  }
  return (failure_count == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}

/**
 * Solve a system with one unknown in the place of b.
 *
 * @param double factor_value
 *   The only value of the factor.
 * @param double *b_value
 *   The only value of b, which the solution takes the place of.
 *
 * @return int
 *   What the solve returned, or 0 when the factor is missing.
 */
static int solve_single_unknown(double factor_value, double *b_value) {
  struct matrix *factor = matrix_from_array(&factor_value, 1, 1);
  if (factor == NULL) {
    return 0;
  }
  struct vector b = {.items = b_value, .count = 1};
  int status = matrix_cholesky_solve_dest(factor, &b, &b);
  matrix_destroy(factor);
  return status;
}

/**
 * Solve the smallest systems whose factor or whose b is infinite.
 *
 * @return int
 *   EXIT_SUCCESS or EXIT_FAILURE.
 */
static int check_infinite_single_unknowns(void) {
  double finite_b = 1.0;
  double infinite_b = INFINITY;
  int factor_status = solve_single_unknown(INFINITY, &finite_b);
  int b_status = solve_single_unknown(1.0, &infinite_b);
  int factor_check = unit_test_report("L = [inf] with b = [1]", factor_status == 1 && finite_b == 1.0, "is refused by the solve, and b stays");
  int b_check = unit_test_report("L = [1] with b = [inf]", b_status == 1, "is refused by the solve");
  return (factor_check == EXIT_SUCCESS && b_check == EXIT_SUCCESS) ? EXIT_SUCCESS : EXIT_FAILURE;
}

/**
 * Solve with a b and a solution that have the same size, which isn't the one of
 * the factor.
 *
 * @param int count
 *   The number of values in both.
 * @param const char *name
 *   The name of the check.
 *
 * @return int
 *   EXIT_SUCCESS or EXIT_FAILURE.
 */
static int check_other_size(int count, const char *name) {
  const double values[] = {1.0, 0.0, 0.0, 1.0};
  struct matrix *factor = matrix_from_array(values, 2, 2);
  struct vector *b = vector_create_with_value(count, 1.0);
  struct vector *solution = vector_create_with_value(count, EARLIER_VALUE);
  int status = matrix_cholesky_solve_dest(factor, b, solution);
  int is_unchanged = solution != NULL && solution->items[0] == EARLIER_VALUE;
  int is_there = factor != NULL && b != NULL;
  matrix_destroy(factor);
  vector_destroy(b);
  vector_destroy(solution);
  return unit_test_report(name, is_there && is_unchanged && status == 1, "are refused by the solve");
}

/**
 * Solve with both vectors shorter than the factor, and with both longer.
 *
 * @return int
 *   EXIT_SUCCESS or EXIT_FAILURE.
 */
static int check_other_sizes(void) {
  int short_status = check_other_size(1, "a b and a solution that are both shorter than the factor");
  int long_status = check_other_size(3, "a b and a solution that are both longer than the factor");
  return (short_status == EXIT_SUCCESS && long_status == EXIT_SUCCESS) ? EXIT_SUCCESS : EXIT_FAILURE;
}

/**
 * Factor a matrix in its own place, and solve with it in the place of b: A = [4, 2; 2, 5] and
 * b = [8, 12] give L = [2, 0; 1, 2] and x = [1, 2].
 *
 * @return int
 *   EXIT_SUCCESS or EXIT_FAILURE.
 */
static int check_solution_in_place(void) {
  const double values[] = {4.0, 2.0, 2.0, 5.0};
  struct matrix *matrix = matrix_from_array(values, 2, 2);
  struct vector *vector = vector_create_with_value(2, 8.0);
  if (matrix == NULL || vector == NULL) {
    matrix_destroy(matrix);
    vector_destroy(vector);
    return unit_test_report("a matrix and a vector", 0, "are there");
  }
  vector->items[1] = 12.0;
  int status = matrix_cholesky_dest(matrix, matrix);
  status += matrix_cholesky_solve_dest(matrix, vector, vector);
  int is_right = status == 0 && vector->items[0] == 1.0 && vector->items[1] == 2.0;
  matrix_destroy(matrix);
  vector_destroy(vector);
  return unit_test_report("a system that is solved in the place of A and b", is_right, "has the solution [1, 2]");
}

/** {@inheritdoc} */
int cholesky_solution_tests(void) {
  printf("------------ Solutions with a Cholesky factor. ------------\n");
  int (*const checks[])(void) = {check_refused_systems, check_infinite_single_unknowns, check_other_sizes, check_solution_in_place};
  int exit_status = EXIT_SUCCESS;
  for (size_t i = 0; i < sizeof(checks) / sizeof(checks[0]); i++) {
    if (checks[i]() != EXIT_SUCCESS) {
      exit_status = EXIT_FAILURE;
    }
  }
  return exit_status;
}
