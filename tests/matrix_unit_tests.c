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
 * @file matrix_unit_tests.c
 * @brief The tests of matrices: how they are made, read, filled and copied.
 */

#include <math.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <test.h>
#include "../include/matrixmath.h"
#include "matrix_unit_tests.h"
#include "test_checks.h"

/**
 * Create a matrix: its values are 0.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_creation(void) {
  double zeros[6] = {0.0};
  const struct matrix expected = {.items = zeros, .row_count = 2, .column_count = 3};
  struct matrix *matrix = matrix_create(2, 3);
  size_t failure_count = check_matrix_values("matrix_create()", matrix, &expected);
  matrix_destroy(&matrix);
  return failure_count;
}

/**
 * Ask for matrices without values, and for some with more values or more bytes than a size_t can
 * count.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_refused_sizes(void) {
  const struct refused_result results[] = {
    {"matrix_create() with 0 rows", matrix_create(0, 3)},
    {"matrix_create() with 0 columns", matrix_create(3, 0)},
    {"matrix_create() with SIZE_MAX rows and columns", matrix_create(SIZE_MAX, SIZE_MAX)},
    {"matrix_create() with SIZE_MAX rows and 1 column", matrix_create(SIZE_MAX, 1)},
    {"matrix_create() with 1 row and SIZE_MAX columns", matrix_create(1, SIZE_MAX)},
    {"matrix_create() with SIZE_MAX / 2 + 2 rows and 2 columns", matrix_create(SIZE_MAX / 2 + 2, 2)},
    {"matrix_create() with 2 rows and SIZE_MAX / 2 + 2 columns", matrix_create(2, SIZE_MAX / 2 + 2)},
  };
  return check_refused_results(results, sizeof(results) / sizeof(results[0]));
}

/**
 * Create a matrix from an array: it has values of its own.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_creation_from_array(void) {
  double values[] = {1.0, 2.0, 3.0, 5.0, 6.0, 7.0};
  const struct matrix expected = {.items = values, .row_count = 2, .column_count = 3};
  struct matrix *matrix = matrix_create_from_array(values, 2, 3);
  bool is_apart = matrix != NULL && matrix->items != values;
  size_t failure_count = unit_test_report("matrix_create_from_array()", "gives values of its own", is_apart);
  failure_count += check_matrix_values("matrix_create_from_array()", matrix, &expected);
  matrix_destroy(&matrix);
  return failure_count;
}

/**
 * A position, and whether a matrix of 2 rows and 3 columns has it.
 */
struct position_case {

  /**
   * The row.
   *
   * @var size_t row.
   */
  size_t row;

  /**
   * The column.
   *
   * @var size_t column.
   */
  size_t column;

  /**
   * True when the matrix has the position.
   *
   * @var bool is_inside.
   */
  bool is_inside;
};

/**
 * The corners of the matrix, a position right behind its last row and its last column, and
 * positions whose index would go round to one inside.
 */
static const struct position_case position_cases[] = {
  {0, 0, true},
  {0, 2, true},
  {1, 0, true},
  {1, 2, true},
  {2, 0, false},
  {0, 3, false},
  {SIZE_MAX, 0, false},
  {0, SIZE_MAX, false},
  {SIZE_MAX / 3 + 1, 0, false},
  {SIZE_MAX, 4, false},
};

/**
 * Write and read one position of a matrix whose values are 0: only this value
 * changes.
 *
 * @param const struct position_case *test
 *   The position.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_position(const struct position_case *test) {
  double values[6] = {0.0};
  double expected_values[6] = {0.0};
  struct matrix matrix = {.items = values, .row_count = 2, .column_count = 3};
  const struct matrix expected = {.items = expected_values, .row_count = 2, .column_count = 3};
  double expected_value = NAN;
  if (test->is_inside) {
    size_t index = test->row * 3 + test->column;
    expected_values[index] = 7.5;
    expected_value = 7.5;
  }
  enum matrix_status expected_status = test->is_inside ? MATRIX_OK : MATRIX_BAD_ARGUMENT;
  enum matrix_status set_status = matrix_set(&matrix, test->row, test->column, 7.5);
  double value = EARLIER_VALUE;
  enum matrix_status read_status = matrix_read(&matrix, test->row, test->column, &value);
  char name[NAME_SIZE];
  (void)snprintf(name, sizeof(name), "row %zu and column %zu of a 2x3 matrix", test->row, test->column); // The room is enough for two numbers.
  bool is_right = set_status == expected_status && read_status == expected_status;
  size_t failure_count = unit_test_report(name, test->is_inside ? "are found" : "are refused", is_right);
  char value_name[NAME_SIZE];
  (void)snprintf(value_name, sizeof(value_name), "the number that is read from row %zu and column %zu", test->row, test->column); // The room is enough for two numbers.
  failure_count += unit_test_value(value_name, value, expected_value);
  failure_count += check_matrix_values(name, &matrix, &expected);
  return failure_count;
}

/**
 * Write and read inside and outside of a matrix.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_positions(void) {
  size_t failure_count = 0;
  for (size_t i = 0; i < sizeof(position_cases) / sizeof(position_cases[0]); i++) {
    failure_count += check_position(&position_cases[i]);
  }
  return failure_count;
}

/**
 * Find the rows of a matrix that isn't square: each begins behind the values of those before. A
 * row behind the last one isn't there, and neither is one whose address would go round.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_rows(void) {
  double values[6] = {1.0, 2.0, 3.0, 5.0, 6.0, 7.0};
  struct matrix matrix = make_matrix(values, 2, 3);
  bool are_right = true;
  for (size_t row = 0; row < 2; row++) {
    const double *viewed = matrix_view_row(&matrix, row);
    double *found = matrix_get_row(&matrix, row);
    bool is_right = viewed == &values[row * 3] && found == &values[row * 3];
    if (is_right) {
      found[2] = 9.0;
    }
    are_right = are_right && is_right;
  }
  const double expected[] = {1.0, 2.0, 9.0, 5.0, 6.0, 9.0};
  size_t failure_count = unit_test_report("matrix_view_row() and matrix_get_row()", "give the first value of each row", are_right);
  failure_count += unit_test_array("a matrix that is changed with matrix_get_row()", values, expected, 6);
  const struct refused_result results[] = {
    {"matrix_view_row() behind the last row", matrix_view_row(&matrix, 2)},
    {"matrix_view_row() of a row whose place goes round to 2", matrix_view_row(&matrix, SIZE_MAX / 3 + 1)},
    {"matrix_get_row() behind the last row", matrix_get_row(&matrix, 2)},
    {"matrix_get_row() of a row whose place goes round to 2", matrix_get_row(&matrix, SIZE_MAX / 3 + 1)},
    {"matrix_view_row() without a matrix", matrix_view_row(NULL, 0)},
    {"matrix_get_row() without a matrix", matrix_get_row(NULL, 0)},
  };
  failure_count += check_refused_results(results, sizeof(results) / sizeof(results[0]));
  return failure_count;
}

/**
 * Count the values of matrices, of one that isn't there, and of one that is only set to 0.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_counts(void) {
  double values[6] = {0.0};
  const struct matrix wide = make_matrix(values, 2, 3);
  const struct matrix empty = {.row_count = 0};
  const struct matrix without_array = {.row_count = 2, .column_count = 3};
  const struct matrix too_large = {.items = values, .row_count = SIZE_MAX / 2 + 2, .column_count = 2};
  const size_t counts[] = {matrix_count_values(&wide), matrix_count_values(NULL), matrix_count_values(&empty), matrix_count_values(&without_array), matrix_count_values(&too_large)};
  size_t failure_count = unit_test_size("matrix_count_values() of 2x3", counts[0], 6);
  failure_count += unit_test_size("matrix_count_values() without a matrix", counts[1], 0);
  failure_count += unit_test_size("matrix_count_values() without values", counts[2], 0);
  failure_count += unit_test_size("matrix_count_values() without an array", counts[3], 0);
  failure_count += unit_test_size("matrix_count_values() of a size that goes round to 2", counts[4], 0);
  return failure_count;
}

/**
 * Fill a matrix with one number, and then from an array.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_fills(void) {
  double values[6] = {0.0};
  double same_values[] = {4.5, 4.5, 4.5, 4.5, 4.5, 4.5};
  double other_values[] = {1.0, 2.0, 3.0, 5.0, 6.0, 7.0};
  struct matrix matrix = {.items = values, .row_count = 2, .column_count = 3};
  const struct matrix expected_fill = {.items = same_values, .row_count = 2, .column_count = 3};
  const struct matrix expected_array = {.items = other_values, .row_count = 2, .column_count = 3};
  enum matrix_status fill_result = matrix_fill(&matrix, 4.5);
  size_t failure_count = check_matrix_values("matrix_fill()", &matrix, &expected_fill);
  enum matrix_status array_result = matrix_copy_array_into(other_values, &matrix, 2, 3);
  failure_count += check_matrix_values("matrix_copy_array_into()", &matrix, &expected_array);
  failure_count += unit_test_report("both fills", "return MATRIX_OK", fill_result == MATRIX_OK && array_result == MATRIX_OK);
  return failure_count;
}

/**
 * Copy a matrix into another one, and into itself.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_copy(void) {
  double values[] = {1.0, 2.0, 3.0, 5.0, 6.0, 7.0};
  double copied_values[6] = {0.0};
  double expected_values[] = {1.0, 2.0, 3.0, 5.0, 6.0, 7.0};
  struct matrix source = {.items = values, .row_count = 2, .column_count = 3};
  struct matrix dest = {.items = copied_values, .row_count = 2, .column_count = 3};
  const struct matrix expected = {.items = expected_values, .row_count = 2, .column_count = 3};
  enum matrix_status copy_result = matrix_copy_into(&source, &dest);
  enum matrix_status own_copy_result = matrix_copy_into(&source, &source);
  size_t failure_count = unit_test_report("matrix_copy_into(), also into itself,", "returns MATRIX_OK", copy_result == MATRIX_OK && own_copy_result == MATRIX_OK);
  failure_count += check_matrix_values("matrix_copy_into()", &dest, &expected);
  failure_count += check_matrix_values("the source of matrix_copy_into()", &source, &expected);
  return failure_count;
}

/**
 * Destroy a matrix twice, and then one without an address. The group of these tests also counts the
 * blocks of memory that are left.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_destruction(void) {
  struct matrix *matrix = matrix_create(2, 2);
  size_t failure_count = unit_test_report("a matrix", "is created", matrix != NULL);
  matrix_destroy(&matrix);
  failure_count += unit_test_report("matrix_destroy()", "sets the pointer to NULL", matrix == NULL);
  matrix_destroy(&matrix);
  matrix_destroy(NULL);
  return failure_count;
}

/**
 * Create a copy of a matrix: it has the same size, and values of its own. Then make a column from
 * the values of a vector.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_created_copy(void) {
  double values[] = {1.0, 2.0, 3.0, 5.0, 6.0, 7.0};
  const struct matrix matrix = make_matrix(values, 2, 3);
  const struct vector vector = make_vector(values, 6);
  const struct matrix expected_column = make_matrix(values, 6, 1);
  struct matrix *copy = matrix_create_copy(&matrix);
  struct matrix *column = matrix_create_from_array(vector.items, vector.count, 1);
  bool is_apart = copy != NULL && copy->items != values;
  size_t failure_count = unit_test_report("matrix_create_copy()", "gives values of its own", is_apart);
  failure_count += check_matrix_values("matrix_create_copy()", copy, &matrix);
  failure_count += check_matrix_values("matrix_create_from_array() of a vector as a column", column, &expected_column);
  matrix_destroy(&copy);
  matrix_destroy(&column);
  return failure_count;
}

/** {@inheritdoc} */
size_t run_matrix_unit_tests(void) {
  size_t failure_count = check_creation();
  failure_count += check_destruction();
  failure_count += check_refused_sizes();
  failure_count += check_creation_from_array();
  failure_count += check_positions();
  failure_count += check_rows();
  failure_count += check_counts();
  failure_count += check_fills();
  failure_count += check_copy();
  failure_count += check_created_copy();
  return failure_count;
}
