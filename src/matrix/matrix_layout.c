/**
 * @file matrix_layout.c
 * @brief The size of a matrix: how many values it has, and whether another one has the same.
 */
#include <stddef.h>
#include "matrix_layout.h"

/** {@inheritdoc} */
int matrix_value_count(const struct matrix *object) {
  return object->rows * object->columns;
}

/** {@inheritdoc} */
int matrix_has_same_size(const struct matrix *a, const struct matrix *b) {
  if (a == NULL || b == NULL) {
    return 0;
  }
  return a->rows == b->rows && a->columns == b->columns;
}
