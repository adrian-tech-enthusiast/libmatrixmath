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
    {"vector_create_sum() without the first vector", vector_create_sum(NULL, &three)},
    {"vector_create_sum() without the second vector", vector_create_sum(&three, NULL)},
    {"vector_create_sum() of 3 and 2 values", vector_create_sum(&three, &two)},
    {"vector_create_difference() without the first vector", vector_create_difference(NULL, &three)},
    {"vector_create_difference() without the second vector", vector_create_difference(&three, NULL)},
    {"vector_create_difference() of 3 and 2 values", vector_create_difference(&three, &two)},
    {"vector_create_value_products() without the first vector", vector_create_value_products(NULL, &three)},
    {"vector_create_value_products() without the second vector", vector_create_value_products(&three, NULL)},
    {"vector_create_value_products() of 3 and 2 values", vector_create_value_products(&three, &two)},
    {"vector_create_joined() without the first vector", vector_create_joined(NULL, &three)},
    {"vector_create_joined() without the second vector", vector_create_joined(&three, NULL)},
    {"vector_create_scaled() without a vector", vector_create_scaled(NULL, 4.5)},
    {"vector_create_copy() without a vector", vector_create_copy(NULL)},
    {"vector_create_from_array() without an array", vector_create_from_array(NULL, 3)},
    {"vector_create_from_array() with 0 values", vector_create_from_array(shared_values, 0)},
    {"vector_create_from_array() with SIZE_MAX values", vector_create_from_array(shared_values, SIZE_MAX)},
  };
  return check_refused_results(results, sizeof(results) / sizeof(results[0]));
}

/**
 * Set and read a position in no vector and in no matrix, and the ones right before and right
 * behind the values. Each number that is read becomes NaN.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_positions(void) {
  double numbers[] = {EARLIER_VALUE, EARLIER_VALUE, EARLIER_VALUE, EARLIER_VALUE};
  const struct refused_call calls[] = {
    {"vector_read() without a vector", vector_read(NULL, 0, &numbers[0])},
    {"vector_read() at position SIZE_MAX", vector_read(&three, SIZE_MAX, &numbers[1])},
    {"vector_read() at position 3 of 3 values", vector_read(&three, 3, &numbers[2])},
    {"vector_read() without a place for the value", vector_read(&three, 0, NULL)},
    {"vector_set() without a vector", vector_set(NULL, 0, 1.0)},
    {"vector_set() at position SIZE_MAX", vector_set(&three, SIZE_MAX, 1.0)},
    {"vector_set() at position 3 of 3 values", vector_set(&three, 3, 1.0)},
    {"matrix_read() without a matrix", matrix_read(NULL, 0, 0, &numbers[3])},
    {"matrix_read() without a place for the value", matrix_read(&wide, 0, 0, NULL)},
    {"matrix_set() without a matrix", matrix_set(NULL, 0, 0, 1.0)},
  };
  size_t failure_count = check_refused_calls(calls, sizeof(calls) / sizeof(calls[0]));
  const double expected[] = {NAN, NAN, NAN, NAN};
  failure_count += unit_test_array("the numbers after the refused reads", numbers, expected, 4);
  return failure_count;
}

/**
 * Add 1 to a number; the callback for vector_change_each().
 *
 * @param double value
 *   The number.
 * @param void *context
 *   Not used.
 *
 * @return double
 *   One more, so that a change that isn't refused is noticed.
 */
static double add_one(double value, void *context) {
  (void)context;
  return value + 1.0;
}

/**
 * Check the functions that fill, change or copy a vector. The copies go to an array of their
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
    {"vector_change_each() without a vector", vector_change_each(NULL, add_one, NULL)},
    {"vector_change_each() without a function", vector_change_each(&three, NULL, NULL)},
    {"vector_copy_into() without a source", vector_copy_into(NULL, &three_copies)},
    {"vector_copy_into() without a destination", vector_copy_into(&three, NULL)},
    {"vector_copy_into() of 3 values into 2", vector_copy_into(&three, &two_copies)},
    {"vector_copy_into() of 2 values into 3", vector_copy_into(&two, &three_copies)},
    {"vector_copy_array_into() without an array", vector_copy_array_into(NULL, &three_copies, 3)},
    {"vector_copy_array_into() without a vector", vector_copy_array_into(shared_values, NULL, 3)},
    {"vector_copy_array_into() of 2 values into 3", vector_copy_array_into(shared_values, &three_copies, 2)},
    {"vector_copy_array_into() of 3 values into 2", vector_copy_array_into(shared_values, &two_copies, 3)},
    {"vector_copy_array_into() of 0 values into 3", vector_copy_array_into(shared_values, &three_copies, 0)},
  };
  size_t failure_count = check_refused_calls(calls, sizeof(calls) / sizeof(calls[0]));
  failure_count += unit_test_array("the destination after the refused copies of vectors", copied_values, unchanged, 3);
  return failure_count;
}

/**
 * Join two vectors with an object that is missing, and into one that has another size.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_refused_joins(void) {
  double values[] = {EARLIER_VALUE, EARLIER_VALUE, EARLIER_VALUE, EARLIER_VALUE, EARLIER_VALUE, EARLIER_VALUE};
  const double unchanged[] = {EARLIER_VALUE, EARLIER_VALUE, EARLIER_VALUE, EARLIER_VALUE, EARLIER_VALUE, EARLIER_VALUE};
  struct vector five = make_vector(values, 5);
  struct vector four = make_vector(values, 4);
  struct vector six = make_vector(values, 6);
  const struct vector largest = {.items = shared_values, .count = SIZE_MAX / sizeof(double)};
  const struct refused_call calls[] = {
    {"vector_join_into() without the first vector", vector_join_into(NULL, &two, &five)},
    {"vector_join_into() without the second vector", vector_join_into(&three, NULL, &five)},
    {"vector_join_into() without a vector for both", vector_join_into(&three, &two, NULL)},
    {"vector_join_into() of 3 and 2 values into 4", vector_join_into(&three, &two, &four)},
    {"vector_join_into() of 3 and 2 values into 6", vector_join_into(&three, &two, &six)},
    {"vector_join_into() of more values than memory can have", vector_join_into(&largest, &two, &five)},
  };
  size_t failure_count = check_refused_calls(calls, sizeof(calls) / sizeof(calls[0]));
  failure_count += unit_test_array("the vector after the refused joins", values, unchanged, 6);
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
    {"vector_add_into() without the first vector", vector_add_into(NULL, &three, &three)},
    {"vector_add_into() without the second vector", vector_add_into(&three, NULL, &three)},
    {"vector_add_into() without a destination", vector_add_into(&three, &three, NULL)},
    {"vector_add_into() of 3 and 2 values", vector_add_into(&three, &two, &three)},
    {"vector_add_into() of 3 values into 2", vector_add_into(&three, &three, &two)},
    {"vector_subtract_into() without the first vector", vector_subtract_into(NULL, &three, &three)},
    {"vector_subtract_into() without the second vector", vector_subtract_into(&three, NULL, &three)},
    {"vector_subtract_into() without a destination", vector_subtract_into(&three, &three, NULL)},
    {"vector_subtract_into() of 3 and 2 values", vector_subtract_into(&three, &two, &three)},
    {"vector_subtract_into() of 3 values into 2", vector_subtract_into(&three, &three, &two)},
    {"vector_multiply_values_into() without the first vector", vector_multiply_values_into(NULL, &three, &three)},
    {"vector_multiply_values_into() without the second vector", vector_multiply_values_into(&three, NULL, &three)},
    {"vector_multiply_values_into() without a destination", vector_multiply_values_into(&three, &three, NULL)},
    {"vector_multiply_values_into() of 3 and 2 values", vector_multiply_values_into(&three, &two, &three)},
    {"vector_multiply_values_into() of 3 values into 2", vector_multiply_values_into(&three, &three, &two)},
    {"vector_scale_into() without a vector", vector_scale_into(NULL, 4.5, &three)},
    {"vector_scale_into() without a destination", vector_scale_into(&three, 4.5, NULL)},
    {"vector_scale_into() of 3 values into 2", vector_scale_into(&three, 4.5, &two)},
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
    {"matrix_create_sum() without the first matrix", matrix_create_sum(NULL, &wide)},
    {"matrix_create_sum() without the second matrix", matrix_create_sum(&wide, NULL)},
    {"matrix_create_sum() with other rows", matrix_create_sum(&wide, &square)},
    {"matrix_create_sum() with other columns", matrix_create_sum(&wide, &narrow)},
    {"matrix_create_sum() of 2x3 and 3x2", matrix_create_sum(&wide, &high)},
    {"matrix_create_difference() without the first matrix", matrix_create_difference(NULL, &wide)},
    {"matrix_create_difference() without the second matrix", matrix_create_difference(&wide, NULL)},
    {"matrix_create_difference() with other rows", matrix_create_difference(&wide, &square)},
    {"matrix_create_difference() with other columns", matrix_create_difference(&wide, &narrow)},
    {"matrix_create_difference() of 2x3 and 3x2", matrix_create_difference(&wide, &high)},
    {"matrix_create_product() without the first matrix", matrix_create_product(NULL, &wide)},
    {"matrix_create_product() without the second matrix", matrix_create_product(&wide, NULL)},
    {"matrix_create_product() of 2x3 and 2x3", matrix_create_product(&wide, &wide)},
    {"matrix_create_scaled() without a matrix", matrix_create_scaled(NULL, 4.5)},
    {"matrix_create_transposed() without a matrix", matrix_create_transposed(NULL)},
    {"vector_create_matrix_product() without a matrix", vector_create_matrix_product(NULL, &three)},
    {"vector_create_matrix_product() without a vector", vector_create_matrix_product(&wide, NULL)},
    {"vector_create_matrix_product() of 2x3 and 2 values", vector_create_matrix_product(&wide, &two)},
    {"vector_create_matrix_product() of 2x2 and 3 values", vector_create_matrix_product(&narrow, &three)},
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
    {"matrix_add_into() without the first matrix", matrix_add_into(NULL, &wide, &wide)},
    {"matrix_add_into() without the second matrix", matrix_add_into(&wide, NULL, &wide)},
    {"matrix_add_into() without a destination", matrix_add_into(&wide, &wide, NULL)},
    {"matrix_add_into() with other rows", matrix_add_into(&wide, &square, &wide)},
    {"matrix_add_into() with other columns", matrix_add_into(&wide, &narrow, &wide)},
    {"matrix_add_into() into other rows", matrix_add_into(&wide, &wide, &square)},
    {"matrix_add_into() into other columns", matrix_add_into(&wide, &wide, &narrow)},
    {"matrix_add_into() of 2x3 and 3x2", matrix_add_into(&wide, &high, &wide)},
    {"matrix_add_into() of 2x3 into 3x2", matrix_add_into(&wide, &wide, &high)},
    {"matrix_subtract_into() without the first matrix", matrix_subtract_into(NULL, &wide, &wide)},
    {"matrix_subtract_into() without the second matrix", matrix_subtract_into(&wide, NULL, &wide)},
    {"matrix_subtract_into() without a destination", matrix_subtract_into(&wide, &wide, NULL)},
    {"matrix_subtract_into() with other rows", matrix_subtract_into(&wide, &square, &wide)},
    {"matrix_subtract_into() with other columns", matrix_subtract_into(&wide, &narrow, &wide)},
    {"matrix_subtract_into() into other rows", matrix_subtract_into(&wide, &wide, &square)},
    {"matrix_subtract_into() into other columns", matrix_subtract_into(&wide, &wide, &narrow)},
    {"matrix_subtract_into() of 2x3 and 3x2", matrix_subtract_into(&wide, &high, &wide)},
    {"matrix_subtract_into() of 2x3 into 3x2", matrix_subtract_into(&wide, &wide, &high)},
    {"matrix_scale_into() without a matrix", matrix_scale_into(NULL, 4.5, &wide)},
    {"matrix_scale_into() without a destination", matrix_scale_into(&wide, 4.5, NULL)},
    {"matrix_scale_into() into other rows", matrix_scale_into(&wide, 4.5, &square)},
    {"matrix_scale_into() into other columns", matrix_scale_into(&wide, 4.5, &narrow)},
    {"matrix_scale_into() of 2x3 into 3x2", matrix_scale_into(&wide, 4.5, &high)},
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
    {"matrix_multiply_into() without the first matrix", matrix_multiply_into(NULL, &square, &wide_dest)},
    {"matrix_multiply_into() without the second matrix", matrix_multiply_into(&wide, NULL, &wide_dest)},
    {"matrix_multiply_into() without a destination", matrix_multiply_into(&wide, &square, NULL)},
    {"matrix_multiply_into() of 2x3 and 2x3", matrix_multiply_into(&wide, &wide, &wide_dest)},
    {"matrix_multiply_into() of 2x2 and 3x3", matrix_multiply_into(&narrow, &square, &wide_dest)},
    {"matrix_multiply_into() of 2x3 and 3x3 into 3x3", matrix_multiply_into(&wide, &square, &square_dest)},
    {"matrix_multiply_into() of 2x3 and 3x3 into 2x2", matrix_multiply_into(&wide, &square, &narrow_dest)},
    {"matrix_multiply_into() of 2x3 and 3x3 into 3x2", matrix_multiply_into(&wide, &square, &high_dest)},
    {"matrix_multiply_vector_into() without a matrix", matrix_multiply_vector_into(NULL, &three, &two_dest)},
    {"matrix_multiply_vector_into() without a vector", matrix_multiply_vector_into(&wide, NULL, &two_dest)},
    {"matrix_multiply_vector_into() without a destination", matrix_multiply_vector_into(&wide, &three, NULL)},
    {"matrix_multiply_vector_into() of 2x3 and 2 values", matrix_multiply_vector_into(&wide, &two, &two_dest)},
    {"matrix_multiply_vector_into() of 2x2 and 3 values", matrix_multiply_vector_into(&narrow, &three, &two_dest)},
    {"matrix_multiply_vector_into() of 2x3 and 3 values into 3", matrix_multiply_vector_into(&wide, &three, &three_dest)},
    {"matrix_transpose_into() without a matrix", matrix_transpose_into(NULL, &high_dest)},
    {"matrix_transpose_into() without a destination", matrix_transpose_into(&wide, NULL)},
    {"matrix_transpose_into() of 2x3 into 2x3", matrix_transpose_into(&wide, &wide_dest)},
    {"matrix_transpose_into() of 2x3 into 3x3", matrix_transpose_into(&wide, &square_dest)},
    {"matrix_transpose_into() of 2x3 into 2x2", matrix_transpose_into(&wide, &narrow_dest)},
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
    {"matrix_copy_into() without a source", matrix_copy_into(NULL, &wide_copy)},
    {"matrix_copy_into() without a destination", matrix_copy_into(&wide, NULL)},
    {"matrix_copy_into() into other rows", matrix_copy_into(&wide, &square_copy)},
    {"matrix_copy_into() into other columns", matrix_copy_into(&wide, &narrow_copy)},
    {"matrix_copy_into() of 2x3 into 3x2", matrix_copy_into(&wide, &high_copy)},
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
    {"matrix_copy_array_into() without a matrix", matrix_copy_array_into(array, NULL, 2, 3)},
    {"matrix_copy_array_into() without an array", matrix_copy_array_into(NULL, &wide, 2, 3)},
    {"matrix_copy_array_into() with 0 rows", matrix_copy_array_into(array, &wide, 0, 3)},
    {"matrix_copy_array_into() with 0 columns", matrix_copy_array_into(array, &wide, 2, 0)},
    {"matrix_copy_array_into() with other rows", matrix_copy_array_into(array, &wide, 3, 3)},
    {"matrix_copy_array_into() with other columns", matrix_copy_array_into(array, &wide, 2, 2)},
    {"matrix_copy_array_into() of 2x3 with 3x2", matrix_copy_array_into(array, &wide, 3, 2)},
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
    {"matrix_create_copy() without a matrix", matrix_create_copy(NULL)},
    {"matrix_create_from_array() without an array", matrix_create_from_array(NULL, 2, 3)},
    {"matrix_create_from_array() with 0 rows", matrix_create_from_array(shared_values, 0, 3)},
    {"matrix_create_from_array() with 0 columns", matrix_create_from_array(shared_values, 2, 0)},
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
  failure_count += check_refused_joins();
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
