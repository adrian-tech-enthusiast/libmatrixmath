/**
 * @file matrix_layout.c
 * @brief The size of a matrix: whether it has values, how many, and whether another one has the same.
 */
#include <stddef.h>
#include "matrix_layout.h"

/**
 * Tell whether a matrix is there and has values.
 *
 * It stands apart from matrix_has_values() for the speed: inside a shared
 * library, the compiler can only inline a static function.
 *
 * @param const struct matrix *matrix
 *   The matrix, or NULL.
 *
 * @return int
 *   1 when it has at least one row and one column, otherwise 0.
 */
static int has_values(const struct matrix *matrix) {
  return matrix != NULL && matrix->rows > 0 && matrix->columns > 0;
}

/** {@inheritdoc} */
int matrix_has_values(const struct matrix *matrix) {
  return has_values(matrix);
}

/** {@inheritdoc} */
int matrix_value_count(const struct matrix *matrix) {
  return matrix->rows * matrix->columns;
}

/** {@inheritdoc} */
int matrix_has_same_size(const struct matrix *a, const struct matrix *b) {
  if (!has_values(a) || !has_values(b)) {
    return 0;
  }
  return a->rows == b->rows && a->columns == b->columns;
}
