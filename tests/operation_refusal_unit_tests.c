/**
 * @file operation_refusal_unit_tests.c
 * @brief The tests of what the functions refuse: missing objects, and sizes that don't fit.
 */

#include <test.h>
#include "../include/matrixmath.h"
#include "operation_refusal_unit_tests.h"
#include "unit_test_checks.h"

/**
 * The number of values that the objects here share.
 */
#define VALUE_COUNT 9

/**
 * The values of every object here. A refused call writes nothing, so they are
 * all still 0 at the end.
 */
static double shared_values[VALUE_COUNT];

/**
 * A matrix with 2 rows and 3 columns.
 */
static struct matrix wide = {.items = shared_values, .rows = 2, .columns = 3};

/**
 * A matrix with 3 rows and 3 columns: only its rows differ from the wide one's.
 */
static struct matrix square = {.items = shared_values, .rows = 3, .columns = 3};

/**
 * A matrix with 2 rows and 2 columns: only its columns differ from the wide
 * one's.
 */
static struct matrix narrow = {.items = shared_values, .rows = 2, .columns = 2};

/**
 * A vector with 3 values.
 */
static struct vector three = {.items = shared_values, .count = 3};

/**
 * A vector with 2 values.
 */
static struct vector two = {.items = shared_values, .count = 2};

/**
 * Check the functions that return a new object from vectors.
 *
 * @return int
 *   EXIT_SUCCESS or EXIT_FAILURE.
 */
static int check_vector_results(void) {
  const struct unit_test_refused_result results[] = {
    {"vector_add() without the first vector", vector_add(NULL, &three)},
    {"vector_add() without the second vector", vector_add(&three, NULL)},
    {"vector_add() of 3 and 2 values", vector_add(&three, &two)},
    {"vector_sub() without the first vector", vector_sub(NULL, &three)},
    {"vector_sub() without the second vector", vector_sub(&three, NULL)},
    {"vector_sub() of 3 and 2 values", vector_sub(&three, &two)},
    {"vector_hadamard_product() without the first vector", vector_hadamard_product(NULL, &three)},
    {"vector_hadamard_product() without the second vector", vector_hadamard_product(&three, NULL)},
    {"vector_hadamard_product() of 3 and 2 values", vector_hadamard_product(&three, &two)},
    {"vector_concatenate() without the first vector", vector_concatenate(NULL, &three)},
    {"vector_concatenate() without the second vector", vector_concatenate(&three, NULL)},
    {"vector_scalar_mul() without a vector", vector_scalar_mul(4.5, NULL)},
    {"vector_scalar_sub() without a vector", vector_scalar_sub(4.5, NULL)},
    {"vector_clone() without a vector", vector_clone(NULL)},
    {"vector_to_matrix() without a vector", vector_to_matrix(NULL)},
  };
  return unit_test_refused_results(results, sizeof(results) / sizeof(results[0]));
}

/**
 * Check a position in no vector, and the ones right before and right behind the
 * values.
 *
 * @return int
 *   EXIT_SUCCESS or EXIT_FAILURE.
 */
static int check_positions(void) {
  const struct unit_test_refused_result results[] = {
    {"vector_get() without a vector", vector_get(NULL, 0)},
    {"vector_get() at position -1", vector_get(&three, -1)},
    {"vector_get() at position 3 of 3 values", vector_get(&three, 3)},
    {"vector_set() without a vector", vector_set(NULL, 0, 1.0)},
    {"vector_set() at position -1", vector_set(&three, -1, 1.0)},
    {"vector_set() at position 3 of 3 values", vector_set(&three, 3, 1.0)},
    {"matrix_get() without a matrix", matrix_get(NULL, 0, 0)},
    {"matrix_set() without a matrix", matrix_set(NULL, 0, 0, 1.0)},
  };
  return unit_test_refused_results(results, sizeof(results) / sizeof(results[0]));
}

/**
 * Add 1 to a number; the callback for vector_walk().
 *
 * @param double value
 *   The number.
 *
 * @return double
 *   One more, so that a walk that isn't refused is noticed.
 */
static double add_one(double value) {
  return value + 1.0;
}

/**
 * Check the functions that fill, walk or copy a vector.
 *
 * @return int
 *   EXIT_SUCCESS or EXIT_FAILURE.
 */
static int check_vector_changes(void) {
  const struct unit_test_refused_call calls[] = {
    {"vector_fill() without a vector", vector_fill(NULL, 4.5)},
    {"vector_walk() without a vector", vector_walk(NULL, add_one)},
    {"vector_walk() without a function", vector_walk(&three, NULL)},
    {"vector_copy() without a source", vector_copy(NULL, &three)},
    {"vector_copy() without a destination", vector_copy(&three, NULL)},
    {"vector_copy() of 3 values into 2", vector_copy(&three, &two)},
    {"vector_copy() of 2 values into 3", vector_copy(&two, &three)},
  };
  return unit_test_refused_calls(calls, sizeof(calls) / sizeof(calls[0]));
}

/**
 * Check the operations that write into a vector of the caller. In each call one
 * vector is missing, or doesn't fit to the others.
 *
 * @return int
 *   EXIT_SUCCESS or EXIT_FAILURE.
 */
static int check_vector_destinations(void) {
  const struct unit_test_refused_call calls[] = {
    {"vector_add_dest() without the first vector", vector_add_dest(NULL, &three, &three)},
    {"vector_add_dest() without the second vector", vector_add_dest(&three, NULL, &three)},
    {"vector_add_dest() without a destination", vector_add_dest(&three, &three, NULL)},
    {"vector_add_dest() of 3 and 2 values", vector_add_dest(&three, &two, &three)},
    {"vector_add_dest() of 3 values into 2", vector_add_dest(&three, &three, &two)},
    {"vector_sub_dest() without the first vector", vector_sub_dest(NULL, &three, &three)},
    {"vector_sub_dest() without the second vector", vector_sub_dest(&three, NULL, &three)},
    {"vector_sub_dest() without a destination", vector_sub_dest(&three, &three, NULL)},
    {"vector_sub_dest() of 3 and 2 values", vector_sub_dest(&three, &two, &three)},
    {"vector_sub_dest() of 3 values into 2", vector_sub_dest(&three, &three, &two)},
    {"vector_scalar_mul_dest() without a vector", vector_scalar_mul_dest(4.5, NULL, &three)},
    {"vector_scalar_mul_dest() without a destination", vector_scalar_mul_dest(4.5, &three, NULL)},
    {"vector_scalar_mul_dest() of 3 values into 2", vector_scalar_mul_dest(4.5, &three, &two)},
  };
  return unit_test_refused_calls(calls, sizeof(calls) / sizeof(calls[0]));
}

/**
 * Check the dot product. A refused one leaves the caller's number as it was.
 *
 * @return int
 *   EXIT_SUCCESS or EXIT_FAILURE.
 */
static int check_dot_product(void) {
  double product = UNIT_TEST_EARLIER_VALUE;
  const struct unit_test_refused_call calls[] = {
    {"vector_dot_product() without the first vector", vector_dot_product(NULL, &three, &product)},
    {"vector_dot_product() without the second vector", vector_dot_product(&three, NULL, &product)},
    {"vector_dot_product() without a place for the result", vector_dot_product(&three, &three, NULL)},
    {"vector_dot_product() of 3 and 2 values", vector_dot_product(&three, &two, &product)},
  };
  int call_status = unit_test_refused_calls(calls, sizeof(calls) / sizeof(calls[0]));
  int value_status = unit_test_value("the number after the refused dot products", product, UNIT_TEST_EARLIER_VALUE, 0.0);
  return unit_test_both(call_status, value_status);
}

/**
 * Check the functions that return a new object from matrices.
 *
 * @return int
 *   EXIT_SUCCESS or EXIT_FAILURE.
 */
static int check_matrix_results(void) {
  const struct unit_test_refused_result results[] = {
    {"matrix_add() without the first matrix", matrix_add(NULL, &wide)},
    {"matrix_add() without the second matrix", matrix_add(&wide, NULL)},
    {"matrix_add() with other rows", matrix_add(&wide, &square)},
    {"matrix_add() with other columns", matrix_add(&wide, &narrow)},
    {"matrix_sub() without the first matrix", matrix_sub(NULL, &wide)},
    {"matrix_sub() without the second matrix", matrix_sub(&wide, NULL)},
    {"matrix_sub() with other rows", matrix_sub(&wide, &square)},
    {"matrix_sub() with other columns", matrix_sub(&wide, &narrow)},
    {"matrix_mul() without the first matrix", matrix_mul(NULL, &wide)},
    {"matrix_mul() without the second matrix", matrix_mul(&wide, NULL)},
    {"matrix_mul() of 2x3 and 2x3", matrix_mul(&wide, &wide)},
    {"matrix_scalar_mul() without a matrix", matrix_scalar_mul(4.5, NULL)},
    {"matrix_transpose() without a matrix", matrix_transpose(NULL)},
    {"matrix_mul_vector() without a matrix", matrix_mul_vector(NULL, &three)},
    {"matrix_mul_vector() without a vector", matrix_mul_vector(&wide, NULL)},
    {"matrix_mul_vector() of 2x3 and 2 values", matrix_mul_vector(&wide, &two)},
    {"matrix_to_vector() without a matrix", matrix_to_vector(NULL)},
    {"matrix_to_vector() of 2x2", matrix_to_vector(&narrow)},
  };
  return unit_test_refused_results(results, sizeof(results) / sizeof(results[0]));
}

/**
 * Check the operations that write into a matrix of the caller. In each call one
 * matrix is missing, or doesn't fit to the others.
 *
 * @return int
 *   EXIT_SUCCESS or EXIT_FAILURE.
 */
static int check_matrix_destinations(void) {
  const struct unit_test_refused_call calls[] = {
    {"matrix_add_dest() without the first matrix", matrix_add_dest(NULL, &wide, &wide)},
    {"matrix_add_dest() without the second matrix", matrix_add_dest(&wide, NULL, &wide)},
    {"matrix_add_dest() without a destination", matrix_add_dest(&wide, &wide, NULL)},
    {"matrix_add_dest() with other rows", matrix_add_dest(&wide, &square, &wide)},
    {"matrix_add_dest() with other columns", matrix_add_dest(&wide, &narrow, &wide)},
    {"matrix_add_dest() into other rows", matrix_add_dest(&wide, &wide, &square)},
    {"matrix_add_dest() into other columns", matrix_add_dest(&wide, &wide, &narrow)},
    {"matrix_sub_dest() without the first matrix", matrix_sub_dest(NULL, &wide, &wide)},
    {"matrix_sub_dest() without the second matrix", matrix_sub_dest(&wide, NULL, &wide)},
    {"matrix_sub_dest() without a destination", matrix_sub_dest(&wide, &wide, NULL)},
    {"matrix_sub_dest() with other rows", matrix_sub_dest(&wide, &square, &wide)},
    {"matrix_sub_dest() with other columns", matrix_sub_dest(&wide, &narrow, &wide)},
    {"matrix_sub_dest() into other rows", matrix_sub_dest(&wide, &wide, &square)},
    {"matrix_sub_dest() into other columns", matrix_sub_dest(&wide, &wide, &narrow)},
    {"matrix_scalar_mul_dest() without a matrix", matrix_scalar_mul_dest(4.5, NULL, &wide)},
    {"matrix_scalar_mul_dest() without a destination", matrix_scalar_mul_dest(4.5, &wide, NULL)},
    {"matrix_scalar_mul_dest() into other rows", matrix_scalar_mul_dest(4.5, &wide, &square)},
    {"matrix_scalar_mul_dest() into other columns", matrix_scalar_mul_dest(4.5, &wide, &narrow)},
  };
  return unit_test_refused_calls(calls, sizeof(calls) / sizeof(calls[0]));
}

/**
 * Check the functions that fill or copy a matrix. The array has the values of a
 * matrix of 3 rows and 3 columns, and none of them is 0.
 *
 * @return int
 *   EXIT_SUCCESS or EXIT_FAILURE.
 */
static int check_matrix_changes(void) {
  const double array[VALUE_COUNT] = {1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0, 9.0};
  const struct unit_test_refused_call calls[] = {
    {"matrix_fill() without a matrix", matrix_fill(NULL, 4.5)},
    {"matrix_fill_from_array() without a matrix", matrix_fill_from_array(NULL, array, 2, 3)},
    {"matrix_fill_from_array() without an array", matrix_fill_from_array(&wide, NULL, 2, 3)},
    {"matrix_fill_from_array() with 0 rows", matrix_fill_from_array(&wide, array, 0, 3)},
    {"matrix_fill_from_array() with 0 columns", matrix_fill_from_array(&wide, array, 2, 0)},
    {"matrix_fill_from_array() with other rows", matrix_fill_from_array(&wide, array, 3, 3)},
    {"matrix_fill_from_array() with other columns", matrix_fill_from_array(&wide, array, 2, 2)},
    {"matrix_copy() without a source", matrix_copy(NULL, &wide)},
    {"matrix_copy() without a destination", matrix_copy(&wide, NULL)},
    {"matrix_copy() into other rows", matrix_copy(&wide, &square)},
    {"matrix_copy() into other columns", matrix_copy(&wide, &narrow)},
  };
  return unit_test_refused_calls(calls, sizeof(calls) / sizeof(calls[0]));
}

/**
 * Create a matrix from an array that is missing, or without a row or a column.
 *
 * @return int
 *   EXIT_SUCCESS or EXIT_FAILURE.
 */
static int check_creation_from_array(void) {
  const struct unit_test_refused_result results[] = {
    {"matrix_from_array() without an array", matrix_from_array(NULL, 2, 3)},
    {"matrix_from_array() with 0 rows", matrix_from_array(shared_values, 0, 3)},
    {"matrix_from_array() with 0 columns", matrix_from_array(shared_values, 2, 0)},
  };
  return unit_test_refused_results(results, sizeof(results) / sizeof(results[0]));
}

/**
 * Check that no refused call has written anything. It runs after the others.
 *
 * @return int
 *   EXIT_SUCCESS or EXIT_FAILURE.
 */
static int check_shared_values(void) {
  static const double zeros[VALUE_COUNT];
  return unit_test_array("the values after all refused calls", shared_values, zeros, VALUE_COUNT, 0.0);
}

/** {@inheritdoc} */
int run_operation_refusal_unit_tests(void) {
  static const unit_test_check checks[] = {
    check_vector_results,
    check_positions,
    check_vector_changes,
    check_vector_destinations,
    check_dot_product,
    check_matrix_results,
    check_matrix_destinations,
    check_matrix_changes,
    check_creation_from_array,
    check_shared_values,
  };
  return unit_test_run_checks(checks, sizeof(checks) / sizeof(checks[0]));
}
