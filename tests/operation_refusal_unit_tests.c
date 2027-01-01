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
 * @file operation_refusal_unit_tests.c
 * @brief The tests of what the functions refuse: missing objects, and sizes that don't fit.
 */

#include <math.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <test.h>
#include "../include/matrixmath.h"
#include "operation_refusal_unit_tests.h"
#include "test_checks.h"

/**
 * The number of values that the objects here share.
 */
#define VALUE_COUNT 9

/**
 * The values that every object here has before the calls. None of them is 0, or stands in
 * two places: a sum, a difference, a product or a copy to another place would be noticed.
 */
static const double earlier_values[VALUE_COUNT] = {11.0, 12.0, 13.0, 14.0, 15.0, 16.0, 17.0, 18.0, 19.0};

/**
 * The values of every object here. A refused call writes nothing, so they are the earlier
 * ones at the end too.
 */
static double shared_values[VALUE_COUNT] = {11.0, 12.0, 13.0, 14.0, 15.0, 16.0, 17.0, 18.0, 19.0};

/**
 * A matrix with 2 rows and 3 columns.
 */
static struct matrix wide = {.items = shared_values, .row_count = 2, .column_count = 3};

/**
 * A matrix with 3 rows and 3 columns: only its rows differ from the wide one's.
 */
static struct matrix square = {.items = shared_values, .row_count = 3, .column_count = 3};

/**
 * A matrix with 2 rows and 2 columns: only its columns differ from the wide
 * one's.
 */
static struct matrix narrow = {.items = shared_values, .row_count = 2, .column_count = 2};

/**
 * A matrix with 3 rows and 2 columns: it has as many values as the wide one, in another
 * form.
 */
static struct matrix high = {.items = shared_values, .row_count = 3, .column_count = 2};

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
 * @return size_t
 *   The number of failures.
 */
static size_t check_vector_results(void) {
  const struct refused_result results[] = {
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
    {"vector_scalar_mul() without a vector", vector_scalar_mul(NULL, 4.5)},
    {"vector_scalar_sub() without a vector", vector_scalar_sub(NULL, 4.5)},
    {"vector_clone() without a vector", vector_clone(NULL)},
    {"vector_to_matrix() without a vector", vector_to_matrix(NULL)},
  };
  return check_refused_results(results, sizeof(results) / sizeof(results[0]));
}

/**
 * Check a position in no vector, and the ones right before and right behind the
 * values.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_positions(void) {
  const struct refused_result results[] = {
    {"vector_get() without a vector", vector_get(NULL, 0)},
    {"vector_get() at position SIZE_MAX", vector_get(&three, SIZE_MAX)},
    {"vector_get() at position 3 of 3 values", vector_get(&three, 3)},
    {"vector_set() without a vector", vector_set(NULL, 0, 1.0)},
    {"vector_set() at position SIZE_MAX", vector_set(&three, SIZE_MAX, 1.0)},
    {"vector_set() at position 3 of 3 values", vector_set(&three, 3, 1.0)},
    {"matrix_get() without a matrix", matrix_get(NULL, 0, 0)},
    {"matrix_set() without a matrix", matrix_set(NULL, 0, 0, 1.0)},
  };
  return check_refused_results(results, sizeof(results) / sizeof(results[0]));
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
 * Check the functions that fill, walk or copy a vector. The copies go to an array of their
 * own: a copy of the shared values into themselves would change nothing.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_vector_changes(void) {
  double copied_values[] = {EARLIER_VALUE, EARLIER_VALUE, EARLIER_VALUE};
  const double unchanged[] = {EARLIER_VALUE, EARLIER_VALUE, EARLIER_VALUE};
  struct vector three_copies = make_vector(copied_values, 3);
  struct vector two_copies = make_vector(copied_values, 2);
  const struct refused_call calls[] = {
    {"vector_fill() without a vector", vector_fill(NULL, 4.5)},
    {"vector_walk() without a vector", vector_walk(NULL, add_one)},
    {"vector_walk() without a function", vector_walk(&three, NULL)},
    {"vector_copy() without a source", vector_copy(NULL, &three_copies)},
    {"vector_copy() without a destination", vector_copy(&three, NULL)},
    {"vector_copy() of 3 values into 2", vector_copy(&three, &two_copies)},
    {"vector_copy() of 2 values into 3", vector_copy(&two, &three_copies)},
  };
  size_t failure_count = check_refused_calls(calls, sizeof(calls) / sizeof(calls[0]));
  failure_count += unit_test_array("the destination after the refused copies of vectors", copied_values, unchanged, 3);
  return failure_count;
}

/**
 * Check the operations that write into a vector of the caller. In each call one
 * vector is missing, or doesn't fit to the others.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_vector_destinations(void) {
  const struct refused_call calls[] = {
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
    {"vector_hadamard_product_dest() without the first vector", vector_hadamard_product_dest(NULL, &three, &three)},
    {"vector_hadamard_product_dest() without the second vector", vector_hadamard_product_dest(&three, NULL, &three)},
    {"vector_hadamard_product_dest() without a destination", vector_hadamard_product_dest(&three, &three, NULL)},
    {"vector_hadamard_product_dest() of 3 and 2 values", vector_hadamard_product_dest(&three, &two, &three)},
    {"vector_hadamard_product_dest() of 3 values into 2", vector_hadamard_product_dest(&three, &three, &two)},
    {"vector_scalar_sub_dest() without a vector", vector_scalar_sub_dest(NULL, 4.5, &three)},
    {"vector_scalar_sub_dest() without a destination", vector_scalar_sub_dest(&three, 4.5, NULL)},
    {"vector_scalar_sub_dest() of 3 values into 2", vector_scalar_sub_dest(&three, 4.5, &two)},
    {"vector_scalar_mul_dest() without a vector", vector_scalar_mul_dest(NULL, 4.5, &three)},
    {"vector_scalar_mul_dest() without a destination", vector_scalar_mul_dest(&three, 4.5, NULL)},
    {"vector_scalar_mul_dest() of 3 values into 2", vector_scalar_mul_dest(&three, 4.5, &two)},
  };
  return check_refused_calls(calls, sizeof(calls) / sizeof(calls[0]));
}

/**
 * Check the dot product. A refused one leaves the caller's number as it was.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_dot_product(void) {
  double product = EARLIER_VALUE;
  const struct refused_call calls[] = {
    {"vector_dot_product() without the first vector", vector_dot_product(NULL, &three, &product)},
    {"vector_dot_product() without the second vector", vector_dot_product(&three, NULL, &product)},
    {"vector_dot_product() without a place for the result", vector_dot_product(&three, &three, NULL)},
    {"vector_dot_product() of 3 and 2 values", vector_dot_product(&three, &two, &product)},
  };
  size_t failure_count = check_refused_calls(calls, sizeof(calls) / sizeof(calls[0]));
  bool is_nan = isnan(product);
  failure_count += unit_test_report("the number after the refused dot products", "is NaN", is_nan);
  return failure_count;
}

/**
 * Check the functions that return a new object from matrices.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_matrix_results(void) {
  const struct refused_result results[] = {
    {"matrix_add() without the first matrix", matrix_add(NULL, &wide)},
    {"matrix_add() without the second matrix", matrix_add(&wide, NULL)},
    {"matrix_add() with other rows", matrix_add(&wide, &square)},
    {"matrix_add() with other columns", matrix_add(&wide, &narrow)},
    {"matrix_add() of 2x3 and 3x2", matrix_add(&wide, &high)},
    {"matrix_sub() without the first matrix", matrix_sub(NULL, &wide)},
    {"matrix_sub() without the second matrix", matrix_sub(&wide, NULL)},
    {"matrix_sub() with other rows", matrix_sub(&wide, &square)},
    {"matrix_sub() with other columns", matrix_sub(&wide, &narrow)},
    {"matrix_sub() of 2x3 and 3x2", matrix_sub(&wide, &high)},
    {"matrix_mul() without the first matrix", matrix_mul(NULL, &wide)},
    {"matrix_mul() without the second matrix", matrix_mul(&wide, NULL)},
    {"matrix_mul() of 2x3 and 2x3", matrix_mul(&wide, &wide)},
    {"matrix_scalar_mul() without a matrix", matrix_scalar_mul(NULL, 4.5)},
    {"matrix_transpose() without a matrix", matrix_transpose(NULL)},
    {"matrix_mul_vector() without a matrix", matrix_mul_vector(NULL, &three)},
    {"matrix_mul_vector() without a vector", matrix_mul_vector(&wide, NULL)},
    {"matrix_mul_vector() of 2x3 and 2 values", matrix_mul_vector(&wide, &two)},
    {"matrix_to_vector() without a matrix", matrix_to_vector(NULL)},
    {"matrix_to_vector() of 2x2", matrix_to_vector(&narrow)},
  };
  return check_refused_results(results, sizeof(results) / sizeof(results[0]));
}

/**
 * Check the operations that write into a matrix of the caller. In each call one
 * matrix is missing, or doesn't fit to the others.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_matrix_destinations(void) {
  const struct refused_call calls[] = {
    {"matrix_add_dest() without the first matrix", matrix_add_dest(NULL, &wide, &wide)},
    {"matrix_add_dest() without the second matrix", matrix_add_dest(&wide, NULL, &wide)},
    {"matrix_add_dest() without a destination", matrix_add_dest(&wide, &wide, NULL)},
    {"matrix_add_dest() with other rows", matrix_add_dest(&wide, &square, &wide)},
    {"matrix_add_dest() with other columns", matrix_add_dest(&wide, &narrow, &wide)},
    {"matrix_add_dest() into other rows", matrix_add_dest(&wide, &wide, &square)},
    {"matrix_add_dest() into other columns", matrix_add_dest(&wide, &wide, &narrow)},
    {"matrix_add_dest() of 2x3 and 3x2", matrix_add_dest(&wide, &high, &wide)},
    {"matrix_add_dest() of 2x3 into 3x2", matrix_add_dest(&wide, &wide, &high)},
    {"matrix_sub_dest() without the first matrix", matrix_sub_dest(NULL, &wide, &wide)},
    {"matrix_sub_dest() without the second matrix", matrix_sub_dest(&wide, NULL, &wide)},
    {"matrix_sub_dest() without a destination", matrix_sub_dest(&wide, &wide, NULL)},
    {"matrix_sub_dest() with other rows", matrix_sub_dest(&wide, &square, &wide)},
    {"matrix_sub_dest() with other columns", matrix_sub_dest(&wide, &narrow, &wide)},
    {"matrix_sub_dest() into other rows", matrix_sub_dest(&wide, &wide, &square)},
    {"matrix_sub_dest() into other columns", matrix_sub_dest(&wide, &wide, &narrow)},
    {"matrix_sub_dest() of 2x3 and 3x2", matrix_sub_dest(&wide, &high, &wide)},
    {"matrix_sub_dest() of 2x3 into 3x2", matrix_sub_dest(&wide, &wide, &high)},
    {"matrix_scalar_mul_dest() without a matrix", matrix_scalar_mul_dest(NULL, 4.5, &wide)},
    {"matrix_scalar_mul_dest() without a destination", matrix_scalar_mul_dest(&wide, 4.5, NULL)},
    {"matrix_scalar_mul_dest() into other rows", matrix_scalar_mul_dest(&wide, 4.5, &square)},
    {"matrix_scalar_mul_dest() into other columns", matrix_scalar_mul_dest(&wide, 4.5, &narrow)},
    {"matrix_scalar_mul_dest() of 2x3 into 3x2", matrix_scalar_mul_dest(&wide, 4.5, &high)},
  };
  return check_refused_calls(calls, sizeof(calls) / sizeof(calls[0]));
}

/**
 * Check the products and the transposed matrix that go into an object of the caller. They
 * get an array of their own, because one that shares memory with an operand is refused
 * whatever its size is.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_product_destinations(void) {
  double values[VALUE_COUNT];
  double unchanged[VALUE_COUNT];
  for (size_t i = 0; i < VALUE_COUNT; i++) {
    values[i] = EARLIER_VALUE;
    unchanged[i] = EARLIER_VALUE;
  }
  struct matrix wide_dest = make_matrix(values, 2, 3);
  struct matrix square_dest = make_matrix(values, 3, 3);
  struct matrix narrow_dest = make_matrix(values, 2, 2);
  struct matrix high_dest = make_matrix(values, 3, 2);
  struct vector two_dest = make_vector(values, 2);
  struct vector three_dest = make_vector(values, 3);
  const struct refused_call calls[] = {
    {"matrix_mul_dest() without the first matrix", matrix_mul_dest(NULL, &square, &wide_dest)},
    {"matrix_mul_dest() without the second matrix", matrix_mul_dest(&wide, NULL, &wide_dest)},
    {"matrix_mul_dest() without a destination", matrix_mul_dest(&wide, &square, NULL)},
    {"matrix_mul_dest() of 2x3 and 2x3", matrix_mul_dest(&wide, &wide, &wide_dest)},
    {"matrix_mul_dest() of 2x3 and 3x3 into 3x3", matrix_mul_dest(&wide, &square, &square_dest)},
    {"matrix_mul_dest() of 2x3 and 3x3 into 2x2", matrix_mul_dest(&wide, &square, &narrow_dest)},
    {"matrix_mul_dest() of 2x3 and 3x3 into 3x2", matrix_mul_dest(&wide, &square, &high_dest)},
    {"matrix_mul_vector_dest() without a matrix", matrix_mul_vector_dest(NULL, &three, &two_dest)},
    {"matrix_mul_vector_dest() without a vector", matrix_mul_vector_dest(&wide, NULL, &two_dest)},
    {"matrix_mul_vector_dest() without a destination", matrix_mul_vector_dest(&wide, &three, NULL)},
    {"matrix_mul_vector_dest() of 2x3 and 2 values", matrix_mul_vector_dest(&wide, &two, &two_dest)},
    {"matrix_mul_vector_dest() of 2x3 and 3 values into 3", matrix_mul_vector_dest(&wide, &three, &three_dest)},
    {"matrix_transpose_dest() without a matrix", matrix_transpose_dest(NULL, &high_dest)},
    {"matrix_transpose_dest() without a destination", matrix_transpose_dest(&wide, NULL)},
    {"matrix_transpose_dest() of 2x3 into 2x3", matrix_transpose_dest(&wide, &wide_dest)},
    {"matrix_transpose_dest() of 2x3 into 3x3", matrix_transpose_dest(&wide, &square_dest)},
    {"matrix_transpose_dest() of 2x3 into 2x2", matrix_transpose_dest(&wide, &narrow_dest)},
  };
  size_t failure_count = check_refused_calls(calls, sizeof(calls) / sizeof(calls[0]));
  failure_count += unit_test_array("the destination after the refused products", values, unchanged, VALUE_COUNT);
  return failure_count;
}

/**
 * Check the copy of a matrix. The copies go to an array of their own: a copy of the shared
 * values into themselves would change nothing.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_matrix_copies(void) {
  double copied_values[VALUE_COUNT];
  double unchanged[VALUE_COUNT];
  for (size_t i = 0; i < VALUE_COUNT; i++) {
    copied_values[i] = EARLIER_VALUE;
    unchanged[i] = EARLIER_VALUE;
  }
  struct matrix wide_copy = make_matrix(copied_values, 2, 3);
  struct matrix square_copy = make_matrix(copied_values, 3, 3);
  struct matrix narrow_copy = make_matrix(copied_values, 2, 2);
  struct matrix high_copy = make_matrix(copied_values, 3, 2);
  const struct refused_call calls[] = {
    {"matrix_copy() without a source", matrix_copy(NULL, &wide_copy)},
    {"matrix_copy() without a destination", matrix_copy(&wide, NULL)},
    {"matrix_copy() into other rows", matrix_copy(&wide, &square_copy)},
    {"matrix_copy() into other columns", matrix_copy(&wide, &narrow_copy)},
    {"matrix_copy() of 2x3 into 3x2", matrix_copy(&wide, &high_copy)},
  };
  size_t failure_count = check_refused_calls(calls, sizeof(calls) / sizeof(calls[0]));
  failure_count += unit_test_array("the destination after the refused copies of matrices", copied_values, unchanged, VALUE_COUNT);
  return failure_count;
}

/**
 * Check the functions that fill a matrix. The array has the values of a matrix of 3 rows
 * and 3 columns, and the matrix holds none of them.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_matrix_fills(void) {
  const double array[VALUE_COUNT] = {1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0, 9.0};
  const struct refused_call calls[] = {
    {"matrix_fill() without a matrix", matrix_fill(NULL, 4.5)},
    {"matrix_fill_from_array() without a matrix", matrix_fill_from_array(NULL, array, 2, 3)},
    {"matrix_fill_from_array() without an array", matrix_fill_from_array(&wide, NULL, 2, 3)},
    {"matrix_fill_from_array() with 0 rows", matrix_fill_from_array(&wide, array, 0, 3)},
    {"matrix_fill_from_array() with 0 columns", matrix_fill_from_array(&wide, array, 2, 0)},
    {"matrix_fill_from_array() with other rows", matrix_fill_from_array(&wide, array, 3, 3)},
    {"matrix_fill_from_array() with other columns", matrix_fill_from_array(&wide, array, 2, 2)},
    {"matrix_fill_from_array() of 2x3 with 3x2", matrix_fill_from_array(&wide, array, 3, 2)},
  };
  return check_refused_calls(calls, sizeof(calls) / sizeof(calls[0]));
}

/**
 * Create a matrix from an array that is missing, or without a row or a column.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_creation_from_array(void) {
  const struct refused_result results[] = {
    {"matrix_from_array() without an array", matrix_from_array(NULL, 2, 3)},
    {"matrix_from_array() with 0 rows", matrix_from_array(shared_values, 0, 3)},
    {"matrix_from_array() with 0 columns", matrix_from_array(shared_values, 2, 0)},
  };
  return check_refused_results(results, sizeof(results) / sizeof(results[0]));
}

/**
 * Check that no refused call has written anything. It runs after the others.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_shared_values(void) {
  return unit_test_array("the values after all refused calls", shared_values, earlier_values, VALUE_COUNT);
}

/** {@inheritdoc} */
size_t run_operation_refusal_unit_tests(void) {
  size_t failure_count = check_vector_results();
  failure_count += check_positions();
  failure_count += check_vector_changes();
  failure_count += check_vector_destinations();
  failure_count += check_dot_product();
  failure_count += check_matrix_results();
  failure_count += check_matrix_destinations();
  failure_count += check_product_destinations();
  failure_count += check_matrix_copies();
  failure_count += check_matrix_fills();
  failure_count += check_creation_from_array();
  failure_count += check_shared_values();
  return failure_count;
}
