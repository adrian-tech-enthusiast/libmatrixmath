/**
 * @file matrix.c
 * @brief Create, fill, copy and free matrices.
 */
#include <stddef.h>
#include <allocator.h>
#include "../../include/matrixmath.h"
#include "../values.h"
#include "matrix_layout.h"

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
  if (!vector_values_can_replace(array, matrix->items, value_count)) {
    return 1;
  }
  vector_values_copy(array, matrix->items, value_count);
  return 0;
}

/** {@inheritdoc} */
int matrix_copy(const struct matrix *source, struct matrix *dest) {
  if (!matrix_can_take_result(dest, source)) {
    return 1;
  }
  int value_count = matrix_value_count(source);
  vector_values_copy(source->items, dest->items, value_count);
  return 0;
}
