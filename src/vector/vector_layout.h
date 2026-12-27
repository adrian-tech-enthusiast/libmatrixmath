/**
 * @file vector_layout.h
 * @brief The size of a vector: whether it has values, and whether another one has as many.
 */
#ifndef VECTOR_LAYOUT_H
#define VECTOR_LAYOUT_H

#include "../../include/matrixmath.h"

/**
 * Tell whether a vector is there and has values.
 *
 * @param const struct vector *vector
 *   The vector, or NULL.
 *
 * @return int
 *   1 when it has at least one value, otherwise 0. A struct that was only set
 *   to 0 has none.
 */
int vector_has_values(const struct vector *vector);

/**
 * Tell whether two vectors have values, and the same number of them.
 *
 * @param const struct vector *a
 *   The first vector, or NULL.
 * @param const struct vector *b
 *   The second vector, or NULL.
 *
 * @return int
 *   1 when both have as many values, and at least one, otherwise 0.
 */
int vector_has_same_size(const struct vector *a, const struct vector *b);

#endif // VECTOR_LAYOUT_H
