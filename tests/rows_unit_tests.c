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
 * @file rows_unit_tests.c
 * @brief The tests of the sums over the rows of a table.
 */

#include <math.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <test.h>
#include <test_arrays.h>
#include "../include/matrixmath.h"
#include "../include/matrixmath_rows.h"
#include "rows_unit_tests.h"
#include "test_checks.h"

/**
 * The largest table: two groups of 32 rows and some more, and two blocks of 16 columns and some
 * more.
 */
#define MOST_ROWS 70
#define MOST_COLUMNS 35

/**
 * The room for the sums of the largest table, and for one more row, which no function may change.
 */
#define MOST_SUMS (MOST_COLUMNS * (MOST_COLUMNS + 1))

/**
 * One of the three sums.
 */
struct rows_case {

  /**
   * The name of the function, with its parentheses.
   *
   * @var const char *name.
   */
  const char *name;

  /**
   * The function.
   *
   * @var enum matrix_status (*calculate)(const struct matrix_rows *rows, const double *numbers,
   *   double *sums).
   */
  enum matrix_status (*calculate)(const struct matrix_rows *rows, const double *numbers, double *sums);

  /**
   * The plain loop that gives the same bits.
   *
   * @var void (*calculate_plainly)(const struct matrix_rows *rows, const double *numbers,
   *   double *sums).
   */
  void (*calculate_plainly)(const struct matrix_rows *rows, const double *numbers, double *sums);

  /**
   * True when the numbers are one for each column. False when they are one for each row.
   *
   * @var bool has_number_per_column.
   */
  bool has_number_per_column;

  /**
   * The number of sums of 3 rows with 2 columns.
   *
   * @var size_t small_sum_count.
   */
  size_t small_sum_count;
};

/**
 * A call that one of the functions has to refuse.
 */
struct rows_call {

  /**
   * What is wrong with it, such as "without rows".
   *
   * @var const char *name.
   */
  const char *name;

  /**
   * The rows, or NULL.
   *
   * @var const struct matrix_rows *rows.
   */
  const struct matrix_rows *rows;

  /**
   * The vector or the factors, or NULL.
   *
   * @var const double *numbers.
   */
  const double *numbers;

  /**
   * The place for the sums, or NULL.
   *
   * @var double *sums.
   */
  double *sums;
};

/**
 * Multiply each row by a vector, one product after the other.
 *
 * @param const struct matrix_rows *rows
 *   The rows.
 * @param const double *vector
 *   The vector.
 * @param double *products
 *   The place for the products.
 */
static void multiply_plainly(const struct matrix_rows *rows, const double *vector, double *products) {
  for (size_t row = 0; row < rows->row_count; row++) {
    double sum = 0.0;
    for (size_t i = 0; i < rows->column_count; i++) {
      double product = rows->values[(row * rows->column_count) + i] * vector[i];
      sum += product;
    }
    products[row] = sum;
  }
}

/**
 * Add the multiples of the rows, one product after the other.
 *
 * @param const struct matrix_rows *rows
 *   The rows.
 * @param const double *factors
 *   The factors.
 * @param double *sums
 *   The sums.
 */
static void add_multiples_plainly(const struct matrix_rows *rows, const double *factors, double *sums) {
  for (size_t row = 0; row < rows->row_count; row++) {
    for (size_t i = 0; i < rows->column_count; i++) {
      double product = factors[row] * rows->values[(row * rows->column_count) + i];
      sums[i] += product;
    }
  }
}

/**
 * Add the squares of the rows, one product after the other.
 *
 * @param const struct matrix_rows *rows
 *   The rows.
 * @param const double *factors
 *   The factors.
 * @param double *sums
 *   The sums.
 */
static void add_squares_plainly(const struct matrix_rows *rows, const double *factors, double *sums) {
  for (size_t row = 0; row < rows->row_count; row++) {
    const double *values = &rows->values[row * rows->column_count];
    for (size_t i = 0; i < rows->column_count; i++) {
      for (size_t j = 0; j <= i; j++) {
        double multiple = factors[row] * values[j];
        double product = multiple * values[i];
        sums[(i * rows->column_count) + j] += product;
      }
    }
  }
}

/**
 * The three sums.
 */
static const struct rows_case rows_cases[] = {
  {"matrix_rows_multiply_vector_into()", matrix_rows_multiply_vector_into, multiply_plainly, true, 3},
  {"matrix_rows_add_multiples()", matrix_rows_add_multiples, add_multiples_plainly, false, 2},
  {"matrix_rows_add_squares()", matrix_rows_add_squares, add_squares_plainly, false, 4},
};

/**
 * The number of sums.
 */
#define CASE_COUNT (sizeof(rows_cases) / sizeof(rows_cases[0]))

/**
 * Fill an array with numbers that no double holds exactly, above 0 and below. So each addition
 * rounds, and another order gives other bits.
 *
 * @param double *values
 *   The array.
 * @param size_t count
 *   The number of values.
 * @param size_t step
 *   Another step gives other numbers.
 */
static void fill_with_fractions(double *values, size_t count, size_t step) {
  for (size_t i = 0; i < count; i++) {
    size_t place = ((i * step) + 11) % 101;
    values[i] = ((double)place - 49.0) / 7.0;
  }
}

/**
 * Compare a function with its plain loop, for one size of the table.
 *
 * @param const struct rows_case *test
 *   The function.
 * @param size_t row_count
 *   The number of rows.
 * @param size_t column_count
 *   The number of columns.
 *
 * @return bool
 *   True when the sums have the same bits, and everything behind them is as before.
 */
static bool has_plain_bits(const struct rows_case *test, size_t row_count, size_t column_count) {
  static double values[MOST_ROWS * MOST_COLUMNS];
  double numbers[MOST_ROWS];
  double sums[MOST_SUMS];
  double expected_sums[MOST_SUMS];
  fill_with_fractions(values, MOST_ROWS * MOST_COLUMNS, 37);
  fill_with_fractions(numbers, MOST_ROWS, 13);
  fill_with_fractions(sums, MOST_SUMS, 29);
  fill_with_fractions(expected_sums, MOST_SUMS, 29);
  const struct matrix_rows rows = {.values = values, .row_count = row_count, .column_count = column_count};
  test->calculate_plainly(&rows, numbers, expected_sums);
  enum matrix_status status = test->calculate(&rows, numbers, sums);
  return status == MATRIX_OK && unit_test_are_same_numbers(sums, expected_sums, MOST_SUMS);
}

/**
 * Compare a function with its plain loop, for tables of up to MOST_ROWS rows and MOST_COLUMNS
 * columns. There is one line for each number of columns.
 *
 * @param const struct rows_case *test
 *   The function.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_plain_bits(const struct rows_case *test) {
  size_t failure_count = 0;
  for (size_t column_count = 1; column_count <= MOST_COLUMNS; column_count++) {
    size_t right_count = 0;
    for (size_t row_count = 1; row_count <= MOST_ROWS; row_count++) {
      right_count += has_plain_bits(test, row_count, column_count);
    }
    char name[NAME_SIZE];
    (void)snprintf(name, sizeof(name), "gives the bits of a plain loop for 1 to %d rows, and columns: %zu", MOST_ROWS, column_count);
    failure_count += unit_test_report(test->name, name, right_count == MOST_ROWS);
  }
  return failure_count;
}

/**
 * Add up a table in two blocks, cut behind each row, and compare the sums with those of one call.
 *
 * @param const struct rows_case *test
 *   The function.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_two_blocks(const struct rows_case *test) {
  double values[MOST_ROWS * 3];
  double factors[MOST_ROWS];
  double expected_sums[9] = {0.0};
  fill_with_fractions(values, MOST_ROWS * 3, 37);
  fill_with_fractions(factors, MOST_ROWS, 13);
  const struct matrix_rows rows = {.values = values, .row_count = MOST_ROWS, .column_count = 3};
  enum matrix_status status = test->calculate(&rows, factors, expected_sums);
  size_t right_count = (status == MATRIX_OK);
  for (size_t cut = 1; cut < MOST_ROWS; cut++) {
    double sums[9] = {0.0};
    const struct matrix_rows first = {.values = values, .row_count = cut, .column_count = 3};
    const struct matrix_rows second = {.values = &values[cut * 3], .row_count = MOST_ROWS - cut, .column_count = 3};
    enum matrix_status first_status = test->calculate(&first, factors, sums);
    enum matrix_status second_status = test->calculate(&second, &factors[cut], sums);
    right_count += first_status == MATRIX_OK && second_status == MATRIX_OK && unit_test_are_same_numbers(sums, expected_sums, 9);
  }
  return unit_test_report(test->name, "gives the same bits in two blocks as in one", right_count == MOST_ROWS);
}

/**
 * Fit a line through four points, with the sums of squares and the Cholesky functions. The values
 * above the diagonal are no numbers, so the test fails when one of the functions uses them.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_fit(void) {
  const double points[] = {1.0, 1.0, 1.0, 2.0, 1.0, 3.0, 1.0, 4.0};
  const double heights[] = {3.1, 4.9, 7.2, 8.8};
  const double weights[] = {1.0, 1.0, 1.0, 1.0};
  const struct matrix_rows rows = {.values = points, .row_count = 4, .column_count = 2};
  double squares[] = {0.0, (double)NAN, 0.0, 0.0};
  double products[] = {0.0, 0.0};
  double line[] = {0.0, 0.0};
  enum matrix_status squares_status = matrix_rows_add_squares(&rows, weights, squares);
  enum matrix_status products_status = matrix_rows_add_multiples(&rows, heights, products);
  size_t failure_count = unit_test_report("the sums for a line", "are there", squares_status == MATRIX_OK && products_status == MATRIX_OK);
  struct matrix factor = make_matrix(squares, 2, 2);
  const struct vector right_side = make_vector(products, 2);
  struct vector solution = make_vector(line, 2);
  enum matrix_status factor_status = matrix_cholesky_into(&factor, &factor);
  enum matrix_status solve_status = matrix_cholesky_solve_into(&factor, &right_side, &solution);
  failure_count += unit_test_report("the sums for a line", "have a solution", factor_status == MATRIX_OK && solve_status == MATRIX_OK);
  const double expected_line[] = {1.15, 1.94};
  struct unit_test_tolerance tolerance = unit_test_within(1e-12);
  return failure_count + unit_test_close_array("the line through four points", tolerance, line, expected_line, 2);
}

/**
 * Make each call that a function refuses, and look whether it has written something.
 *
 * One table has more values than a size_t can count: their number goes round to 0. Its other arrays
 * stand far from each other, so that nothing else is wrong with the call.
 *
 * @param const struct rows_case *test
 *   The function.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_refused_rows(const struct rows_case *test) {
  static const double number = 1.0;
  double value = 1.0;
  double sum = EARLIER_VALUE;
  size_t most_values = SIZE_MAX / sizeof(double);
  size_t half_range = (size_t)1 << (sizeof(size_t) * 4);
  const struct matrix_rows one = {.values = &value, .row_count = 1, .column_count = 1};
  const struct matrix_rows no_values = {.row_count = 1, .column_count = 1};
  const struct matrix_rows no_rows = {.values = &value, .column_count = 1};
  const struct matrix_rows no_columns = {.values = &value, .row_count = 1};
  const struct matrix_rows too_large = {.values = &value, .row_count = 1, .column_count = most_values + 1};
  const struct matrix_rows round_size = {.values = &value, .row_count = half_range * 2, .column_count = half_range / 2};
  const struct rows_call calls[] = {
    {"without rows", NULL, &number, &sum},
    {"with rows that have no array", &no_values, &number, &sum},
    {"with 0 rows", &no_rows, &number, &sum},
    {"with 0 columns", &no_columns, &number, &sum},
    {"with more values than the memory can hold", &too_large, &number, &sum},
    {"with a size that goes round to 0", &round_size, &number, &sum},
    {"without its numbers", &one, NULL, &sum},
    {"without a place for the sums", &one, &number, NULL},
  };
  size_t failure_count = 0;
  for (size_t i = 0; i < sizeof(calls) / sizeof(calls[0]); i++) {
    enum matrix_status status = test->calculate(calls[i].rows, calls[i].numbers, calls[i].sums);
    char name[NAME_SIZE];
    (void)snprintf(name, sizeof(name), "%s %s", test->name, calls[i].name);
    const struct refused_call call = {name, status};
    failure_count += check_refused_calls(&call, 1);
  }
  char name[NAME_SIZE];
  (void)snprintf(name, sizeof(name), "the sum after the refused calls of %s", test->name);
  return failure_count + unit_test_value(name, sum, EARLIER_VALUE);
}

/**
 * Add the squares of one row that the memory could hold, and whose square it can't: the number of
 * its values goes round to 0, or the number of its bytes.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_too_large_squares(void) {
  double value = 1.0;
  double factor = 1.0;
  double sum = EARLIER_VALUE;
  size_t half_range = (size_t)1 << (sizeof(size_t) * 4);
  const struct matrix_rows round_count = {.values = &value, .row_count = 1, .column_count = half_range};
  const struct matrix_rows round_bytes = {.values = &value, .row_count = 1, .column_count = half_range / 2};
  const struct refused_call calls[] = {
    {"matrix_rows_add_squares() with a square that goes round to 0 values", matrix_rows_add_squares(&round_count, &factor, &sum)},
    {"matrix_rows_add_squares() with a square that goes round to 0 bytes", matrix_rows_add_squares(&round_bytes, &factor, &sum)},
  };
  size_t failure_count = check_refused_calls(calls, sizeof(calls) / sizeof(calls[0]));
  return failure_count + unit_test_value("the sum after the squares that are too large", sum, EARLIER_VALUE);
}

/**
 * Call a function with its arrays at given places.
 *
 * @param void *const *arrays
 *   The places of the rows, the numbers and the sums.
 * @param void *context
 *   The function, a const struct rows_case.
 *
 * @return bool
 *   True when it took the call.
 */
static bool run_shared_call(void *const *arrays, void *context) {
  const struct rows_case *test = context;
  const struct matrix_rows rows = {.values = arrays[0], .row_count = 3, .column_count = 2};
  return test->calculate(&rows, arrays[1], arrays[2]) == MATRIX_OK;
}

/**
 * Check that a function refuses sums that share memory with one of the arrays that it reads, and
 * takes every other place.
 *
 * @param const struct rows_case *test
 *   The function.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_shared_memory(const struct rows_case *test) {
  struct rows_case context = *test;
  const struct unit_test_shared_array arrays[] = {
    {.name = "the rows", .count = 6},
    {.name = "the numbers", .count = test->has_number_per_column ? 2 : 3},
    {.name = "the sums", .count = test->small_sum_count, .is_written = true},
  };
  const struct unit_test_shared_call call = {
    .name = test->name,
    .run = run_shared_call,
    .context = &context,
    .arrays = arrays,
    .array_count = sizeof(arrays) / sizeof(arrays[0]),
  };
  return unit_test_shared_memory(&call);
}

/** {@inheritdoc} */
size_t run_rows_unit_tests(void) {
  size_t failure_count = 0;
  for (size_t i = 0; i < CASE_COUNT; i++) {
    failure_count += check_plain_bits(&rows_cases[i]);
    failure_count += check_refused_rows(&rows_cases[i]);
    failure_count += check_shared_memory(&rows_cases[i]);
  }
  failure_count += check_two_blocks(&rows_cases[1]);
  failure_count += check_two_blocks(&rows_cases[2]);
  failure_count += check_too_large_squares();
  failure_count += check_fit();
  return failure_count;
}
