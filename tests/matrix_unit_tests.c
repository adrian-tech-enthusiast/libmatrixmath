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
#include "unit_test_checks.h"

/**
 * The room for the name of a check.
 */
#define NAME_SIZE 80

/**
 * Create a matrix: its values are 0.
 *
 * @return int
 *   EXIT_SUCCESS or EXIT_FAILURE.
 */
static int check_creation(void) {
  double zeros[6] = {0.0};
  const struct matrix expected = {.items = zeros, .rows = 2, .columns = 3};
  struct matrix *matrix = matrix_create(2, 3);
  int status = unit_test_matrix("matrix_create()", matrix, &expected);
  matrix_destroy(matrix);
  return status;
}

/**
 * Ask for matrices without values, and for one with more values than an int can
 * count.
 *
 * @return int
 *   EXIT_SUCCESS or EXIT_FAILURE.
 */
static int check_refused_sizes(void) {
  const struct unit_test_refused_result results[] = {
    {"matrix_create() with 0 rows", matrix_create(0, 3)},
    {"matrix_create() with 0 columns", matrix_create(3, 0)},
    {"matrix_create() with -1 rows and -1 columns", matrix_create(-1, -1)},
    {"matrix_create() with INT_MAX rows and 2 columns", matrix_create(INT_MAX, 2)},
    {"matrix_create() with 2 rows and INT_MAX columns", matrix_create(2, INT_MAX)},
  };
  return unit_test_refused_results(results, sizeof(results) / sizeof(results[0]));
}

/**
 * Create a matrix from an array: it has values of its own.
 *
 * @return int
 *   EXIT_SUCCESS or EXIT_FAILURE.
 */
static int check_creation_from_array(void) {
  double values[] = {1.0, 2.0, 3.0, 5.0, 6.0, 7.0};
  const struct matrix expected = {.items = values, .rows = 2, .columns = 3};
  struct matrix *matrix = matrix_from_array(values, 2, 3);
  int is_apart = matrix != NULL && matrix->items != values;
  int place_status = unit_test_report("matrix_from_array()", is_apart, "gives values of its own");
  int value_status = unit_test_matrix("matrix_from_array()", matrix, &expected);
  matrix_destroy(matrix);
  return unit_test_both(place_status, value_status);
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
 *   EXIT_SUCCESS or EXIT_FAILURE.
 */
static int check_position(const struct position_case *test) {
  double values[6] = {0.0};
  double expected_values[6] = {0.0};
  struct matrix matrix = {.items = values, .rows = 2, .columns = 3};
  const struct matrix expected = {.items = expected_values, .rows = 2, .columns = 3};
  const double *expected_place = NULL;
  if (test->is_inside == 1) {
    int index = test->row * 3 + test->column;
    expected_values[index] = 7.5;
    expected_place = &values[index];
  }
  const double *written_place = matrix_set(&matrix, test->row, test->column, 7.5);
  const double *read_place = matrix_get(&matrix, test->row, test->column);
  char name[NAME_SIZE];
  (void)snprintf(name, sizeof(name), "row %d and column %d of a 2x3 matrix", test->row, test->column);  // The room is enough for two ints.
  int is_right = written_place == expected_place && read_place == expected_place;
  int place_status = unit_test_report(name, is_right, (test->is_inside == 1) ? "are found" : "give NULL");
  int value_status = unit_test_matrix(name, &matrix, &expected);
  return unit_test_both(place_status, value_status);
}

/**
 * Write and read inside and outside of a matrix.
 *
 * @return int
 *   EXIT_SUCCESS or EXIT_FAILURE.
 */
static int check_positions(void) {
  int status = EXIT_SUCCESS;
  for (size_t i = 0; i < sizeof(position_cases) / sizeof(position_cases[0]); i++) {
    int case_status = check_position(&position_cases[i]);
    status = unit_test_both(status, case_status);
  }
  return status;
}

/**
 * Fill a matrix with one number, and then from an array.
 *
 * @return int
 *   EXIT_SUCCESS or EXIT_FAILURE.
 */
static int check_fills(void) {
  double values[6] = {0.0};
  double same_values[] = {4.5, 4.5, 4.5, 4.5, 4.5, 4.5};
  double other_values[] = {1.0, 2.0, 3.0, 5.0, 6.0, 7.0};
  struct matrix matrix = {.items = values, .rows = 2, .columns = 3};
  const struct matrix expected_fill = {.items = same_values, .rows = 2, .columns = 3};
  const struct matrix expected_array = {.items = other_values, .rows = 2, .columns = 3};
  int fill_result = matrix_fill(&matrix, 4.5);
  int fill_status = unit_test_matrix("matrix_fill()", &matrix, &expected_fill);
  int array_result = matrix_fill_from_array(&matrix, other_values, 2, 3);
  int array_status = unit_test_matrix("matrix_fill_from_array()", &matrix, &expected_array);
  int call_status = unit_test_report("both fills", fill_result == 0 && array_result == 0, "return 0");
  int value_status = unit_test_both(fill_status, array_status);
  return unit_test_both(call_status, value_status);
}

/**
 * Copy a matrix into another one, and into itself.
 *
 * @return int
 *   EXIT_SUCCESS or EXIT_FAILURE.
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
  int call_status = unit_test_report("matrix_copy(), also into itself,", copy_result == 0 && own_copy_result == 0, "returns 0");
  int copy_status = unit_test_matrix("matrix_copy()", &dest, &expected);
  int source_status = unit_test_matrix("the source of matrix_copy()", &source, &expected);
  int value_status = unit_test_both(copy_status, source_status);
  return unit_test_both(call_status, value_status);
}

/**
 * Convert a matrix with one row, and one with one column, into a vector.
 *
 * @return int
 *   EXIT_SUCCESS or EXIT_FAILURE.
 */
static int check_conversion_to_vector(void) {
  double values[] = {12.0, 20.0, 3.0};
  const struct matrix row = {.items = values, .rows = 1, .columns = 3};
  const struct matrix column = {.items = values, .rows = 3, .columns = 1};
  struct vector *row_vector = matrix_to_vector(&row);
  struct vector *column_vector = matrix_to_vector(&column);
  int row_status = unit_test_vector("matrix_to_vector() of one row", row_vector, values, 3);
  int column_status = unit_test_vector("matrix_to_vector() of one column", column_vector, values, 3);
  vector_destroy(row_vector);
  vector_destroy(column_vector);
  return unit_test_both(row_status, column_status);
}

/**
 * Convert a vector into a matrix with one column.
 *
 * @return int
 *   EXIT_SUCCESS or EXIT_FAILURE.
 */
static int check_conversion_to_matrix(void) {
  double values[] = {4.0, 3.0};
  const struct vector vector = {.items = values, .count = 2};
  const struct matrix expected = {.items = values, .rows = 2, .columns = 1};
  struct matrix *matrix = vector_to_matrix(&vector);
  int status = unit_test_matrix("vector_to_matrix()", matrix, &expected);
  matrix_destroy(matrix);
  return status;
}

/** {@inheritdoc} */
int run_matrix_unit_tests(void) {
  static const unit_test_check checks[] = {
    check_creation,
    check_refused_sizes,
    check_creation_from_array,
    check_positions,
    check_fills,
    check_copy,
    check_conversion_to_vector,
    check_conversion_to_matrix,
  };
  return unit_test_run_checks(checks, sizeof(checks) / sizeof(checks[0]));
}
