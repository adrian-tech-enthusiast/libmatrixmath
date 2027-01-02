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
 * @brief Calculate with vectors, and join them.
 */

#include <math.h>
#include <stddef.h>
#include <num.h>
#include "../include/matrixmath.h"
#include "vector_layout.h"

/** {@inheritdoc} */
struct vector* vector_create_sum(const struct vector *first, const struct vector *second) {
  if (!vector_has_values(first)) {
    return NULL;
  }
  struct vector *sums = vector_create(first->count);
  if (vector_add_into(first, second, sums) != MATRIX_OK) {
    vector_destroy(&sums);
  }
  return sums;
}

/** {@inheritdoc} */
enum matrix_status vector_add_into(const struct vector *first, const struct vector *second, struct vector *sums_out) {
  if (!vector_internal_can_take_results(sums_out, first) || !vector_internal_can_take_results(sums_out, second)) {
    return MATRIX_BAD_ARGUMENT;
  }
  num_add(first->items, second->items, sums_out->items, first->count);
  return MATRIX_OK;
}

/** {@inheritdoc} */
struct vector* vector_create_difference(const struct vector *first, const struct vector *second) {
  if (!vector_has_values(first)) {
    return NULL;
  }
  struct vector *differences = vector_create(first->count);
  if (vector_subtract_into(first, second, differences) != MATRIX_OK) {
    vector_destroy(&differences);
  }
  return differences;
}

/** {@inheritdoc} */
enum matrix_status vector_subtract_into(const struct vector *first, const struct vector *second, struct vector *differences_out) {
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
  if (!vector_internal_has_same_size(first, second)) {
    *product_out = NAN;
    return MATRIX_BAD_ARGUMENT;
  }

  // The place may be one of the values, so nothing is written before they are read.
  *product_out = num_dot_product(first->items, second->items, first->count);
  return MATRIX_OK;
}

/** {@inheritdoc} */
struct vector* vector_create_value_products(const struct vector *first, const struct vector *second) {
  if (!vector_has_values(first)) {
    return NULL;
  }
  struct vector *products = vector_create(first->count);
  if (vector_multiply_values_into(first, second, products) != MATRIX_OK) {
    vector_destroy(&products);
  }
  return products;
}

/** {@inheritdoc} */
enum matrix_status vector_multiply_values_into(const struct vector *first, const struct vector *second, struct vector *products_out) {
  if (!vector_internal_can_take_results(products_out, first) || !vector_internal_can_take_results(products_out, second)) {
    return MATRIX_BAD_ARGUMENT;
  }
  num_multiply(first->items, second->items, products_out->items, first->count);
  return MATRIX_OK;
}

/** {@inheritdoc} */
struct vector* vector_create_scaled(const struct vector *vector, double factor) {
  if (!vector_has_values(vector)) {
    return NULL;
  }
  struct vector *products = vector_create(vector->count);
  if (vector_scale_into(vector, factor, products) != MATRIX_OK) {
    vector_destroy(&products);
  }
  return products;
}

/** {@inheritdoc} */
enum matrix_status vector_scale_into(const struct vector *vector, double factor, struct vector *products_out) {
  if (!vector_internal_can_take_results(products_out, vector)) {
    return MATRIX_BAD_ARGUMENT;
  }
  num_scale(factor, vector->items, products_out->items, vector->count);
  return MATRIX_OK;
}

/** {@inheritdoc} */
enum matrix_status vector_join_into(const struct vector *first, const struct vector *second, struct vector *joined_out) {
  if (!vector_internal_can_take_both(first, second, joined_out)) {
    return MATRIX_BAD_ARGUMENT;
  }
  double *behind_first = &joined_out->items[first->count];
  num_copy(first->items, joined_out->items, first->count);
  num_copy(second->items, behind_first, second->count);
  return MATRIX_OK;
}

/** {@inheritdoc} */
struct vector* vector_create_joined(const struct vector *first, const struct vector *second) {
  if (!vector_has_values(first) || !vector_has_values(second)) {
    return NULL;
  }

  // The sum always fits, but its bytes may not: vector_create() refuses it then.
  struct vector *joined = vector_create(first->count + second->count);
  if (vector_join_into(first, second, joined) != MATRIX_OK) {
    vector_destroy(&joined);
  }
  return joined;
}

/** {@inheritdoc} */
enum matrix_status vector_change_each(struct vector *vector, vector_change_function change, void *context) {
  if (!vector_has_values(vector) || change == NULL) {
    return MATRIX_BAD_ARGUMENT;
  }
  for (size_t i = 0; i < vector->count; i++) {
    vector->items[i] = change(vector->items[i], context);
  }
  return MATRIX_OK;
}
