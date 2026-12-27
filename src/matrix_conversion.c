/**
 * @file matrix_conversion.c
 * @brief Make a vector from a matrix, and a matrix from a vector.
 */

#include <stddef.h>
#include "../include/matrixmath.h"
#include "matrix_layout.h"
#include "values.h"
#include "vector_layout.h"

/** {@inheritdoc} */
struct vector* matrix_to_vector(const struct matrix *matrix) {
  if (!matrix_internal_has_values(matrix) || (matrix->rows > 1 && matrix->columns > 1)) {
    return NULL;
  }
  int value_count = matrix_internal_value_count(matrix);
  struct vector *vector = vector_create(value_count);
  if (vector == NULL) {
    return NULL;
  }
  matrixmath_internal_values_copy(matrix->items, vector->items, value_count);
  return vector;
}

/** {@inheritdoc} */
struct matrix* vector_to_matrix(const struct vector *vector) {
  if (!vector_internal_has_values(vector)) {
    return NULL;
  }
  return matrix_from_array(vector->items, vector->count, 1);
}
