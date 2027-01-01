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
 * @file rounding_unit_tests.c
 * @brief The tests with numbers that round: the order of the calculations decides the last bits.
 *
 * Each expected value comes from a loop that does what the header promises, one value after the
 * other. The library works on several values at once, and has to give the same bits.
 */

#include <math.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <test.h>
#include "../include/matrixmath.h"
#include "rounding_unit_tests.h"
#include "test_checks.h"

/**
 * The rows of the first matrix.
 */
#define ROW_COUNT 5

/**
 * The columns of the first matrix, and the rows of the second one.
 */
#define INNER_COUNT 11

/**
 * The columns of the second matrix.
 */
#define COLUMN_COUNT 7

/**
 * The values of the larger of the two matrices.
 */
#define MOST_VALUES (INNER_COUNT * COLUMN_COUNT)

/**
 * The rows of the system that is factored and solved.
 */
#define UNKNOWN_COUNT 9

/**
 * The rows of the first matrix where each size is tried.
 */
#define FEW_ROWS 3

/**
 * The most products in one sum there.
 */
#define MOST_INNER 9

/**
 * The most columns of the product there.
 */
#define MOST_COLUMNS 41

/**
 * The room for the largest product, and for one row behind it that has to stay as it is.
 */
#define PRODUCT_ROOM ((FEW_ROWS + 1) * MOST_COLUMNS)

/**
 * Fill an array with numbers between -0.5 and 0.5 that a double can't hold exactly.
 *
 * @param double *values
 *   The array.
 * @param size_t count
 *   How many it has.
 * @param size_t step
 *   Which numbers: every step gives others. It isn't a multiple of 101.
 */
static void fill_with_fractions(double *values, size_t count, size_t step) {
  for (size_t i = 0; i < count; i++) {
    values[i] = ((double)((i + 1) * step % 101) / 101.0) - 0.5;
  }
}

/**
 * Add the products of two rows of numbers, from the first product to the last.
 *
 * @param const double *first
 *   The first numbers, which stand side by side.
 * @param const double *second
 *   The second numbers.
 * @param size_t second_step
 *   How far the second numbers stand from each other.
 * @param size_t count
 *   The number of products.
 *
 * @return double
 *   The sum.
 */
static double add_products(const double *first, const double *second, size_t second_step, size_t count) {
  double sum = 0.0;
  for (size_t k = 0; k < count; k++) {
    sum += first[k] * second[k * second_step];
  }
  return sum;
}

/**
 * Multiply two matrices, a matrix and a vector, and two vectors.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_products(void) {
  double a_values[ROW_COUNT * INNER_COUNT];
  double b_values[INNER_COUNT * COLUMN_COUNT];
  double product_values[ROW_COUNT * COLUMN_COUNT];
  double vector_values[ROW_COUNT];
  fill_with_fractions(a_values, ROW_COUNT * INNER_COUNT, 37);
  fill_with_fractions(b_values, INNER_COUNT * COLUMN_COUNT, 58);
  for (size_t row = 0; row < ROW_COUNT; row++) {
    const double *values = &a_values[row * INNER_COUNT];
    vector_values[row] = add_products(values, b_values, 1, INNER_COUNT);
    for (size_t column = 0; column < COLUMN_COUNT; column++) {
      product_values[row * COLUMN_COUNT + column] = add_products(values, &b_values[column], COLUMN_COUNT, INNER_COUNT);
    }
  }
  const struct matrix a = make_matrix(a_values, ROW_COUNT, INNER_COUNT);
  const struct matrix b = make_matrix(b_values, INNER_COUNT, COLUMN_COUNT);
  const struct vector first_row = make_vector(a_values, INNER_COUNT);
  const struct vector vector = make_vector(b_values, INNER_COUNT);
  const struct matrix expected = make_matrix(product_values, ROW_COUNT, COLUMN_COUNT);
  struct matrix *product = matrix_create_product(&a, &b);
  struct vector *vector_product = vector_create_matrix_product(&a, &vector);
  double dot_product = EARLIER_VALUE;
  enum matrix_status status = vector_dot_product(&first_row, &vector, &dot_product);
  size_t failure_count = check_matrix_values("matrix_create_product() of fractions", product, &expected);
  failure_count += check_vector_values("vector_create_matrix_product() of fractions", vector_product, vector_values, ROW_COUNT);
  failure_count += unit_test_report("vector_dot_product() of fractions", "returns MATRIX_OK", status == MATRIX_OK);
  failure_count += unit_test_value("vector_dot_product() of fractions", dot_product, vector_values[0]);
  matrix_destroy(&product);
  vector_destroy(&vector_product);
  return failure_count;
}

/**
 * Compare the product of two matrices with plain loops, for one size.
 *
 * @param size_t inner_count
 *   The columns of the first matrix, and the rows of the second one.
 * @param size_t column_count
 *   The columns of the second matrix.
 *
 * @return bool
 *   True when each value has the same bits, and the numbers behind the product are as before.
 */
static bool has_plain_bits(size_t inner_count, size_t column_count) {
  double a_values[FEW_ROWS * MOST_INNER];
  double b_values[MOST_INNER * MOST_COLUMNS];
  double product_values[PRODUCT_ROOM];
  double expected_values[PRODUCT_ROOM];
  fill_with_fractions(a_values, FEW_ROWS * MOST_INNER, 37);
  fill_with_fractions(b_values, MOST_INNER * MOST_COLUMNS, 58);
  fill_with_fractions(product_values, PRODUCT_ROOM, 19);
  fill_with_fractions(expected_values, PRODUCT_ROOM, 19);
  for (size_t row = 0; row < FEW_ROWS; row++) {
    for (size_t column = 0; column < column_count; column++) {
      expected_values[(row * column_count) + column] = add_products(&a_values[row * inner_count], &b_values[column], column_count, inner_count);
    }
  }
  const struct matrix a = make_matrix(a_values, FEW_ROWS, inner_count);
  const struct matrix b = make_matrix(b_values, inner_count, column_count);
  struct matrix product = make_matrix(product_values, FEW_ROWS, column_count);
  enum matrix_status status = matrix_multiply_into(&a, &b, &product);
  return status == MATRIX_OK && unit_test_are_same_numbers(product_values, expected_values, PRODUCT_ROOM);
}

/**
 * Multiply matrices of every size up to MOST_INNER and MOST_COLUMNS. The library adds several rows
 * and columns at once, so the sizes reach over the end of each group. There is one line for each
 * number of columns.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_sizes_of_products(void) {
  size_t failure_count = 0;
  for (size_t column_count = 1; column_count <= MOST_COLUMNS; column_count++) {
    size_t right_count = 0;
    for (size_t inner_count = 1; inner_count <= MOST_INNER; inner_count++) {
      right_count += has_plain_bits(inner_count, column_count);
    }
    char name[NAME_SIZE];
    (void)snprintf(name, sizeof(name), "gives the bits of plain loops for 1 to %d products in a sum, and columns: %zu", MOST_INNER, column_count); // It always fits.
    failure_count += unit_test_report("matrix_multiply_into()", name, right_count == MOST_INNER);
  }
  return failure_count;
}

/**
 * The results of the operations that calculate each value for itself.
 */
struct single_results {

  /**
   * The sums.
   *
   * @var double sums[MOST_VALUES].
   */
  double sums[MOST_VALUES];

  /**
   * The differences.
   *
   * @var double differences[MOST_VALUES].
   */
  double differences[MOST_VALUES];

  /**
   * The products.
   *
   * @var double products[MOST_VALUES].
   */
  double products[MOST_VALUES];

  /**
   * The products with a tenth.
   *
   * @var double tenths[MOST_VALUES].
   */
  double tenths[MOST_VALUES];
};

/**
 * Compare the operations with two vectors, and with a vector and a number.
 *
 * @param const struct vector *a
 *   The first vector, with MOST_VALUES values.
 * @param const struct vector *b
 *   The second vector.
 * @param const struct single_results *expected
 *   The right results.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_vectors(const struct vector *a, const struct vector *b, const struct single_results *expected) {
  struct vector *sums = vector_create_sum(a, b);
  struct vector *differences = vector_create_difference(a, b);
  struct vector *products = vector_create_value_products(a, b);
  struct vector *tenths = vector_create_scaled(a, 0.1);
  size_t failure_count = check_vector_values("vector_create_sum() of fractions", sums, expected->sums, MOST_VALUES);
  failure_count += check_vector_values("vector_create_difference() of fractions", differences, expected->differences, MOST_VALUES);
  failure_count += check_vector_values("vector_create_value_products() of fractions", products, expected->products, MOST_VALUES);
  failure_count += check_vector_values("vector_create_scaled() of fractions", tenths, expected->tenths, MOST_VALUES);
  vector_destroy(&sums);
  vector_destroy(&differences);
  vector_destroy(&products);
  vector_destroy(&tenths);
  return failure_count;
}

/**
 * Calculate each value for itself, with vectors and with matrices.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_single_values(void) {
  double a_values[MOST_VALUES];
  double b_values[MOST_VALUES];
  struct single_results results;
  fill_with_fractions(a_values, MOST_VALUES, 23);
  fill_with_fractions(b_values, MOST_VALUES, 77);
  for (size_t i = 0; i < MOST_VALUES; i++) {
    results.sums[i] = a_values[i] + b_values[i];
    results.differences[i] = a_values[i] - b_values[i];
    results.products[i] = a_values[i] * b_values[i];
    results.tenths[i] = a_values[i] * 0.1;
  }
  const struct vector a = make_vector(a_values, MOST_VALUES);
  const struct vector b = make_vector(b_values, MOST_VALUES);
  size_t failure_count = check_vectors(&a, &b, &results);
  const struct matrix first = make_matrix(a_values, INNER_COUNT, COLUMN_COUNT);
  const struct matrix second = make_matrix(b_values, INNER_COUNT, COLUMN_COUNT);
  const struct matrix expected_sums = make_matrix(results.sums, INNER_COUNT, COLUMN_COUNT);
  const struct matrix expected_differences = make_matrix(results.differences, INNER_COUNT, COLUMN_COUNT);
  const struct matrix expected_tenths = make_matrix(results.tenths, INNER_COUNT, COLUMN_COUNT);
  struct matrix *sums = matrix_create_sum(&first, &second);
  struct matrix *differences = matrix_create_difference(&first, &second);
  struct matrix *tenths = matrix_create_scaled(&first, 0.1);
  failure_count += check_matrix_values("matrix_create_sum() of fractions", sums, &expected_sums);
  failure_count += check_matrix_values("matrix_create_difference() of fractions", differences, &expected_differences);
  failure_count += check_matrix_values("matrix_create_scaled() of fractions", tenths, &expected_tenths);
  matrix_destroy(&sums);
  matrix_destroy(&differences);
  matrix_destroy(&tenths);
  return failure_count;
}

/**
 * Factor a matrix with the formulas of the header: each product is subtracted alone, from the
 * first to the last.
 *
 * @param const double *a
 *   The matrix, with UNKNOWN_COUNT rows and columns.
 * @param double *factor
 *   The place for the factor.
 */
static void factor_by_hand(const double *a, double *factor) {
  for (size_t i = 0; i < UNKNOWN_COUNT; i++) {
    for (size_t j = 0; j < UNKNOWN_COUNT; j++) {
      double rest = a[i * UNKNOWN_COUNT + j];
      for (size_t k = 0; k < j; k++) {
        rest -= factor[i * UNKNOWN_COUNT + k] * factor[j * UNKNOWN_COUNT + k];
      }
      double value = (i == j) ? sqrt(rest) : rest / factor[j * UNKNOWN_COUNT + j];
      factor[i * UNKNOWN_COUNT + j] = (j > i) ? 0.0 : value;
    }
  }
}

/**
 * Solve a system with the formulas of the header: first L * y = b from the first row down, then
 * L^T * x = y from the last row up.
 *
 * @param const double *factor
 *   The factor L, with UNKNOWN_COUNT rows and columns.
 * @param const double *b
 *   The right-hand side.
 * @param double *x
 *   The place for the solution.
 */
static void solve_by_hand(const double *factor, const double *b, double *x) {
  for (size_t i = 0; i < UNKNOWN_COUNT; i++) {
    double rest = b[i];
    for (size_t k = 0; k < i; k++) {
      rest -= factor[i * UNKNOWN_COUNT + k] * x[k];
    }
    x[i] = rest / factor[i * UNKNOWN_COUNT + i];
  }
  for (size_t left_count = UNKNOWN_COUNT; left_count > 0; left_count--) {
    size_t i = left_count - 1;
    double rest = x[i];
    for (size_t k = left_count; k < UNKNOWN_COUNT; k++) {
      rest -= factor[k * UNKNOWN_COUNT + i] * x[k];
    }
    x[i] = rest / factor[i * UNKNOWN_COUNT + i];
  }
}

/**
 * Factor a symmetric matrix of fractions whose diagonal is large enough, and solve a system.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_cholesky(void) {
  double fractions[UNKNOWN_COUNT * UNKNOWN_COUNT];
  double a_values[UNKNOWN_COUNT * UNKNOWN_COUNT];
  double b_values[UNKNOWN_COUNT];
  double expected_factor[UNKNOWN_COUNT * UNKNOWN_COUNT] = {0.0};
  double expected_solution[UNKNOWN_COUNT];
  double solution_values[UNKNOWN_COUNT];
  fill_with_fractions(fractions, UNKNOWN_COUNT * UNKNOWN_COUNT, 61);
  fill_with_fractions(b_values, UNKNOWN_COUNT, 19);
  for (size_t i = 0; i < UNKNOWN_COUNT; i++) {
    for (size_t j = 0; j < UNKNOWN_COUNT; j++) {
      double sum = fractions[i * UNKNOWN_COUNT + j] + fractions[j * UNKNOWN_COUNT + i];
      a_values[i * UNKNOWN_COUNT + j] = (i == j) ? 3.1 + sum : sum;
    }
  }
  factor_by_hand(a_values, expected_factor);
  solve_by_hand(expected_factor, b_values, expected_solution);
  struct matrix matrix = make_matrix(a_values, UNKNOWN_COUNT, UNKNOWN_COUNT);
  const struct matrix expected = make_matrix(expected_factor, UNKNOWN_COUNT, UNKNOWN_COUNT);
  const struct vector b = make_vector(b_values, UNKNOWN_COUNT);
  struct vector solution = make_vector(solution_values, UNKNOWN_COUNT);
  enum matrix_status factor_status = matrix_cholesky_into(&matrix, &matrix);
  enum matrix_status solve_status = matrix_cholesky_solve_into(&matrix, &b, &solution);
  size_t failure_count = unit_test_report("a system of fractions", "has a factor and a solution", factor_status == MATRIX_OK && solve_status == MATRIX_OK);
  failure_count += check_matrix_values("the factor of a matrix of fractions", &matrix, &expected);
  failure_count += check_vector_values("the solution of a system of fractions", &solution, expected_solution, UNKNOWN_COUNT);
  return failure_count;
}

/** {@inheritdoc} */
size_t run_rounding_unit_tests(void) {
  size_t failure_count = check_products();
  failure_count += check_sizes_of_products();
  failure_count += check_single_values();
  failure_count += check_cholesky();
  return failure_count;
}
