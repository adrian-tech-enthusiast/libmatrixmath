#include <stddef.h>
#include "../../include/matrixmath.h"

/** {@inheritdoc} */
struct matrix *vector_to_matrix(const struct vector *a) {
  // Check the operand is present before reading it.
  if (a == NULL) {
    return NULL;
  }
  // Create the new matrix: one column, one row per vector item.
  struct matrix *object = matrix_create(a->capacity, 1);
  if (object == NULL) {
    return NULL;
  }
  // Copy the values, reading the storage directly; the one-column matrix holds
  // the item i at the contiguous storage index i.
  for (int i = 0; i < a->capacity; i++) {
    double value = a->items[i];
    object->items[i] = value;
  }
  // Return the matrix object.
  return object;
}

/** {@inheritdoc} */
struct vector *matrix_to_vector(const struct matrix *m) {
  // Check the matrix is present before reading it.
  if (m == NULL) {
    return NULL;
  }
  // A matrix with more than one row and more than one column has no single
  // vector that holds it; only a one-row or one-column matrix converts.
  if (m->rows > 1 && m->columns > 1) {
    return NULL;
  }
  // A one-row matrix gives its columns; a one-column matrix gives its rows.
  int value_count;
  if (m->rows == 1) {
    value_count = m->columns;
  } else {
    value_count = m->rows;
  }
  // Create the new Vector to store the result of the operation.
  struct vector *result = vector_create(value_count);
  if (result == NULL) {
    return NULL;
  }
  // Copy the values, reading the storage directly; in both convertible shapes
  // the values sit at the contiguous storage indices 0 to value_count - 1.
  for (int i = 0; i < value_count; i++) {
    double value = m->items[i];
    result->items[i] = value;
  }
  // Return the result of the operation.
  return result;
}
