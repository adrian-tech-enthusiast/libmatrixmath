#include <limits.h>
#include <stddef.h>
#include <allocator.h>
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
  struct matrix *object = allocator_allocate(1, sizeof(*object));
  if (object == NULL) {
    return NULL;
  }
  object->rows = rows;
  object->columns = columns;
  // The values are one contiguous block, row after row.
  const size_t item_count = (size_t)value_count;
  object->items = allocator_allocate(item_count, sizeof(double));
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
struct matrix *matrix_create_random(const int rows, const int columns, const double min, const double max, vector_uniform_function uniform, void *state) {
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
  // The values are missing when their allocation failed; freeing NULL is fine.
  allocator_free(object->items);
  allocator_free(object);
}

/** {@inheritdoc} */
int matrix_check_boundaries(const struct matrix *object, int j, int k) {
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
double *matrix_get(const struct matrix *object, int j, int k) {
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
struct matrix *matrix_from_array(const double *array, const int rows, const int columns) {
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
  (void)matrix_fill_from_array(object, array, rows, columns);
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
int matrix_fill_random(struct matrix *object, const double min, const double max, vector_uniform_function uniform, void *state) {
  if (object == NULL) {
    return 1;
  }
  // The rows lie one after the other in one block, so they are filled like one
  // long vector. matrix_create() made sure that an int can count the values.
  struct vector values = {.items = object->items, .capacity = object->rows * object->columns};
  return vector_fill_random(&values, min, max, uniform, state);
}

/** {@inheritdoc} */
int matrix_fill_from_array(struct matrix *object, const double *array, const int rows, const int columns) {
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
int matrix_copy(const struct matrix *src, struct matrix *dest) {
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
