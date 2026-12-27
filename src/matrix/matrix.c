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
struct matrix *matrix_create(const int rows, const int columns) {
  if (!matrix_size_is_allowed(rows, columns)) {
    return NULL;
  }
  struct matrix *object = allocator_allocate(1, sizeof(*object));
  if (object == NULL) {
    return NULL;
  }
  object->rows = rows;
  object->columns = columns;
  int value_count = matrix_value_count(object);
  object->items = allocator_allocate((size_t)value_count, sizeof(double));
  if (object->items == NULL) {
    matrix_destroy(object);
    return NULL;
  }
  vector_values_fill(object->items, value_count, 0.0);
  return object;
}

/** {@inheritdoc} */
struct matrix *matrix_create_random(const int rows, const int columns, const double min, const double max, vector_uniform_function uniform, void *state) {
  struct matrix *object = matrix_create(rows, columns);
  if (matrix_fill_random(object, min, max, uniform, state) != 0) {
    matrix_destroy(object);
    return NULL;
  }
  return object;
}

/** {@inheritdoc} */
void matrix_destroy(struct matrix *object) {
  if (object == NULL) {
    return;
  }
  // The values are missing when their allocation failed; freeing NULL is fine.
  allocator_free(object->items);
  allocator_free(object);
}

/** {@inheritdoc} */
int matrix_check_boundaries(const struct matrix *object, int j, int k) {
  if (object == NULL || j < 0 || k < 0) {
    return 0;
  }
  return j < object->rows && k < object->columns;
}

/**
 * Find a value of a matrix. Its rows stand one after the other.
 *
 * @param const struct matrix *object
 *   The matrix, or NULL.
 * @param int j
 *   The row.
 * @param int k
 *   The column.
 *
 * @return double*
 *   The place of the value, or NULL when the matrix has no such position.
 */
static double *find_item(const struct matrix *object, int j, int k) {
  if (!matrix_check_boundaries(object, j, k)) {
    return NULL;
  }
  int item_index = (j * object->columns) + k;
  return &object->items[item_index];
}

/** {@inheritdoc} */
double *matrix_set(struct matrix *object, int j, int k, double value) {
  double *item = find_item(object, j, k);
  if (item == NULL) {
    return NULL;
  }
  *item = value;
  return item;
}

/** {@inheritdoc} */
double *matrix_get(const struct matrix *object, int j, int k) {
  return find_item(object, j, k);
}

/** {@inheritdoc} */
struct matrix *matrix_from_array(const double *array, const int rows, const int columns) {
  if (array == NULL) {
    return NULL;
  }
  struct matrix *object = matrix_create(rows, columns);
  if (object == NULL) {
    return NULL;
  }
  int value_count = matrix_value_count(object);
  vector_values_copy(array, object->items, value_count);
  return object;
}

/** {@inheritdoc} */
int matrix_fill(struct matrix *object, const double value) {
  if (object == NULL) {
    return 1;
  }
  int value_count = matrix_value_count(object);
  vector_values_fill(object->items, value_count, value);
  return 0;
}

/** {@inheritdoc} */
int matrix_fill_random(struct matrix *object, const double min, const double max, vector_uniform_function uniform, void *state) {
  if (object == NULL) {
    return 1;
  }
  // The rows stand one after the other, so they are filled like one long vector.
  int value_count = matrix_value_count(object);
  struct vector values = {.items = object->items, .capacity = value_count};
  return vector_fill_random(&values, min, max, uniform, state);
}

/** {@inheritdoc} */
int matrix_fill_from_array(struct matrix *object, const double *array, const int rows, const int columns) {
  if (object == NULL || array == NULL) {
    return 1;
  }
  if (rows != object->rows || columns != object->columns) {
    return 1;
  }
  int value_count = matrix_value_count(object);
  vector_values_copy(array, object->items, value_count);
  return 0;
}

/** {@inheritdoc} */
int matrix_copy(const struct matrix *src, struct matrix *dest) {
  if (!matrix_has_same_size(src, dest)) {
    return 1;
  }
  int value_count = matrix_value_count(src);
  vector_values_copy(src->items, dest->items, value_count);
  return 0;
}
