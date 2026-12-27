/**
 * @file vector_layout.c
 * @brief The size of a vector, and its values one by one.
 */

#include <stddef.h>
#include "values.h"
#include "vector_layout.h"

/**
 * Tell whether a vector is there and has values.
 *
 * It stands apart from vector_internal_has_values() for the speed: inside a shared
 * library, the compiler can only inline a static function. vector_get() and
 * vector_set() stand in this file for the same reason.
 *
 * @param const struct vector *vector
 *   The vector, or NULL.
 *
 * @return int
 *   1 when it has at least one value, otherwise 0.
 */
static int has_values(const struct vector *vector) {
  return vector != NULL && vector->items != NULL && vector->count > 0;
}

/**
 * Tell whether two vectors have values, and the same number of them. It stands
 * apart for the same reason.
 *
 * @param const struct vector *a
 *   The first vector, or NULL.
 * @param const struct vector *b
 *   The second vector, or NULL.
 *
 * @return int
 *   1 when both have as many values, and at least one, otherwise 0.
 */
static int has_same_size(const struct vector *a, const struct vector *b) {
  return has_values(a) && has_values(b) && a->count == b->count;
}

/** {@inheritdoc} */
int vector_internal_has_values(const struct vector *vector) {
  return has_values(vector);
}

/** {@inheritdoc} */
int vector_internal_has_same_size(const struct vector *a, const struct vector *b) {
  return has_same_size(a, b);
}

/** {@inheritdoc} */
int vector_internal_can_take_result(const struct vector *dest, const struct vector *operand) {
  if (!has_same_size(dest, operand)) {
    return 0;
  }
  return matrixmath_internal_values_can_replace(operand->items, dest->items, dest->count);
}

/**
 * Tell whether a vector is there and has a position.
 *
 * @param const struct vector *vector
 *   The vector, or NULL.
 * @param int index
 *   The position.
 *
 * @return int
 *   1 when it has, otherwise 0.
 */
static int has_position(const struct vector *vector, int index) {
  return has_values(vector) && index >= 0 && index < vector->count;
}

/** {@inheritdoc} */
double *vector_get(const struct vector *vector, int index) {
  if (!has_position(vector, index)) {
    return NULL;
  }
  return &vector->items[index];
}

/** {@inheritdoc} */
double *vector_set(struct vector *vector, int index, double value) {
  if (!has_position(vector, index)) {
    return NULL;
  }
  vector->items[index] = value;
  return &vector->items[index];
}
