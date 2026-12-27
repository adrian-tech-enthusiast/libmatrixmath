/**
 * @file cholesky_factor_unit_tests.c
 * @brief The tests of the Cholesky factorization.
 */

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
 * The room for the name of a check.
 */
#define NAME_SIZE 100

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
    failure_count += check_matrix_values("the same factor in the place of the matrix", &a, &expected);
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
  double values[6] = {0.0};
  double unchanged_values[6] = {0.0};
  const struct matrix a = {.items = a_values, .rows = 2, .columns = 2};
  const struct matrix wide = {.items = a_values, .rows = 2, .columns = 3};
  struct matrix dest = {.items = values, .rows = 2, .columns = 2};
  struct matrix wide_dest = {.items = values, .rows = 2, .columns = 3};
  struct matrix high_dest = {.items = values, .rows = 3, .columns = 2};
  const struct matrix unchanged = {.items = unchanged_values, .rows = 2, .columns = 3};
  const struct refused_call calls[] = {
    {"matrix_cholesky_dest() without a matrix", matrix_cholesky_dest(NULL, &dest)},
    {"matrix_cholesky_dest() without a destination", matrix_cholesky_dest(&a, NULL)},
    {"matrix_cholesky_dest() of a 2x3 matrix", matrix_cholesky_dest(&wide, &wide_dest)},
    {"matrix_cholesky_dest() of 2x2 into 2x3", matrix_cholesky_dest(&a, &wide_dest)},
    {"matrix_cholesky_dest() of 2x2 into 3x2", matrix_cholesky_dest(&a, &high_dest)},
  };
  int failure_count = check_refused_calls(calls, sizeof(calls) / sizeof(calls[0]));
  failure_count += check_matrix_values("the destination after the refused calls", &wide_dest, &unchanged);
  return failure_count;
}

/**
 * Factor matrices that aren't positive definite.
 *
 * @return int
 *   The number of failures.
 */
static int check_not_positive_definite(void) {
  double indefinite_values[] = {1.0, 2.0, 2.0, 1.0};
  double semidefinite_values[] = {1.0, 1.0, 1.0, 1.0};
  double zeros[4] = {0.0};
  double negative_values[] = {-4.0, 0.0, 0.0, -4.0};
  double values[4] = {0.0};
  const struct matrix indefinite = {.items = indefinite_values, .rows = 2, .columns = 2};
  const struct matrix semidefinite = {.items = semidefinite_values, .rows = 2, .columns = 2};
  const struct matrix zero_matrix = {.items = zeros, .rows = 2, .columns = 2};
  const struct matrix negative = {.items = negative_values, .rows = 2, .columns = 2};
  struct matrix dest = {.items = values, .rows = 2, .columns = 2};
  const struct refused_call calls[] = {
    {"a matrix whose second pivot is below 0", matrix_cholesky_dest(&indefinite, &dest)},
    {"a matrix whose second pivot is 0", matrix_cholesky_dest(&semidefinite, &dest)},
    {"a matrix of zeros", matrix_cholesky_dest(&zero_matrix, &dest)},
    {"a matrix whose first pivot is below 0", matrix_cholesky_dest(&negative, &dest)},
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
 * The values on the diagonal, and one below it.
 */
static const struct non_finite_case non_finite_cases[] = {
  {0, 0, NAN},
  {0, 0, INFINITY},
  {1, 1, NAN},
  {1, 1, INFINITY},
  {2, 2, NAN},
  {2, 2, INFINITY},
  {1, 0, NAN},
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
    (void)snprintf(name, sizeof(name), "a matrix with %g in row %d and column %d", test->value, test->row, test->column);  // The room is enough for each case.
    failure_count += unit_test_report(name, result == 1, "is refused");
  }
  return failure_count;
}

/** {@inheritdoc} */
int run_cholesky_factor_unit_tests(void) {
  int failure_count = check_factors();
  failure_count += check_refused_sizes();
  failure_count += check_not_positive_definite();
  failure_count += check_non_finite_values();
  return (failure_count == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}
