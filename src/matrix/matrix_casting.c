/**
 * @file matrix_casting.c
 * @brief Turn a vector into a matrix, and a matrix into a vector.
 */
#include <stddef.h>
#include "../../include/matrixmath.h"
#include "../values.h"
#include "matrix_layout.h"

/** {@inheritdoc} */
struct matrix *vector_to_matrix(const struct vector *a) {
  if (a == NULL) {
    return NULL;
  }
  return matrix_from_array(a->items, a->capacity, 1);
}

/** {@inheritdoc} */
struct vector *matrix_to_vector(const struct matrix *m) {
  if (m == NULL || (m->rows > 1 && m->columns > 1)) {
    return NULL;
  }
  int value_count = matrix_value_count(m);
  struct vector *result = vector_create(value_count);
  if (result == NULL) {
    return NULL;
  }
  vector_values_copy(m->items, result->items, value_count);
  return result;
}
