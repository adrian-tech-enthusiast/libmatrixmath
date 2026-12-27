/**
 * @file matrix_casting.c
 * @brief Turn a vector into a matrix, and a matrix into a vector.
 */
#include <stddef.h>
#include "../../include/matrixmath.h"
#include "../values.h"
#include "../vector/vector_layout.h"
#include "matrix_layout.h"

/** {@inheritdoc} */
struct matrix *vector_to_matrix(const struct vector *vector) {
  if (!vector_has_values(vector)) {
    return NULL;
  }
  return matrix_from_array(vector->items, vector->count, 1);
}

/** {@inheritdoc} */
struct vector *matrix_to_vector(const struct matrix *matrix) {
  if (!matrix_has_values(matrix) || (matrix->rows > 1 && matrix->columns > 1)) {
    return NULL;
  }
  int value_count = matrix_value_count(matrix);
  struct vector *vector = vector_create(value_count);
  if (vector == NULL) {
    return NULL;
  }
  vector_values_copy(matrix->items, vector->items, value_count);
  return vector;
}
