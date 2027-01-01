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
 * @brief Calculate with vectors.
 */

#include <math.h>
#include <stddef.h>
#include <num.h>
#include "../include/matrixmath.h"
#include "vector_layout.h"

/** {@inheritdoc} */
struct vector* vector_add(const struct vector *first, const struct vector *second) {
  if (!vector_has_values(first)) {
    return NULL;
  }
  struct vector *sums = vector_create(first->count);
  if (vector_add_dest(first, second, sums) != MATRIX_OK) {
    vector_destroy(&sums);
  }
  return sums;
}

/** {@inheritdoc} */
enum matrix_status vector_add_dest(const struct vector *first, const struct vector *second, struct vector *sums_out) {
  if (!vector_internal_can_take_results(sums_out, first) || !vector_internal_can_take_results(sums_out, second)) {
    return MATRIX_BAD_ARGUMENT;
  }
  num_add(first->items, second->items, sums_out->items, first->count);
  return MATRIX_OK;
}

/** {@inheritdoc} */
struct vector* vector_sub(const struct vector *first, const struct vector *second) {
  if (!vector_has_values(first)) {
    return NULL;
  }
  struct vector *differences = vector_create(first->count);
  if (vector_sub_dest(first, second, differences) != MATRIX_OK) {
    vector_destroy(&differences);
  }
  return differences;
}

/** {@inheritdoc} */
enum matrix_status vector_sub_dest(const struct vector *first, const struct vector *second, struct vector *differences_out) {
  if (!vector_internal_can_take_results(differences_out, first) || !vector_internal_can_take_results(differences_out, second)) {
    return MATRIX_BAD_ARGUMENT;
  }
  num_subtract(first->items, second->items, differences_out->items, first->count);
  return MATRIX_OK;
}

/** {@inheritdoc} */
enum matrix_status vector_dot_product(const struct vector *first, const struct vector *second, double *product_out) {
  if (product_out == NULL) {
    return MATRIX_BAD_ARGUMENT;
  }
  *product_out = NAN;
  if (!vector_internal_has_same_size(first, second)) {
    return MATRIX_BAD_ARGUMENT;
  }
  *product_out = num_dot_product(first->items, second->items, first->count);
  return MATRIX_OK;
}

/** {@inheritdoc} */
struct vector* vector_hadamard_product(const struct vector *first, const struct vector *second) {
  if (!vector_has_values(first)) {
    return NULL;
  }
  struct vector *products = vector_create(first->count);
  if (vector_hadamard_product_dest(first, second, products) != MATRIX_OK) {
    vector_destroy(&products);
  }
  return products;
}

/** {@inheritdoc} */
enum matrix_status vector_hadamard_product_dest(const struct vector *first, const struct vector *second, struct vector *products_out) {
  if (!vector_internal_can_take_results(products_out, first) || !vector_internal_can_take_results(products_out, second)) {
    return MATRIX_BAD_ARGUMENT;
  }
  num_multiply(first->items, second->items, products_out->items, first->count);
  return MATRIX_OK;
}

/** {@inheritdoc} */
struct vector* vector_scalar_mul(const struct vector *vector, double factor) {
  if (!vector_has_values(vector)) {
    return NULL;
  }
  struct vector *products = vector_create(vector->count);
  if (vector_scalar_mul_dest(vector, factor, products) != MATRIX_OK) {
    vector_destroy(&products);
  }
  return products;
}

/** {@inheritdoc} */
enum matrix_status vector_scalar_mul_dest(const struct vector *vector, double factor, struct vector *products_out) {
  if (!vector_internal_can_take_results(products_out, vector)) {
    return MATRIX_BAD_ARGUMENT;
  }
  num_scale(factor, vector->items, products_out->items, vector->count);
  return MATRIX_OK;
}

/** {@inheritdoc} */
struct vector* vector_scalar_sub(const struct vector *vector, double number) {
  if (!vector_has_values(vector)) {
    return NULL;
  }
  struct vector *differences = vector_create(vector->count);
  if (vector_scalar_sub_dest(vector, number, differences) != MATRIX_OK) {
    vector_destroy(&differences);
  }
  return differences;
}

/** {@inheritdoc} */
enum matrix_status vector_scalar_sub_dest(const struct vector *vector, double number, struct vector *differences_out) {
  if (!vector_internal_can_take_results(differences_out, vector)) {
    return MATRIX_BAD_ARGUMENT;
  }
  for (size_t i = 0; i < vector->count; i++) {
    differences_out->items[i] = number - vector->items[i];
  }
  return MATRIX_OK;
}

/** {@inheritdoc} */
enum matrix_status vector_walk(struct vector *vector, vector_walk_function change) {
  if (!vector_has_values(vector) || change == NULL) {
    return MATRIX_BAD_ARGUMENT;
  }
  for (size_t i = 0; i < vector->count; i++) {
    vector->items[i] = change(vector->items[i]);
  }
  return MATRIX_OK;
}
