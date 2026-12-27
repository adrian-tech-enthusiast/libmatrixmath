/**
 * @file matrix_layout.c
 * @brief The size of a matrix, and its values one by one: they stand row after row in one array.
 */

#include <limits.h>
#include <stddef.h>
#include "values.h"
#include "matrix_layout.h"

/**
 * Tell whether a matrix may have so many rows and columns.
 *
 * The questions here are static functions, beside the ones that other files call,
 * for the speed: inside a shared library, the compiler can only inline a static
 * function. matrix_get() and matrix_set() stand in this file for the same reason.
 *
 * @param int rows
 *   The number of rows.
 * @param int columns
 *   The number of columns.
 *
 * @return int
 *   1 when both are positive and an int can count the values, otherwise 0.
 */
static int size_is_allowed(int rows, int columns) {
  long long value_count = (long long)rows * columns;
  return rows > 0 && columns > 0 && value_count <= INT_MAX;
}

/**
 * Tell whether a matrix is there and has values.
 *
 * @param const struct matrix *matrix
 *   The matrix, or NULL.
 *
 * @return int
 *   1 when it has its array and an allowed size, otherwise 0.
 */
static int has_values(const struct matrix *matrix) {
  return matrix != NULL && matrix->items != NULL && size_is_allowed(matrix->rows, matrix->columns);
}

/**
 * Tell whether two matrices have values, in the same rows and columns.
 *
 * @param const struct matrix *a
 *   The first matrix, or NULL.
 * @param const struct matrix *b
 *   The second matrix, or NULL.
 *
 * @return int
 *   1 when both have values and the same size, otherwise 0.
 */
static int has_same_size(const struct matrix *a, const struct matrix *b) {
  if (!has_values(a) || !has_values(b)) {
    return 0;
  }
  return a->rows == b->rows && a->columns == b->columns;
}

/** {@inheritdoc} */
int matrix_internal_size_is_allowed(int rows, int columns) {
  return size_is_allowed(rows, columns);
}

/** {@inheritdoc} */
int matrix_internal_has_values(const struct matrix *matrix) {
  return has_values(matrix);
}

/** {@inheritdoc} */
int matrix_internal_value_count(const struct matrix *matrix) {
  return matrix->rows * matrix->columns;
}

/** {@inheritdoc} */
int matrix_internal_has_same_size(const struct matrix *a, const struct matrix *b) {
  return has_same_size(a, b);
}

/** {@inheritdoc} */
int matrix_internal_can_take_result(const struct matrix *dest, const struct matrix *operand) {
  if (!has_same_size(dest, operand)) {
    return 0;
  }
  int value_count = dest->rows * dest->columns;
  return matrixmath_internal_values_can_replace(operand->items, dest->items, value_count);
}

/**
 * Tell whether a matrix is there and has a position.
 *
 * @param const struct matrix *matrix
 *   The matrix, or NULL.
 * @param int row
 *   The row.
 * @param int column
 *   The column.
 *
 * @return int
 *   1 when it has, otherwise 0.
 */
static int has_position(const struct matrix *matrix, int row, int column) {
  if (!has_values(matrix) || row < 0 || column < 0) {
    return 0;
  }
  return row < matrix->rows && column < matrix->columns;
}

/** {@inheritdoc} */
double* matrix_get(const struct matrix *matrix, int row, int column) {
  if (!has_position(matrix, row, column)) {
    return NULL;
  }
  int index = (row * matrix->columns) + column;
  return &matrix->items[index];
}

/** {@inheritdoc} */
double* matrix_set(struct matrix *matrix, int row, int column, double value) {
  if (!has_position(matrix, row, column)) {
    return NULL;
  }
  int index = (row * matrix->columns) + column;
  matrix->items[index] = value;
  return &matrix->items[index];
}
