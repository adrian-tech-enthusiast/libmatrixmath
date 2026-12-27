/**
 * @file vector_layout.c
 * @brief The size of a vector: whether it has values, and whether another one has as many.
 */

#include <stddef.h>
#include "vector_layout.h"

/**
 * Tell whether a vector is there and has values.
 *
 * It stands apart from vector_has_values() for the speed: inside a shared
 * library, the compiler can only inline a static function.
 *
 * @param const struct vector *vector
 *   The vector, or NULL.
 *
 * @return int
 *   1 when it has at least one value, otherwise 0.
 */
static int has_values(const struct vector *vector) {
  return vector != NULL && vector->count > 0;
}

/** {@inheritdoc} */
int vector_has_values(const struct vector *vector) {
  return has_values(vector);
}

/** {@inheritdoc} */
int vector_has_same_size(const struct vector *a, const struct vector *b) {
  return has_values(a) && has_values(b) && a->count == b->count;
}
