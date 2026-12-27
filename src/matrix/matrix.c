/**
 * @file matrix.c
 * @brief Create, fill, copy and free matrices, and reach their values.
 */
#include <limits.h>
#include <stddef.h>
#include <allocator.h>
#include "../../include/matrixmath.h"
#include "../values.h"
#include "matrix_layout.h"

/**
 * Tell whether a matrix may have so many rows and columns.
 *
 * An int counts the values of a matrix, so more than INT_MAX are refused.
 *
 * @param int rows
 *   The number of rows.
 * @param int columns
 *   The number of columns.
 *
 * @return int
 *   1 when both are positive and an int can count the values, otherwise 0.
 */
static int matrix_size_is_allowed(int rows, int columns) {
  if (rows <= 0 || columns <= 0) {
    return 0;
  }
  return rows <= INT_MAX / columns;
}

/** {@inheritdoc} */
struct matrix *matrix_create(int rows, int columns) {
  if (!matrix_size_is_allowed(rows, columns)) {
    return NULL;
  }
  struct matrix *matrix = allocator_allocate(1, sizeof(*matrix));
  if (matrix == NULL) {
    return NULL;
  }
  matrix->rows = rows;
  matrix->columns = columns;
  int value_count = matrix_value_count(matrix);
  matrix->items = allocator_allocate_zeroed((size_t)value_count, sizeof(double));
  if (matrix->items == NULL) {
    matrix_destroy(matrix);
    return NULL;
  }
  return matrix;
}

/** {@inheritdoc} */
struct matrix *matrix_create_random(int rows, int columns, const struct random_fill *fill) {
  struct matrix *matrix = matrix_create(rows, columns);
  if (matrix == NULL) {
    return NULL;
  }
  if (matrix_fill_random(matrix, fill) != 0) {
    matrix_destroy(matrix);
    return NULL;
  }
  return matrix;
}

/** {@inheritdoc} */
void matrix_destroy(struct matrix *matrix) {
  if (matrix == NULL) {
    return;
  }
  // The values are missing when their allocation failed; freeing NULL is fine.
  allocator_free(matrix->items);
  allocator_free(matrix);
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
  if (matrix == NULL || row < 0 || column < 0) {
    return 0;
  }
  return row < matrix->rows && column < matrix->columns;
}

/** {@inheritdoc} */
double *matrix_set(struct matrix *matrix, int row, int column, double value) {
  if (!has_position(matrix, row, column)) {
    return NULL;
  }
  int index = (row * matrix->columns) + column;
  matrix->items[index] = value;
  return &matrix->items[index];
}

/** {@inheritdoc} */
double *matrix_get(const struct matrix *matrix, int row, int column) {
  if (!has_position(matrix, row, column)) {
    return NULL;
  }
  int index = (row * matrix->columns) + column;
  return &matrix->items[index];
}

/** {@inheritdoc} */
struct matrix *matrix_from_array(const double *array, int rows, int columns) {
  if (array == NULL) {
    return NULL;
  }
  struct matrix *matrix = matrix_create(rows, columns);
  if (matrix == NULL) {
    return NULL;
  }
  int value_count = matrix_value_count(matrix);
  vector_values_copy(array, matrix->items, value_count);
  return matrix;
}

/** {@inheritdoc} */
int matrix_fill(struct matrix *matrix, double value) {
  if (!matrix_has_values(matrix)) {
    return 1;
  }
  int value_count = matrix_value_count(matrix);
  vector_values_fill(matrix->items, value_count, value);
  return 0;
}

/** {@inheritdoc} */
int matrix_fill_random(struct matrix *matrix, const struct random_fill *fill) {
  if (!matrix_has_values(matrix)) {
    return 1;
  }
  // The rows stand one after the other, so they are filled like one long vector.
  int value_count = matrix_value_count(matrix);
  struct vector values = {.items = matrix->items, .count = value_count};
  return vector_fill_random(&values, fill);
}

/** {@inheritdoc} */
int matrix_fill_from_array(struct matrix *matrix, const double *array, int rows, int columns) {
  if (!matrix_has_values(matrix) || array == NULL) {
    return 1;
  }
  if (rows != matrix->rows || columns != matrix->columns) {
    return 1;
  }
  int value_count = matrix_value_count(matrix);
  vector_values_copy(array, matrix->items, value_count);
  return 0;
}

/** {@inheritdoc} */
int matrix_copy(const struct matrix *source, struct matrix *dest) {
  if (!matrix_has_same_size(source, dest)) {
    return 1;
  }
  int value_count = matrix_value_count(source);
  vector_values_copy(source->items, dest->items, value_count);
  return 0;
}
