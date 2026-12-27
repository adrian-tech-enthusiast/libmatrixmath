/**
 * @file empty_object_unit_tests.c
 * @brief The tests with a vector and a matrix that were only set to 0.
 */

#include <test.h>
#include "../include/matrixmath.h"
#include "empty_object_unit_tests.h"
#include "stub_generator.h"
#include "unit_test_checks.h"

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
 *   EXIT_SUCCESS or EXIT_FAILURE.
 */
static int check_vector_statuses(void) {
  struct vector empty = {.count = 0};
  struct vector dest = {.count = 0};
  struct stub_generator_state state = {0};
  const struct random_fill fill = {.minimum = 0.0, .maximum = 1.0, .uniform = stub_uniform, .state = &state};
  double product = UNIT_TEST_EARLIER_VALUE;
  const struct unit_test_refused_call calls[] = {
    {"vector_fill() without values", vector_fill(&empty, 1.0)},
    {"vector_fill_random() without values", vector_fill_random(&empty, &fill)},
    {"vector_copy() without values", vector_copy(&empty, &dest)},
    {"vector_walk() without values", vector_walk(&empty, keep_value)},
    {"vector_dot_product() without values", vector_dot_product(&empty, &dest, &product)},
    {"vector_add_dest() without values", vector_add_dest(&empty, &empty, &dest)},
    {"vector_sub_dest() without values", vector_sub_dest(&empty, &empty, &dest)},
    {"vector_scalar_mul_dest() without values", vector_scalar_mul_dest(2.0, &empty, &dest)},
  };
  int call_status = unit_test_refused_calls(calls, sizeof(calls) / sizeof(calls[0]));
  int value_status = unit_test_value("the number after a refused dot product", product, UNIT_TEST_EARLIER_VALUE, 0.0);
  return unit_test_both(call_status, value_status);
}

/**
 * Check the functions for vectors that return an object or a place. A vector
 * without values can't be joined to another one either.
 *
 * @return int
 *   EXIT_SUCCESS or EXIT_FAILURE.
 */
static int check_vector_results(void) {
  struct vector empty = {.count = 0};
  double value = 1.0;
  const struct vector one = {.items = &value, .count = 1};
  const struct unit_test_refused_result results[] = {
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
  return unit_test_refused_results(results, sizeof(results) / sizeof(results[0]));
}

/**
 * Check the functions for matrices that return a status. A matrix needs a row
 * and a column.
 *
 * @return int
 *   EXIT_SUCCESS or EXIT_FAILURE.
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
  const struct unit_test_refused_call calls[] = {
    {"matrix_fill() without values", matrix_fill(&empty, 1.0)},
    {"matrix_fill() with rows and no columns", matrix_fill(&without_columns, 1.0)},
    {"matrix_fill() with columns and no rows", matrix_fill(&without_rows, 1.0)},
    {"matrix_fill_random() without values", matrix_fill_random(&empty, &fill)},
    {"matrix_fill_from_array() without values", matrix_fill_from_array(&empty, &value, 0, 0)},
    {"matrix_copy() without values", matrix_copy(&empty, &dest)},
    {"matrix_add_dest() without values", matrix_add_dest(&empty, &empty, &dest)},
    {"matrix_sub_dest() without values", matrix_sub_dest(&empty, &empty, &dest)},
    {"matrix_scalar_mul_dest() without values", matrix_scalar_mul_dest(2.0, &empty, &dest)},
    {"matrix_cholesky_dest() without values", matrix_cholesky_dest(&empty, &dest)},
    {"matrix_cholesky_solve_dest() without values", matrix_cholesky_solve_dest(&empty, &b, &solution)},
  };
  return unit_test_refused_calls(calls, sizeof(calls) / sizeof(calls[0]));
}

/**
 * Check the functions for matrices that return an object or a place.
 *
 * @return int
 *   EXIT_SUCCESS or EXIT_FAILURE.
 */
static int check_matrix_results(void) {
  struct matrix empty = {.rows = 0};
  const struct vector no_values = {.count = 0};
  const struct unit_test_refused_result results[] = {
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
  return unit_test_refused_results(results, sizeof(results) / sizeof(results[0]));
}

/**
 * Check that one value is enough: a vector with one value, and a matrix with
 * one row and one column, are filled.
 *
 * @return int
 *   EXIT_SUCCESS or EXIT_FAILURE.
 */
static int check_single_values(void) {
  double vector_value = 0.0;
  double matrix_value = 0.0;
  struct vector vector = {.items = &vector_value, .count = 1};
  struct matrix matrix = {.items = &matrix_value, .rows = 1, .columns = 1};
  int vector_status = vector_fill(&vector, 2.5);
  int matrix_status = matrix_fill(&matrix, 3.5);
  int vector_check = unit_test_report("a vector with one value", vector_status == 0 && vector_value == 2.5, "is filled");
  int matrix_check = unit_test_report("a matrix with one value", matrix_status == 0 && matrix_value == 3.5, "is filled");
  return unit_test_both(vector_check, matrix_check);
}

/** {@inheritdoc} */
int run_empty_object_unit_tests(void) {
  static const unit_test_check checks[] = {
    check_vector_statuses,
    check_vector_results,
    check_matrix_statuses,
    check_matrix_results,
    check_single_values,
  };
  return unit_test_run_checks(checks, sizeof(checks) / sizeof(checks[0]));
}
