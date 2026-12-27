/**
 * @file vector_operations.c
 * @brief Calculate with vectors: sums, differences, products, and a function of the caller.
 *
 * Several operations come as a pair: vector_add() creates the vector for its result, and
 * vector_add_dest() writes into one of the caller. Neither calls the other. Both ask
 * vector_layout.h whether the sizes fit, and then the same loop of values.h does the work.
 */

#include <stddef.h>
#include "../include/matrixmath.h"
#include "values.h"
#include "vector_layout.h"

/** {@inheritdoc} */
struct vector* vector_add(const struct vector *a, const struct vector *b) {
  if (!vector_internal_has_same_size(a, b)) {
    return NULL;
  }
  struct vector *sums = vector_create(a->count);
  if (sums == NULL) {
    return NULL;
  }
  matrixmath_internal_values_add(a->items, b->items, sums->items, a->count);
  return sums;
}

/** {@inheritdoc} */
int vector_add_dest(const struct vector *a, const struct vector *b, struct vector *dest) {
  if (!vector_internal_can_take_result(dest, a) || !vector_internal_can_take_result(dest, b)) {
    return 1;
  }
  matrixmath_internal_values_add(a->items, b->items, dest->items, a->count);
  return 0;
}

/** {@inheritdoc} */
struct vector* vector_sub(const struct vector *a, const struct vector *b) {
  if (!vector_internal_has_same_size(a, b)) {
    return NULL;
  }
  struct vector *differences = vector_create(a->count);
  if (differences == NULL) {
    return NULL;
  }
  matrixmath_internal_values_subtract(a->items, b->items, differences->items, a->count);
  return differences;
}

/** {@inheritdoc} */
int vector_sub_dest(const struct vector *a, const struct vector *b, struct vector *dest) {
  if (!vector_internal_can_take_result(dest, a) || !vector_internal_can_take_result(dest, b)) {
    return 1;
  }
  matrixmath_internal_values_subtract(a->items, b->items, dest->items, a->count);
  return 0;
}

/** {@inheritdoc} */
int vector_dot_product(const struct vector *a, const struct vector *b, double *result) {
  if (!vector_internal_has_same_size(a, b) || result == NULL) {
    return 1;
  }
  *result = matrixmath_internal_values_dot_product(a->items, b->items, a->count);
  return 0;
}

/** {@inheritdoc} */
struct vector* vector_hadamard_product(const struct vector *a, const struct vector *b) {
  if (!vector_internal_has_same_size(a, b)) {
    return NULL;
  }
  struct vector *products = vector_create(a->count);
  if (products == NULL) {
    return NULL;
  }
  for (int i = 0; i < a->count; i++) {
    products->items[i] = a->items[i] * b->items[i];
  }
  return products;
}

/** {@inheritdoc} */
struct vector* vector_scalar_mul(double scalar, const struct vector *vector) {
  if (!vector_internal_has_values(vector)) {
    return NULL;
  }
  struct vector *products = vector_create(vector->count);
  if (products == NULL) {
    return NULL;
  }
  matrixmath_internal_values_scale(scalar, vector->items, products->items, vector->count);
  return products;
}

/** {@inheritdoc} */
int vector_scalar_mul_dest(double scalar, const struct vector *vector, struct vector *dest) {
  if (!vector_internal_can_take_result(dest, vector)) {
    return 1;
  }
  matrixmath_internal_values_scale(scalar, vector->items, dest->items, vector->count);
  return 0;
}

/** {@inheritdoc} */
struct vector* vector_scalar_sub(double scalar, const struct vector *vector) {
  if (!vector_internal_has_values(vector)) {
    return NULL;
  }
  struct vector *differences = vector_create(vector->count);
  if (differences == NULL) {
    return NULL;
  }
  for (int i = 0; i < vector->count; i++) {
    differences->items[i] = scalar - vector->items[i];
  }
  return differences;
}

/** {@inheritdoc} */
int vector_walk(struct vector *vector, vector_walk_function callback) {
  if (!vector_internal_has_values(vector) || callback == NULL) {
    return 1;
  }
  for (int i = 0; i < vector->count; i++) {
    vector->items[i] = callback(vector->items[i]);
  }
  return 0;
}
