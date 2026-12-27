/**
 * @file empty_object_unit_tests.c
 * @brief The tests with a vector and a matrix that were only set to 0.
 */

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <test.h>
#include "../include/matrixmath.h"
#include "empty_object_unit_tests.h"
#include "stub_generator.h"

/**
 * What stands in the caller's number before a refused dot product.
 */
#define EARLIER_VALUE 99.0

/**
 * A call that returns a status, and what it returned.
 */
struct status_answer {

  /**
   * The call.
   *
   * @var const char *name.
   */
  const char *name;

  /**
   * What it returned.
   *
   * @var int status.
   */
  int status;
};

/**
 * A call that returns a new object or a place, and what it returned.
 */
struct pointer_answer {

  /**
   * The call.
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
 * Check that every status is 1.
 *
 * @param const struct status_answer *answers
 *   The calls and their statuses.
 * @param size_t count
 *   How many there are.
 *
 * @return int
 *   EXIT_SUCCESS or EXIT_FAILURE.
 */
static int check_statuses(const struct status_answer *answers, size_t count) {
  int exit_status = EXIT_SUCCESS;
  for (size_t i = 0; i < count; i++) {
    int status = unit_test_report(answers[i].name, answers[i].status == 1, "refuses an object without values");
    exit_status = (status == EXIT_SUCCESS) ? exit_status : EXIT_FAILURE;
  }
  return exit_status;
}

/**
 * Check that every result is NULL.
 *
 * @param const struct pointer_answer *answers
 *   The calls and their results.
 * @param size_t count
 *   How many there are.
 *
 * @return int
 *   EXIT_SUCCESS or EXIT_FAILURE.
 */
static int check_results(const struct pointer_answer *answers, size_t count) {
  int exit_status = EXIT_SUCCESS;
  for (size_t i = 0; i < count; i++) {
    int status = unit_test_report(answers[i].name, answers[i].result == NULL, "gives NULL for an object without values");
    exit_status = (status == EXIT_SUCCESS) ? exit_status : EXIT_FAILURE;
  }
  return exit_status;
}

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
  double product = EARLIER_VALUE;
  const struct status_answer answers[] = {
    {"vector_fill()", vector_fill(&empty, 1.0)},
    {"vector_fill_random()", vector_fill_random(&empty, &fill)},
    {"vector_copy()", vector_copy(&empty, &dest)},
    {"vector_walk()", vector_walk(&empty, keep_value)},
    {"vector_dot_product()", vector_dot_product(&empty, &dest, &product)},
    {"vector_add_dest()", vector_add_dest(&empty, &empty, &dest)},
    {"vector_sub_dest()", vector_sub_dest(&empty, &empty, &dest)},
    {"vector_scalar_mul_dest()", vector_scalar_mul_dest(2.0, &empty, &dest)},
  };
  int answers_status = check_statuses(answers, sizeof(answers) / sizeof(answers[0]));
  int product_status = unit_test_report("the number after a refused dot product", product == EARLIER_VALUE, "is as it was");
  return (answers_status == EXIT_SUCCESS && product_status == EXIT_SUCCESS) ? EXIT_SUCCESS : EXIT_FAILURE;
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
  const struct pointer_answer answers[] = {
    {"vector_add()", vector_add(&empty, &empty)},
    {"vector_sub()", vector_sub(&empty, &empty)},
    {"vector_hadamard_product()", vector_hadamard_product(&empty, &empty)},
    {"vector_scalar_mul()", vector_scalar_mul(2.0, &empty)},
    {"vector_scalar_sub()", vector_scalar_sub(2.0, &empty)},
    {"vector_clone()", vector_clone(&empty)},
    {"vector_concatenate(), as the first vector,", vector_concatenate(&empty, &one)},
    {"vector_concatenate(), as the second vector,", vector_concatenate(&one, &empty)},
    {"vector_get()", vector_get(&empty, 0)},
    {"vector_set()", vector_set(&empty, 0, 1.0)},
    {"vector_to_matrix()", vector_to_matrix(&empty)},
  };
  return check_results(answers, sizeof(answers) / sizeof(answers[0]));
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
  const double value = 1.0;
  const struct status_answer answers[] = {
    {"matrix_fill()", matrix_fill(&empty, 1.0)},
    {"matrix_fill(), with rows and no columns,", matrix_fill(&without_columns, 1.0)},
    {"matrix_fill(), with columns and no rows,", matrix_fill(&without_rows, 1.0)},
    {"matrix_fill_random()", matrix_fill_random(&empty, &fill)},
    {"matrix_fill_from_array()", matrix_fill_from_array(&empty, &value, 0, 0)},
    {"matrix_copy()", matrix_copy(&empty, &dest)},
    {"matrix_add_dest()", matrix_add_dest(&empty, &empty, &dest)},
    {"matrix_sub_dest()", matrix_sub_dest(&empty, &empty, &dest)},
    {"matrix_scalar_mul_dest()", matrix_scalar_mul_dest(2.0, &empty, &dest)},
    {"matrix_cholesky_dest()", matrix_cholesky_dest(&empty, &dest)},
    {"matrix_cholesky_solve_dest()", matrix_cholesky_solve_dest(&empty, &b, &solution)},
  };
  return check_statuses(answers, sizeof(answers) / sizeof(answers[0]));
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
  const struct pointer_answer answers[] = {
    {"matrix_add()", matrix_add(&empty, &empty)},
    {"matrix_sub()", matrix_sub(&empty, &empty)},
    {"matrix_mul()", matrix_mul(&empty, &empty)},
    {"matrix_scalar_mul()", matrix_scalar_mul(2.0, &empty)},
    {"matrix_mul_vector()", matrix_mul_vector(&empty, &no_values)},
    {"matrix_transpose()", matrix_transpose(&empty)},
    {"matrix_to_vector()", matrix_to_vector(&empty)},
    {"matrix_get()", matrix_get(&empty, 0, 0)},
    {"matrix_set()", matrix_set(&empty, 0, 0, 1.0)},
  };
  return check_results(answers, sizeof(answers) / sizeof(answers[0]));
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
  return (vector_check == EXIT_SUCCESS && matrix_check == EXIT_SUCCESS) ? EXIT_SUCCESS : EXIT_FAILURE;
}

/** {@inheritdoc} */
int empty_object_tests(void) {
  printf("------------ Objects that were only set to 0. ------------\n");
  int (*const checks[])(void) = {check_vector_statuses, check_vector_results, check_matrix_statuses, check_matrix_results, check_single_values};
  int exit_status = EXIT_SUCCESS;
  for (size_t i = 0; i < sizeof(checks) / sizeof(checks[0]); i++) {
    if (checks[i]() != EXIT_SUCCESS) {
      exit_status = EXIT_FAILURE;
    }
  }
  return exit_status;
}
