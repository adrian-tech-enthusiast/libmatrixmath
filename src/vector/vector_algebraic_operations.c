/**
 * @file vector_algebraic_operations.c
 * @brief Calculate with vectors: sums, differences and products.
 */
#include <stddef.h>
#include "../../include/matrixmath.h"
#include "../values.h"

/**
 * Tell whether two vectors are there and have the same number of values.
 *
 * @param const struct vector *a
 *   The first vector, or NULL.
 * @param const struct vector *b
 *   The second vector, or NULL.
 *
 * @return int
 *   1 when both are there and have the same size, otherwise 0.
 */
static int vectors_have_same_size(const struct vector *a, const struct vector *b) {
  return a != NULL && b != NULL && a->count == b->count;
}

/** {@inheritdoc} */
struct vector *vector_add(const struct vector *a, const struct vector *b) {
  if (!vectors_have_same_size(a, b)) {
    return NULL;
  }
  struct vector *sums = vector_create(a->count);
  if (sums == NULL) {
    return NULL;
  }
  vector_values_add(a->items, b->items, sums->items, a->count);
  return sums;
}

/** {@inheritdoc} */
int vector_add_dest(const struct vector *a, const struct vector *b, struct vector *dest) {
  if (!vectors_have_same_size(a, b) || !vectors_have_same_size(a, dest)) {
    return 1;
  }
  vector_values_add(a->items, b->items, dest->items, a->count);
  return 0;
}

/** {@inheritdoc} */
struct vector *vector_sub(const struct vector *a, const struct vector *b) {
  if (!vectors_have_same_size(a, b)) {
    return NULL;
  }
  struct vector *differences = vector_create(a->count);
  if (differences == NULL) {
    return NULL;
  }
  vector_values_subtract(a->items, b->items, differences->items, a->count);
  return differences;
}

/** {@inheritdoc} */
int vector_sub_dest(const struct vector *a, const struct vector *b, struct vector *dest) {
  if (!vectors_have_same_size(a, b) || !vectors_have_same_size(a, dest)) {
    return 1;
  }
  vector_values_subtract(a->items, b->items, dest->items, a->count);
  return 0;
}

/** {@inheritdoc} */
int vector_dot_product(const struct vector *a, const struct vector *b, double *result) {
  if (!vectors_have_same_size(a, b) || result == NULL) {
    return 1;
  }
  double sum = 0.0;
  for (int i = 0; i < a->count; i++) {
    double product = a->items[i] * b->items[i];
    sum = sum + product;
  }
  *result = sum;
  return 0;
}

/** {@inheritdoc} */
struct vector *vector_hadamard_product(const struct vector *a, const struct vector *b) {
  if (!vectors_have_same_size(a, b)) {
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
struct vector *vector_scalar_mul(double scalar, const struct vector *vector) {
  if (vector == NULL) {
    return NULL;
  }
  struct vector *products = vector_create(vector->count);
  if (products == NULL) {
    return NULL;
  }
  vector_values_scale(scalar, vector->items, products->items, vector->count);
  return products;
}

/** {@inheritdoc} */
int vector_scalar_mul_dest(double scalar, const struct vector *vector, struct vector *dest) {
  if (!vectors_have_same_size(vector, dest)) {
    return 1;
  }
  vector_values_scale(scalar, vector->items, dest->items, vector->count);
  return 0;
}

/** {@inheritdoc} */
struct vector *vector_scalar_sub(double scalar, const struct vector *vector) {
  if (vector == NULL) {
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
