/*
  +----------------------------------------------------------------------+
  | Copyright 2024-2026 Adrián Morelos                                   |
  +----------------------------------------------------------------------+
  | This source file is subject to the Apache License 2.0 that is        |
  | bundled with this package in the file LICENSE, and is available      |
  | through the World Wide Web at                                        |
  | <https://www.apache.org/licenses/LICENSE-2.0>.                       |
  |                                                                      |
  | SPDX-License-Identifier: Apache-2.0                                  |
  +----------------------------------------------------------------------+
  | Author: Adrián Morelos <https://github.com/adrian-tech-enthusiast>   |
  +----------------------------------------------------------------------+
*/

/**
 * @file vector_operations.c
 * @brief Calculate with vectors: sums, differences, products, and a function of the caller.
 *
 * Each operation that gives a vector comes as a pair. vector_add_dest() asks vector_layout.h
 * whether the sizes fit, and lets a loop write into a vector of the caller. vector_add() creates
 * the vector, calls vector_add_dest(), and frees the vector again when that refuses the call.
 */

#include <stddef.h>
#include <num.h>
#include "../include/matrixmath.h"
#include "vector_layout.h"

/** {@inheritdoc} */
struct vector* vector_add(const struct vector *a, const struct vector *b) {
  if (!vector_internal_has_values(a)) {
    return NULL;
  }
  struct vector *sums = vector_create(a->count);
  if (vector_add_dest(a, b, sums) != 0) {
    vector_destroy(sums);
    return NULL;
  }
  return sums;
}

/** {@inheritdoc} */
int vector_add_dest(const struct vector *a, const struct vector *b, struct vector *dest) {
  if (!vector_internal_can_take_result(dest, a) || !vector_internal_can_take_result(dest, b)) {
    return 1;
  }
  num_add(a->items, b->items, dest->items, (size_t)a->count);
  return 0;
}

/** {@inheritdoc} */
struct vector* vector_sub(const struct vector *a, const struct vector *b) {
  if (!vector_internal_has_values(a)) {
    return NULL;
  }
  struct vector *differences = vector_create(a->count);
  if (vector_sub_dest(a, b, differences) != 0) {
    vector_destroy(differences);
    return NULL;
  }
  return differences;
}

/** {@inheritdoc} */
int vector_sub_dest(const struct vector *a, const struct vector *b, struct vector *dest) {
  if (!vector_internal_can_take_result(dest, a) || !vector_internal_can_take_result(dest, b)) {
    return 1;
  }
  num_subtract(a->items, b->items, dest->items, (size_t)a->count);
  return 0;
}

/** {@inheritdoc} */
int vector_dot_product(const struct vector *a, const struct vector *b, double *result) {
  if (!vector_internal_has_same_size(a, b) || result == NULL) {
    return 1;
  }
  *result = num_sum_products(0.0, a->items, b->items, (size_t)a->count);
  return 0;
}

/** {@inheritdoc} */
struct vector* vector_hadamard_product(const struct vector *a, const struct vector *b) {
  if (!vector_internal_has_values(a)) {
    return NULL;
  }
  struct vector *products = vector_create(a->count);
  if (vector_hadamard_product_dest(a, b, products) != 0) {
    vector_destroy(products);
    return NULL;
  }
  return products;
}

/** {@inheritdoc} */
int vector_hadamard_product_dest(const struct vector *a, const struct vector *b, struct vector *dest) {
  if (!vector_internal_can_take_result(dest, a) || !vector_internal_can_take_result(dest, b)) {
    return 1;
  }
  num_multiply(a->items, b->items, dest->items, (size_t)a->count);
  return 0;
}

/** {@inheritdoc} */
struct vector* vector_scalar_mul(double scalar, const struct vector *vector) {
  if (!vector_internal_has_values(vector)) {
    return NULL;
  }
  struct vector *products = vector_create(vector->count);
  if (vector_scalar_mul_dest(scalar, vector, products) != 0) {
    vector_destroy(products);
    return NULL;
  }
  return products;
}

/** {@inheritdoc} */
int vector_scalar_mul_dest(double scalar, const struct vector *vector, struct vector *dest) {
  if (!vector_internal_can_take_result(dest, vector)) {
    return 1;
  }
  num_scale(scalar, vector->items, dest->items, (size_t)vector->count);
  return 0;
}

/** {@inheritdoc} */
struct vector* vector_scalar_sub(double scalar, const struct vector *vector) {
  if (!vector_internal_has_values(vector)) {
    return NULL;
  }
  struct vector *differences = vector_create(vector->count);
  if (vector_scalar_sub_dest(scalar, vector, differences) != 0) {
    vector_destroy(differences);
    return NULL;
  }
  return differences;
}

/** {@inheritdoc} */
int vector_scalar_sub_dest(double scalar, const struct vector *vector, struct vector *dest) {
  if (!vector_internal_can_take_result(dest, vector)) {
    return 1;
  }
  for (int i = 0; i < vector->count; i++) {
    dest->items[i] = scalar - vector->items[i];
  }
  return 0;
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
