#include <stdlib.h>
#include <stdint.h>
#include <limits.h>
#include <math.h>
#include "../../include/matrixmath.h"

/** {@inheritdoc} */
struct matrix *matrix_create(const int rows, const int columns) {
  if (rows <= 0 || columns <= 0) {
    // Matrix with no capacity not allowed.
    return NULL;
  }
  // Check the value count against INT_MAX before any allocation: every index
  // into the values block is an int, so a block holding more than INT_MAX
  // values would overflow its indices. Both dimensions are positive here, so
  // the product fits a long long.
  long long value_count = (long long)rows * (long long)columns;
  if (value_count > INT_MAX) {
    return NULL;
  }
  // Allocate memory for the matrix structure.
  size_t size = sizeof(struct matrix);
  struct matrix *object = malloc(size);
  if (object == NULL) {
    return NULL;
  }
  // Init matrix object properties; the values block starts missing.
  object->rows = rows;
  object->columns = columns;
  object->items = NULL;
  // Check the values block size against overflow before the multiplications.
  size_t row_count = (size_t)rows;
  size_t column_count = (size_t)columns;
  if (row_count > SIZE_MAX / column_count) {
    matrix_destroy(object);
    return NULL;
  }
  size_t item_count = row_count * column_count;
  if (item_count > SIZE_MAX / sizeof(double)) {
    matrix_destroy(object);
    return NULL;
  }
  // Try to set the requested matrix capacity: one contiguous block of doubles.
  size_t items_size = item_count * sizeof(double);
  object->items = malloc(items_size);
  if (object->items == NULL) {
    matrix_destroy(object);
    return NULL;
  }
  // Zero the values block, so a matrix that was never filled reads as zeros.
  for (size_t i = 0; i < item_count; i++) {
    object->items[i] = 0.0;
  }
  // Return the matrix object.
  return object;
}

/** {@inheritdoc} */
struct matrix *matrix_create_random(const int rows, const int columns, const double min, const double max, double (*uniform)(void *state), void *state) {
  // Create a new matrix object instance.
  struct matrix *object = matrix_create(rows, columns);
  if (object == NULL) {
    return NULL;
  }
  // Fill the matrix with random values; a missing generator fails the fill, so
  // release the half-built matrix before returning.
  int fill_status = matrix_fill_random(object, min, max, uniform, state);
  if (fill_status != 0) {
    matrix_destroy(object);
    return NULL;
  }
  // Return the matrix object.
  return object;
}

/** {@inheritdoc} */
void matrix_destroy(struct matrix *object) {
  if (object == NULL) {
    return;
  }
  // Free the contiguous values block; it can be missing when the create failed
  // on its allocation, so check it before the free.
  if (object->items != NULL) {
    free(object->items);
    object->items = NULL;
  }
  // Free the matrix structure itself.
  free(object);
}

/** {@inheritdoc} */
int matrix_check_boundaries(struct matrix *object, int j, int k) {
  if (object == NULL || j < 0 || j >= object->rows || k < 0 || k >= object->columns) {
    return 0;
  }
  return 1;
}

/** {@inheritdoc} */
double *matrix_set(struct matrix *object, int j, int k, double value) {
  // Check if the requested positions are valid.
  if (matrix_check_boundaries(object, j, k) == 0) {
    return NULL;
  }
  // Row-major index: the row j starts at j * columns.
  int row_start = j * object->columns;
  int item_index = row_start + k;
  // Store the value in the contiguous block; no per-element allocation.
  object->items[item_index] = value;
  // Return the pointer to the value stored in the storage.
  return &object->items[item_index];
}

/** {@inheritdoc} */
double *matrix_get(struct matrix *object, int j, int k) {
  // Check if the requested positions are valid.
  if (matrix_check_boundaries(object, j, k) == 0) {
    return NULL;
  }
  // Row-major index: the row j starts at j * columns.
  int row_start = j * object->columns;
  int item_index = row_start + k;
  // Return the pointer to the value in the contiguous block.
  return &object->items[item_index];
}

/** {@inheritdoc} */
struct matrix *matrix_from_array(double *array, const int rows, const int columns) {
  // Check the array and the dimensions before building.
  if (array == NULL || rows <= 0 || columns <= 0) {
    return NULL;
  }
  struct matrix *object = matrix_create(rows, columns);
  if (object == NULL) {
    return NULL;
  }
  // Fill the matrix from the array; the fill only fails on a missing object or
  // array, which the checks above rule out, so the status is ignored.
  (void)matrix_fill_from_array(array, object, rows, columns);
  // Return the matrix object.
  return object;
}

/** {@inheritdoc} */
int matrix_fill(struct matrix *object, const double value) {
  // Check for a NULL matrix object.
  if (object == NULL) {
    return 1;
  }
  // Set the value in every element, writing the storage directly.
  for (int j = 0; j < object->rows; j++) {
    for (int k = 0; k < object->columns; k++) {
      int row_start = j * object->columns;
      int item_index = row_start + k;
      object->items[item_index] = value;
    }
  }
  // The fill succeeded.
  return 0;
}

/** {@inheritdoc} */
int matrix_fill_random(struct matrix *object, const double min, const double max, double (*uniform)(void *state), void *state) {
  // Check for a NULL object and a NULL generator.
  if (object == NULL || uniform == NULL) {
    return 1;
  }
  // Refuse limits that give no range: one that isn't finite, a lower one above
  // the upper one, or two whose difference is too large for a double.
  const double range = max - min;
  if (isfinite(range) == 0 || range < 0.0) {
    return 1;
  }
  // Assign a random value to each element, writing the storage directly. The
  // generator gives a value in [0, 1); scale it linearly into [min, max).
  for (int j = 0; j < object->rows; j++) {
    for (int k = 0; k < object->columns; k++) {
      double scale = uniform(state);
      double value = min + scale * range;
      int row_start = j * object->columns;
      int item_index = row_start + k;
      object->items[item_index] = value;
    }
  }
  // The fill succeeded.
  return 0;
}

/** {@inheritdoc} */
int matrix_fill_from_array(double *array, struct matrix *object, const int rows, const int columns) {
  // Check the object and the array are present before reading them.
  if (object == NULL || array == NULL) {
    return 1;
  }
  // Check the dimensions are valid.
  if (rows <= 0 || columns <= 0) {
    return 1;
  }
  // Check the dimensions match the matrix; the fill writes the storage
  // directly, so a mismatched shape would write past the values block.
  if (rows != object->rows || columns != object->columns) {
    return 1;
  }
  // Copy the values from the array, row after row, writing the storage directly.
  for (int j = 0; j < rows; j++) {
    for (int k = 0; k < columns; k++) {
      int array_index = (j * columns) + k;
      double value = array[array_index];
      int row_start = j * object->columns;
      int item_index = row_start + k;
      object->items[item_index] = value;
    }
  }
  // The fill succeeded.
  return 0;
}

/** {@inheritdoc} */
int matrix_copy(struct matrix *src, struct matrix *dest) {
  // Check the source and destination are present before reading them.
  if (src == NULL || dest == NULL) {
    return 1;
  }
  // Check the dimensions match.
  if (src->rows != dest->rows || src->columns != dest->columns) {
    return 1;
  }
  // Copy the values, reading the source storage directly.
  for (int j = 0; j < src->rows; j++) {
    for (int k = 0; k < src->columns; k++) {
      int row_start = j * src->columns;
      int item_index = row_start + k;
      double value = src->items[item_index];
      dest->items[item_index] = value;
    }
  }
  // The copy succeeded.
  return 0;
}
