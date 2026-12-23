#include <stdio.h>
#include <stdlib.h>
#include "../include/matrixmath.h"
#include "operation_allocation_unit_tests.h"
#include "malloc_wrapper.h"
#include "stub_generator.h"
#include "unit_test_checks.h"

#ifdef MATRIXMATH_TEST_MALLOC_WRAPPER

/**
 * The allocations of one result: its structure, and its block of values.
 */
#define ALLOCATIONS_OF_A_RESULT 2

/**
 * Let one of the next allocations fail.
 *
 * @param int call_number
 *   Which one, counted from 1.
 */
static void fail_allocation(int call_number) {
  malloc_wrapper_reset();
  malloc_wrapper_fail_call_number(call_number);
}

/**
 * Check a matrix that was asked for while an allocation failed.
 *
 * @param struct matrix *result
 *   What the operation returned. It is freed.
 * @param const char *name
 *   The operation.
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int check_no_matrix(struct matrix *result, const char *name) {
  // The report and the next step get their memory again.
  malloc_wrapper_reset();
  int check_status = unit_test_check_null(result, name);
  matrix_destroy(result);
  return check_status;
}

/**
 * Check a vector that was asked for while an allocation failed.
 *
 * @param struct vector *result
 *   What the operation returned. It is freed.
 * @param const char *name
 *   The operation.
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int check_no_vector(struct vector *result, const char *name) {
  // The report and the next step get their memory again.
  malloc_wrapper_reset();
  int check_status = unit_test_check_null(result, name);
  vector_destroy(result);
  return check_status;
}

/**
 * Check the operations that return a matrix.
 *
 * @param struct matrix *matrix
 *   A square matrix, so that it can be added to itself and multiplied by itself.
 * @param struct vector *vector
 *   A vector with as many items as the matrix has columns.
 * @param int call_number
 *   The allocation that fails.
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int check_matrix_operations(struct matrix *matrix, struct vector *vector, int call_number) {
  struct matrix *(*const operations[])(struct matrix *, struct matrix *) = {matrix_add, matrix_sub, matrix_mul};
  const char *names[] = {"matrix_add() without memory", "matrix_sub() without memory", "matrix_mul() without memory"};
  int exit_status = EXIT_SUCCESS;
  struct stub_generator_state generator_state = {0};
  struct matrix *result;
  int check_status;
  for (int i = 0; i < 3; i++) {
    fail_allocation(call_number);
    result = operations[i](matrix, matrix);
    check_status = check_no_matrix(result, names[i]);
    exit_status = unit_test_keep_status(exit_status, check_status);
  }
  fail_allocation(call_number);
  result = matrix_scalar_mul(2.0, matrix);
  check_status = check_no_matrix(result, "matrix_scalar_mul() without memory");
  exit_status = unit_test_keep_status(exit_status, check_status);
  fail_allocation(call_number);
  result = matrix_transpose(matrix);
  check_status = check_no_matrix(result, "matrix_transpose() without memory");
  exit_status = unit_test_keep_status(exit_status, check_status);
  fail_allocation(call_number);
  result = vector_to_matrix(vector);
  check_status = check_no_matrix(result, "vector_to_matrix() without memory");
  exit_status = unit_test_keep_status(exit_status, check_status);
  fail_allocation(call_number);
  result = matrix_from_array(matrix->items, 2, 2);
  check_status = check_no_matrix(result, "matrix_from_array() without memory");
  exit_status = unit_test_keep_status(exit_status, check_status);
  fail_allocation(call_number);
  result = matrix_create_random(2, 2, 0.0, 1.0, stub_uniform, &generator_state);
  check_status = check_no_matrix(result, "matrix_create_random() without memory");
  return unit_test_keep_status(exit_status, check_status);
}

/**
 * Check the operations that return a vector.
 *
 * @param struct matrix *row
 *   A matrix of one row, which can become a vector.
 * @param struct vector *vector
 *   A vector with as many items as the matrix has columns.
 * @param int call_number
 *   The allocation that fails.
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int check_vector_operations(struct matrix *row, struct vector *vector, int call_number) {
  struct vector *(*const operations[])(struct vector *, struct vector *) = {vector_add, vector_sub, vector_hadamard_product, vector_concatenate};
  const char *names[] = {"vector_add() without memory", "vector_sub() without memory", "vector_hadamard_product() without memory", "vector_concatenate() without memory"};
  struct vector *(*const scalar_operations[])(double, struct vector *) = {vector_scalar_mul, vector_scalar_sub};
  const char *scalar_names[] = {"vector_scalar_mul() without memory", "vector_scalar_sub() without memory"};
  int exit_status = EXIT_SUCCESS;
  struct stub_generator_state generator_state = {0};
  struct vector *result;
  int check_status;
  for (int i = 0; i < 4; i++) {
    fail_allocation(call_number);
    result = operations[i](vector, vector);
    check_status = check_no_vector(result, names[i]);
    exit_status = unit_test_keep_status(exit_status, check_status);
  }
  for (int i = 0; i < 2; i++) {
    fail_allocation(call_number);
    result = scalar_operations[i](2.0, vector);
    check_status = check_no_vector(result, scalar_names[i]);
    exit_status = unit_test_keep_status(exit_status, check_status);
  }
  fail_allocation(call_number);
  result = vector_clone(vector);
  check_status = check_no_vector(result, "vector_clone() without memory");
  exit_status = unit_test_keep_status(exit_status, check_status);
  fail_allocation(call_number);
  result = vector_create_random(2, 0.0, 1.0, stub_uniform, &generator_state);
  check_status = check_no_vector(result, "vector_create_random() without memory");
  exit_status = unit_test_keep_status(exit_status, check_status);
  fail_allocation(call_number);
  result = matrix_to_vector(row);
  check_status = check_no_vector(result, "matrix_to_vector() without memory");
  exit_status = unit_test_keep_status(exit_status, check_status);
  fail_allocation(call_number);
  result = matrix_mul_vector(row, vector);
  check_status = check_no_vector(result, "matrix_mul_vector() without memory");
  return unit_test_keep_status(exit_status, check_status);
}

/** {@inheritdoc} */
int operation_allocation_tests(void) {
  printf("------------ Operations without memory. ------------\n");
  struct matrix *square = matrix_create(2, 2);
  struct matrix *row = matrix_create(1, 2);
  struct vector *vector = vector_create(2);
  int exit_status = EXIT_SUCCESS;
  if (square == NULL || row == NULL || vector == NULL) {
    printf("[Failed] The objects for the operations could not be created.\n");
    exit_status = EXIT_FAILURE;
  } else {
    // Each of the two allocations of a result fails once.
    for (int call_number = 1; call_number <= ALLOCATIONS_OF_A_RESULT; call_number++) {
      int check_status = check_matrix_operations(square, vector, call_number);
      exit_status = unit_test_keep_status(exit_status, check_status);
      check_status = check_vector_operations(row, vector, call_number);
      exit_status = unit_test_keep_status(exit_status, check_status);
    }
  }
  matrix_destroy(square);
  matrix_destroy(row);
  vector_destroy(vector);
  return exit_status;
}

#endif // MATRIXMATH_TEST_MALLOC_WRAPPER
