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
 * @brief The tests of matrices: how they are made, read, filled, copied and converted.
 */

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <test.h>
#include "../include/matrixmath.h"
#include "matrix_unit_tests.h"
#include "test_checks.h"

/**
 * Create a matrix: its values are 0.
 *
 * @return int
 *   The number of failures.
 */
static int check_creation(void) {
  double zeros[6] = {0.0};
  const struct matrix expected = {.items = zeros, .rows = 2, .columns = 3};
  struct matrix *matrix = matrix_create(2, 3);
  int failure_count = check_matrix_values("matrix_create()", matrix, &expected);
  matrix_destroy(matrix);
  return failure_count;
}

/**
 * Ask for matrices without values, and for one with more values than an int can
 * count.
 *
 * @return int
 *   The number of failures.
 */
static int check_refused_sizes(void) {
  const struct refused_result results[] = {
    {"matrix_create() with 0 rows", matrix_create(0, 3)},
    {"matrix_create() with 0 columns", matrix_create(3, 0)},
    {"matrix_create() with -1 rows and -1 columns", matrix_create(-1, -1)},
    {"matrix_create() with INT_MAX rows and 2 columns", matrix_create(INT_MAX, 2)},
    {"matrix_create() with 2 rows and INT_MAX columns", matrix_create(2, INT_MAX)},
  };
  return check_refused_results(results, sizeof(results) / sizeof(results[0]));
}

/**
 * Create a matrix from an array: it has values of its own.
 *
 * @return int
 *   The number of failures.
 */
static int check_creation_from_array(void) {
  double values[] = {1.0, 2.0, 3.0, 5.0, 6.0, 7.0};
  const struct matrix expected = {.items = values, .rows = 2, .columns = 3};
  struct matrix *matrix = matrix_from_array(values, 2, 3);
  int is_apart = matrix != NULL && matrix->items != values;
  int failure_count = unit_test_report("matrix_from_array()", is_apart, "gives values of its own");
  failure_count += check_matrix_values("matrix_from_array()", matrix, &expected);
  matrix_destroy(matrix);
  return failure_count;
}

/**
 * A position, and whether a matrix of 2 rows and 3 columns has it.
 */
struct position_case {

  /**
   * The row.
   *
   * @var int row.
   */
  int row;

  /**
   * The column.
   *
   * @var int column.
   */
  int column;

  /**
   * 1 when the matrix has the position, otherwise 0.
   *
   * @var int is_inside.
   */
  int is_inside;
};

/**
 * The corners of the matrix, and a position right behind each of its four sides.
 */
static const struct position_case position_cases[] = {
  {0, 0, 1},
  {0, 2, 1},
  {1, 0, 1},
  {1, 2, 1},
  {2, 0, 0},
  {0, 3, 0},
  {-1, 0, 0},
  {0, -1, 0},
};

/**
 * Write and read one position of a matrix whose values are 0: only this value
 * changes.
 *
 * @param const struct position_case *test
 *   The position.
 *
 * @return int
 *   The number of failures.
 */
static int check_position(const struct position_case *test) {
  double values[6] = {0.0};
  double expected_values[6] = {0.0};
  struct matrix matrix = {.items = values, .rows = 2, .columns = 3};
  const struct matrix expected = {.items = expected_values, .rows = 2, .columns = 3};
  const double *expected_place = NULL;
  if (test->is_inside != 0) {
    int index = test->row * 3 + test->column;
    expected_values[index] = 7.5;
    expected_place = &values[index];
  }
  const double *written_place = matrix_set(&matrix, test->row, test->column, 7.5);
  const double *read_place = matrix_get(&matrix, test->row, test->column);
  char name[NAME_SIZE];
  (void)snprintf(name, sizeof(name), "row %d and column %d of a 2x3 matrix", test->row, test->column); // The room is enough for two ints.
  int is_right = written_place == expected_place && read_place == expected_place;
  int failure_count = unit_test_report(name, is_right, (test->is_inside != 0) ? "are found" : "give NULL");
  failure_count += check_matrix_values(name, &matrix, &expected);
  return failure_count;
}

/**
 * Write and read inside and outside of a matrix.
 *
 * @return int
 *   The number of failures.
 */
static int check_positions(void) {
  int failure_count = 0;
  for (size_t i = 0; i < sizeof(position_cases) / sizeof(position_cases[0]); i++) {
    failure_count += check_position(&position_cases[i]);
  }
  return failure_count;
}

/**
 * Fill a matrix with one number, and then from an array.
 *
 * @return int
 *   The number of failures.
 */
static int check_fills(void) {
  double values[6] = {0.0};
  double same_values[] = {4.5, 4.5, 4.5, 4.5, 4.5, 4.5};
  double other_values[] = {1.0, 2.0, 3.0, 5.0, 6.0, 7.0};
  struct matrix matrix = {.items = values, .rows = 2, .columns = 3};
  const struct matrix expected_fill = {.items = same_values, .rows = 2, .columns = 3};
  const struct matrix expected_array = {.items = other_values, .rows = 2, .columns = 3};
  int fill_result = matrix_fill(&matrix, 4.5);
  int failure_count = check_matrix_values("matrix_fill()", &matrix, &expected_fill);
  int array_result = matrix_fill_from_array(&matrix, other_values, 2, 3);
  failure_count += check_matrix_values("matrix_fill_from_array()", &matrix, &expected_array);
  failure_count += unit_test_report("both fills", fill_result == 0 && array_result == 0, "return 0");
  return failure_count;
}

/**
 * Copy a matrix into another one, and into itself.
 *
 * @return int
 *   The number of failures.
 */
static int check_copy(void) {
  double values[] = {1.0, 2.0, 3.0, 5.0, 6.0, 7.0};
  double copied_values[6] = {0.0};
  double expected_values[] = {1.0, 2.0, 3.0, 5.0, 6.0, 7.0};
  struct matrix source = {.items = values, .rows = 2, .columns = 3};
  struct matrix dest = {.items = copied_values, .rows = 2, .columns = 3};
  const struct matrix expected = {.items = expected_values, .rows = 2, .columns = 3};
  int copy_result = matrix_copy(&source, &dest);
  int own_copy_result = matrix_copy(&source, &source);
  int failure_count = unit_test_report("matrix_copy(), also into itself,", copy_result == 0 && own_copy_result == 0, "returns 0");
  failure_count += check_matrix_values("matrix_copy()", &dest, &expected);
  failure_count += check_matrix_values("the source of matrix_copy()", &source, &expected);
  return failure_count;
}

/**
 * Convert a matrix with one row, and one with one column, into a vector.
 *
 * @return int
 *   The number of failures.
 */
static int check_conversion_to_vector(void) {
  double values[] = {12.0, 20.0, 3.0};
  const struct matrix row = {.items = values, .rows = 1, .columns = 3};
  const struct matrix column = {.items = values, .rows = 3, .columns = 1};
  struct vector *row_vector = matrix_to_vector(&row);
  struct vector *column_vector = matrix_to_vector(&column);
  int failure_count = check_vector_values("matrix_to_vector() of one row", row_vector, values, 3);
  failure_count += check_vector_values("matrix_to_vector() of one column", column_vector, values, 3);
  vector_destroy(row_vector);
  vector_destroy(column_vector);
  return failure_count;
}

/**
 * Convert a vector into a matrix with one column.
 *
 * @return int
 *   The number of failures.
 */
static int check_conversion_to_matrix(void) {
  double values[] = {4.0, 3.0};
  const struct vector vector = {.items = values, .count = 2};
  const struct matrix expected = {.items = values, .rows = 2, .columns = 1};
  struct matrix *matrix = vector_to_matrix(&vector);
  int failure_count = check_matrix_values("vector_to_matrix()", matrix, &expected);
  matrix_destroy(matrix);
  return failure_count;
}

/** {@inheritdoc} */
int run_matrix_unit_tests(void) {
  int failure_count = check_creation();
  failure_count += check_refused_sizes();
  failure_count += check_creation_from_array();
  failure_count += check_positions();
  failure_count += check_fills();
  failure_count += check_copy();
  failure_count += check_conversion_to_vector();
  failure_count += check_conversion_to_matrix();
  return (failure_count == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}
