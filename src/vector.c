/**
 * @file vector.c
 * @brief Create, fill, copy, join and free vectors.
 *
 * There are two ways to copy: vector_copy() writes the values into a vector that is there, and
 * vector_clone() creates a new vector with the same values.
 */

#include <limits.h>
#include <stddef.h>
#include <allocator.h>
#include "../include/matrixmath.h"
#include "values.h"
#include "vector_layout.h"

/** {@inheritdoc} */
struct vector* vector_create(int count) {
  if (count <= 0) {
    return NULL;
  }
  struct vector *vector = allocator_allocate(1, sizeof(*vector));
  if (vector == NULL) {
    return NULL;
  }
  vector->count = count;
  vector->items = allocator_allocate_zeroed((size_t)count, sizeof(double));
  if (vector->items == NULL) {
    vector_destroy(vector);
    return NULL;
  }
  return vector;
}

/** {@inheritdoc} */
struct vector* vector_create_with_value(int count, double value) {
  struct vector *vector = vector_create(count);
  if (vector == NULL) {
    return NULL;
  }
  matrixmath_internal_values_fill(vector->items, count, value);
  return vector;
}

/** {@inheritdoc} */
int vector_fill(struct vector *vector, double value) {
  if (!vector_internal_has_values(vector)) {
    return 1;
  }
  matrixmath_internal_values_fill(vector->items, vector->count, value);
  return 0;
}

/** {@inheritdoc} */
int vector_copy(const struct vector *source, struct vector *dest) {
  if (!vector_internal_can_take_result(dest, source)) {
    return 1;
  }
  matrixmath_internal_values_copy(source->items, dest->items, source->count);
  return 0;
}

/** {@inheritdoc} */
struct vector* vector_clone(const struct vector *vector) {
  if (!vector_internal_has_values(vector)) {
    return NULL;
  }
  struct vector *copy = vector_create(vector->count);
  if (copy == NULL) {
    return NULL;
  }
  matrixmath_internal_values_copy(vector->items, copy->items, vector->count);
  return copy;
}

/** {@inheritdoc} */
struct vector* vector_concatenate(const struct vector *a, const struct vector *b) {
  if (!vector_internal_has_values(a) || !vector_internal_has_values(b)) {
    return NULL;
  }
  // An int counts the values, so a longer result can't exist.
  if (a->count > INT_MAX - b->count) {
    return NULL;
  }
  int count = a->count + b->count;
  struct vector *result = vector_create(count);
  if (result == NULL) {
    return NULL;
  }
  double *behind_a = &result->items[a->count];
  matrixmath_internal_values_copy(a->items, result->items, a->count);
  matrixmath_internal_values_copy(b->items, behind_a, b->count);
  return result;
}

/** {@inheritdoc} */
void vector_destroy(struct vector *vector) {
  if (vector == NULL) {
    return;
  }
  // The values are missing when their allocation failed; freeing NULL is fine.
  allocator_free(vector->items);
  allocator_free(vector);
}
