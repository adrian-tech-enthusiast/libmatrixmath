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
 * @file matrix_operation_unit_tests.c
 * @brief The tests of what is calculated with matrices.
 */

#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <test.h>
#include "../include/matrixmath.h"
#include "matrix_operation_unit_tests.h"
#include "test_checks.h"

/**
 * The most values that a matrix here has.
 */
#define MOST_VALUES 18

/**
 * A matrix that stands in a table.
 */
struct table {

  /**
   * The number of rows.
   *
   * @var size_t row_count.
   */
  size_t row_count;

  /**
   * The number of columns.
   *
   * @var size_t column_count.
   */
  size_t column_count;

  /**
   * The values, row after row.
   *
   * @var double values[MOST_VALUES].
   */
  double values[MOST_VALUES];
};

/**
 * An operation with two matrices that returns a new one.
 */
struct result_case {

  /**
   * The name of the check.
   *
   * @var const char *name.
   */
  const char *name;

  /**
   * The operation.
   *
   * @var struct matrix* (*operation)(const struct matrix *, const struct matrix *).
   */
  struct matrix* (*operation)(const struct matrix *, const struct matrix *);

  /**
   * The first matrix.
   *
   * @var struct table a.
   */
  struct table a;

  /**
   * The second matrix.
   *
   * @var struct table b.
   */
  struct table b;

  /**
   * The result.
   *
   * @var struct table expected.
   */
  struct table expected;
};

/**
 * The operations that return a new matrix.
 */
static const struct result_case result_cases[] = {
  {"matrix_create_sum()", matrix_create_sum, {2, 3, {4.5, 9.0, 13.5, 22.5, 27.0, 31.5}}, {2, 3, {12.0, 20.0, 3.0, 45.0, 6.0, 9.0}}, {2, 3, {16.5, 29.0, 16.5, 67.5, 33.0, 40.5}}},
  {"matrix_create_sum() of one column", matrix_create_sum, {3, 1, {-6.0, 175.0, 133.0}}, {3, 1, {1.0, 2.0, 3.0}}, {3, 1, {-5.0, 177.0, 136.0}}},
  {"matrix_create_sum() of zeros", matrix_create_sum, {3, 3, {0.0}}, {3, 3, {0.0}}, {3, 3, {0.0}}},
  {"matrix_create_difference()", matrix_create_difference, {2, 3, {16.5, 29.0, 16.5, 67.5, 33.0, 40.5}}, {2, 3, {12.0, 20.0, 3.0, 45.0, 6.0, 9.0}}, {2, 3, {4.5, 9.0, 13.5, 22.5, 27.0, 31.5}}},
  {"matrix_create_difference() of zeros", matrix_create_difference, {3, 3, {0.0}}, {3, 3, {0.0}}, {3, 3, {0.0}}},
  {"matrix_create_product() of 2x2 and 2x3", matrix_create_product, {2, 2, {1.0, 1.0, 2.0, 2.0}}, {2, 3, {1.0, 1.0, 1.0, 2.0, 2.0, 2.0}}, {2, 3, {3.0, 3.0, 3.0, 6.0, 6.0, 6.0}}},
  {"matrix_create_product() of 3x3 and 3x3", matrix_create_product, {3, 3, {4.5, 9.0, 13.5, 22.5, 27.0, 31.5, 40.5, 45.0, 49.5}}, {3, 3, {12.0, 20.0, 3.0, 45.0, 6.0, 9.0, 9.0, 5.0, 11.0}}, {3, 3, {580.5, 211.5, 243.0, 1768.5, 769.5, 657.0, 2956.5, 1327.5, 1071.0}}},
  {"matrix_create_product() of 3x6 and 6x1", matrix_create_product, {3, 6, {0.0, 0.0, 0.0, 0.0, 0.0, -1.0, 5.0, 6.0, 7.0, 8.0, 9.0, 10.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0}}, {6, 1, {1.0, 2.0, 3.0, 4.0, 5.0, 6.0}}, {3, 1, {-6.0, 175.0, 133.0}}},
};

/**
 * Check the operations that return a new matrix.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_results(void) {
  size_t failure_count = 0;
  for (size_t i = 0; i < sizeof(result_cases) / sizeof(result_cases[0]); i++) {
    struct result_case test = result_cases[i];
    const struct matrix a = make_matrix(test.a.values, test.a.row_count, test.a.column_count);
    const struct matrix b = make_matrix(test.b.values, test.b.row_count, test.b.column_count);
    const struct matrix expected = make_matrix(test.expected.values, test.expected.row_count, test.expected.column_count);
    struct matrix *result = test.operation(&a, &b);
    failure_count += check_matrix_values(test.name, result, &expected);
    matrix_destroy(&result);
  }
  return failure_count;
}

/**
 * An operation with two matrices that writes into a matrix of the caller. The
 * operands are [1, 2, 3; 4, 5, 6] and [10, 20, 30; 40, 50, 60].
 */
struct destination_case {

  /**
   * The name of the function.
   *
   * @var const char *name.
   */
  const char *name;

  /**
   * The operation.
   *
   * @var enum matrix_status (*operation)(const struct matrix *, const struct matrix *,
   *   struct matrix *).
   */
  enum matrix_status (*operation)(const struct matrix *, const struct matrix *, struct matrix *);

  /**
   * The result.
   *
   * @var struct table expected.
   */
  struct table expected;
};

/**
 * The operations that write into a matrix of the caller.
 */
static const struct destination_case destination_cases[] = {
  {"matrix_add_into()", matrix_add_into, {2, 3, {11.0, 22.0, 33.0, 44.0, 55.0, 66.0}}},
  {"matrix_subtract_into()", matrix_subtract_into, {2, 3, {-9.0, -18.0, -27.0, -36.0, -45.0, -54.0}}},
};

/**
 * Check one operation with three destinations: a matrix of its own, the first
 * operand and the second one.
 *
 * @param struct destination_case test
 *   The operation.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_three_destinations(struct destination_case test) {
  static const char *const places[] = {"a matrix of its own", "the first operand", "the second operand"};
  const struct matrix expected = make_matrix(test.expected.values, test.expected.row_count, test.expected.column_count);
  size_t failure_count = 0;
  for (size_t i = 0; i < 3; i++) {
    struct table tables[] = {{2, 3, {EARLIER_VALUE}}, {2, 3, {1.0, 2.0, 3.0, 4.0, 5.0, 6.0}}, {2, 3, {10.0, 20.0, 30.0, 40.0, 50.0, 60.0}}};
    const struct matrix a = make_matrix(tables[1].values, tables[1].row_count, tables[1].column_count);
    const struct matrix b = make_matrix(tables[2].values, tables[2].row_count, tables[2].column_count);
    struct matrix dest = make_matrix(tables[i].values, tables[i].row_count, tables[i].column_count);
    enum matrix_status result = test.operation(&a, &b, &dest);
    char name[NAME_SIZE];
    (void)snprintf(name, sizeof(name), "%s into %s", test.name, places[i]); // A name that is cut still names the function.
    failure_count += unit_test_report(name, "returns MATRIX_OK", result == MATRIX_OK);
    failure_count += check_matrix_values(name, &dest, &expected);
  }
  return failure_count;
}

/**
 * Check the operations that write into a matrix of the caller.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_destinations(void) {
  size_t failure_count = 0;
  for (size_t i = 0; i < sizeof(destination_cases) / sizeof(destination_cases[0]); i++) {
    failure_count += check_three_destinations(destination_cases[i]);
  }
  return failure_count;
}

/**
 * Multiply a matrix by a number: into a new matrix, into another one and into
 * itself.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_scalar_products(void) {
  struct table table = {2, 3, {1.0, 2.0, 3.0, 5.0, 6.0, 7.0}};
  struct table dest_table = {2, 3, {EARLIER_VALUE}};
  struct table expected_table = {2, 3, {4.5, 9.0, 13.5, 22.5, 27.0, 31.5}};
  struct matrix matrix = make_matrix(table.values, table.row_count, table.column_count);
  struct matrix dest = make_matrix(dest_table.values, dest_table.row_count, dest_table.column_count);
  const struct matrix expected = make_matrix(expected_table.values, expected_table.row_count, expected_table.column_count);
  struct matrix *result = matrix_create_scaled(&matrix, 4.5);
  size_t failure_count = check_matrix_values("matrix_create_scaled()", result, &expected);
  matrix_destroy(&result);
  enum matrix_status dest_result = matrix_scale_into(&matrix, 4.5, &dest);
  enum matrix_status own_result = matrix_scale_into(&matrix, 4.5, &matrix);
  failure_count += unit_test_report("matrix_scale_into(), also into its operand,", "returns MATRIX_OK", dest_result == MATRIX_OK && own_result == MATRIX_OK);
  failure_count += check_matrix_values("matrix_scale_into() into a matrix of its own", &dest, &expected);
  failure_count += check_matrix_values("matrix_scale_into() into its operand", &matrix, &expected);
  return failure_count;
}

/**
 * Multiply a matrix of zeros by a number.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_scalar_product_of_zeros(void) {
  struct table zeros = {3, 3, {0.0}};
  const struct matrix matrix = make_matrix(zeros.values, zeros.row_count, zeros.column_count);
  struct matrix *result = matrix_create_scaled(&matrix, 4.5);
  size_t failure_count = check_matrix_values("matrix_create_scaled() of zeros", result, &matrix);
  matrix_destroy(&result);
  return failure_count;
}

/**
 * Multiply a matrix of 3 rows and 6 columns by a vector.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_product_with_vector(void) {
  struct table table = {3, 6, {1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 2.0, 2.0, 2.0, 2.0, 2.0, 2.0, 3.0, 3.0, 3.0, 3.0, 3.0, 3.0}};
  double values[] = {1.0, 2.0, 3.0, 4.0, 5.0, 6.0};
  const double expected[] = {21.0, 42.0, 63.0};
  const struct matrix matrix = make_matrix(table.values, table.row_count, table.column_count);
  const struct vector vector = {.items = values, .count = 6};
  struct vector *product = vector_create_matrix_product(&matrix, &vector);
  size_t failure_count = check_vector_values("vector_create_matrix_product() of 3x6 and 6 values", product, expected, 3);
  vector_destroy(&product);
  return failure_count;
}

/**
 * Write two products and a transposed matrix into objects of the caller, in which other
 * values stand before.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_own_destinations(void) {
  double a_values[] = {1.0, 2.0, 3.0, 4.0, 5.0, 6.0};
  double b_values[] = {1.0, 0.0, 2.0, 1.0, 0.0, 3.0};
  double pair[] = {10.0, 100.0};
  double values[][6] = {{EARLIER_VALUE, EARLIER_VALUE, EARLIER_VALUE, EARLIER_VALUE}, {EARLIER_VALUE, EARLIER_VALUE, EARLIER_VALUE}, {EARLIER_VALUE, EARLIER_VALUE, EARLIER_VALUE, EARLIER_VALUE, EARLIER_VALUE, EARLIER_VALUE}};
  double product_values[] = {5.0, 11.0, 14.0, 23.0};
  const double vector_values[] = {210.0, 430.0, 650.0};
  double transposed_values[] = {1.0, 4.0, 2.0, 5.0, 3.0, 6.0};
  const struct matrix wide = make_matrix(a_values, 2, 3);
  const struct matrix high_b = make_matrix(b_values, 3, 2);
  const struct matrix high_a = make_matrix(a_values, 3, 2);
  const struct vector vector = make_vector(pair, 2);
  struct matrix product = make_matrix(values[0], 2, 2);
  struct vector vector_product = make_vector(values[1], 3);
  struct matrix transposed = make_matrix(values[2], 3, 2);
  const struct matrix expected_product = make_matrix(product_values, 2, 2);
  const struct matrix expected_transposed = make_matrix(transposed_values, 3, 2);
  enum matrix_status product_result = matrix_multiply_into(&wide, &high_b, &product);
  enum matrix_status vector_result = matrix_multiply_vector_into(&high_a, &vector, &vector_product);
  enum matrix_status transposed_result = matrix_transpose_into(&wide, &transposed);
  size_t failure_count = unit_test_report("matrix_multiply_into()", "returns MATRIX_OK", product_result == MATRIX_OK);
  failure_count += check_matrix_values("matrix_multiply_into() of 2x3 and 3x2", &product, &expected_product);
  failure_count += unit_test_report("matrix_multiply_vector_into()", "returns MATRIX_OK", vector_result == MATRIX_OK);
  failure_count += check_vector_values("matrix_multiply_vector_into() of 3x2 and 2 values", &vector_product, vector_values, 3);
  failure_count += unit_test_report("matrix_transpose_into()", "returns MATRIX_OK", transposed_result == MATRIX_OK);
  failure_count += check_matrix_values("matrix_transpose_into() of 2x3", &transposed, &expected_transposed);
  return failure_count;
}

/**
 * Multiply -0 and 1. The product is -0, and it is added to the 0 with which each sum begins.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_sign_of_zero(void) {
  double minus_zero = -0.0;
  double one = 1.0;
  double results[] = {EARLIER_VALUE, EARLIER_VALUE, EARLIER_VALUE};
  const struct matrix matrix = make_matrix(&minus_zero, 1, 1);
  const struct matrix factor = make_matrix(&one, 1, 1);
  const struct vector first = make_vector(&minus_zero, 1);
  const struct vector second = make_vector(&one, 1);
  struct matrix product = make_matrix(&results[0], 1, 1);
  struct vector vector_product = make_vector(&results[1], 1);
  enum matrix_status product_status = matrix_multiply_into(&matrix, &factor, &product);
  enum matrix_status vector_status = matrix_multiply_vector_into(&matrix, &second, &vector_product);
  enum matrix_status dot_status = vector_dot_product(&first, &second, &results[2]);
  bool are_done = product_status == MATRIX_OK && vector_status == MATRIX_OK && dot_status == MATRIX_OK;
  size_t plus_count = 0;
  for (size_t i = 0; i < 3; i++) {
    plus_count += results[i] == 0.0 && !signbit(results[i]);
  }
  return unit_test_report("the three sums of the product of -0 and 1", "are 0, and not -0", are_done && plus_count == 3);
}

/**
 * Multiply with two rows whose sums depend on the order of the additions, because 1e16 + 1
 * is rounded to 1e16. From the first product to the last, the sums are 1 and 0. The other
 * way round, they are 0 and 1.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_order_of_additions(void) {
  double values[] = {1e16, -1e16, 1.0, 1.0, 1e16, -1e16};
  double ones[] = {1.0, 1.0, 1.0};
  double sums[] = {1.0, 0.0};
  const struct matrix rows = make_matrix(values, 2, 3);
  const struct matrix column = make_matrix(ones, 3, 1);
  const struct vector vector = make_vector(ones, 3);
  const struct matrix expected = make_matrix(sums, 2, 1);
  struct matrix *matrix_product = matrix_create_product(&rows, &column);
  struct vector *vector_product = vector_create_matrix_product(&rows, &vector);
  size_t failure_count = check_matrix_values("the sums of matrix_create_product() from the first product to the last", matrix_product, &expected);
  failure_count += check_vector_values("the sums of vector_create_matrix_product() from the first product to the last", vector_product, sums, 2);
  matrix_destroy(&matrix_product);
  vector_destroy(&vector_product);
  return failure_count;
}

/**
 * Transpose a matrix of 2 rows and 3 columns.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_transposition(void) {
  struct table table = {2, 3, {1.0, 2.0, 3.0, 4.0, 5.0, 6.0}};
  struct table expected_table = {3, 2, {1.0, 4.0, 2.0, 5.0, 3.0, 6.0}};
  const struct matrix matrix = make_matrix(table.values, table.row_count, table.column_count);
  const struct matrix expected = make_matrix(expected_table.values, expected_table.row_count, expected_table.column_count);
  struct matrix *transposed = matrix_create_transposed(&matrix);
  size_t failure_count = check_matrix_values("matrix_create_transposed()", transposed, &expected);
  matrix_destroy(&transposed);
  return failure_count;
}

/** {@inheritdoc} */
size_t run_matrix_operation_unit_tests(void) {
  size_t failure_count = check_results();
  failure_count += check_destinations();
  failure_count += check_scalar_products();
  failure_count += check_scalar_product_of_zeros();
  failure_count += check_product_with_vector();
  failure_count += check_own_destinations();
  failure_count += check_sign_of_zero();
  failure_count += check_order_of_additions();
  failure_count += check_transposition();
  return failure_count;
}
