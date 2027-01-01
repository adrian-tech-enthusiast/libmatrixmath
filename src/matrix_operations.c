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
 * @file matrix_operations.c
 * @brief Calculate with matrices.
 */

#include <stdbool.h>
#include <stddef.h>
#include <allocator_overlap.h>
#include <num.h>
#include "../include/matrixmath.h"
#include "matrix_layout.h"
#include "vector_layout.h"

/** {@inheritdoc} */
struct matrix* matrix_create_sum(const struct matrix *first, const struct matrix *second) {
  if (!matrix_has_values(first)) {
    return NULL;
  }
  struct matrix *sums = matrix_create(first->row_count, first->column_count);
  if (matrix_add_into(first, second, sums) != MATRIX_OK) {
    matrix_destroy(&sums);
  }
  return sums;
}

/** {@inheritdoc} */
enum matrix_status matrix_add_into(const struct matrix *first, const struct matrix *second, struct matrix *sums_out) {
  if (!matrix_internal_can_take_results(sums_out, first) || !matrix_internal_can_take_results(sums_out, second)) {
    return MATRIX_BAD_ARGUMENT;
  }
  size_t count = matrix_internal_count_values(first);
  num_add(first->items, second->items, sums_out->items, count);
  return MATRIX_OK;
}

/** {@inheritdoc} */
struct matrix* matrix_create_difference(const struct matrix *first, const struct matrix *second) {
  if (!matrix_has_values(first)) {
    return NULL;
  }
  struct matrix *differences = matrix_create(first->row_count, first->column_count);
  if (matrix_subtract_into(first, second, differences) != MATRIX_OK) {
    matrix_destroy(&differences);
  }
  return differences;
}

/** {@inheritdoc} */
enum matrix_status matrix_subtract_into(const struct matrix *first, const struct matrix *second, struct matrix *differences_out) {
  if (!matrix_internal_can_take_results(differences_out, first) || !matrix_internal_can_take_results(differences_out, second)) {
    return MATRIX_BAD_ARGUMENT;
  }
  size_t count = matrix_internal_count_values(first);
  num_subtract(first->items, second->items, differences_out->items, count);
  return MATRIX_OK;
}

/** {@inheritdoc} */
struct matrix* matrix_create_product(const struct matrix *left, const struct matrix *right) {
  if (!matrix_has_values(left) || !matrix_has_values(right)) {
    return NULL;
  }
  struct matrix *product = matrix_create(left->row_count, right->column_count);
  if (matrix_multiply_into(left, right, product) != MATRIX_OK) {
    matrix_destroy(&product);
  }
  return product;
}

/**
 * Tell whether the sizes of a product and of its two matrices fit together.
 *
 * @param const struct matrix *left
 *   The matrix on the left, or NULL.
 * @param const struct matrix *right
 *   The matrix on the right, or NULL.
 * @param const struct matrix *product
 *   The matrix for the product, or NULL.
 *
 * @return bool
 *   True when all three have values and their sizes fit.
 */
static bool has_sizes_of_product(const struct matrix *left, const struct matrix *right, const struct matrix *product) {
  if (!matrix_has_values(left) || !matrix_has_values(right) || !matrix_has_values(product)) {
    return false;
  }
  return left->column_count == right->row_count && product->row_count == left->row_count && product->column_count == right->column_count;
}

/**
 * Tell whether a matrix can take the product of two others. It can't be one of them, because
 * each of their values is read for several values of the product.
 *
 * @param const struct matrix *left
 *   The matrix on the left, or NULL.
 * @param const struct matrix *right
 *   The matrix on the right, or NULL.
 * @param const struct matrix *product
 *   The matrix for the product, or NULL.
 *
 * @return bool
 *   True when all have values, the sizes fit, and the product shares no memory with the others.
 */
static bool can_take_product(const struct matrix *left, const struct matrix *right, const struct matrix *product) {
  if (!has_sizes_of_product(left, right, product)) {
    return false;
  }
  size_t left_count = matrix_internal_count_values(left);
  size_t right_count = matrix_internal_count_values(right);
  size_t product_count = matrix_internal_count_values(product);
  const struct allocator_block blocks[] = {
    allocator_read_doubles(left->items, left_count),
    allocator_read_doubles(right->items, right_count),
    allocator_written_doubles(product->items, product_count),
  };
  return allocator_are_apart(blocks, sizeof(blocks) / sizeof(blocks[0]));
}

/**
 * Multiply one row by a matrix.
 *
 * Each value of the product is the sum of the products of the row and a column. They are added row
 * after row of the matrix, for all columns at once. So the memory is read from the beginning to the
 * end, and the additions for one value keep their order. On one machine, a product of two matrices
 * with 100 rows took a fifth of the time that it takes column by column. With 3 rows, it took a
 * sixth more.
 *
 * @param const double *row
 *   The row, with one value for each row of the matrix.
 * @param const struct matrix *matrix
 *   The matrix.
 * @param double *product
 *   The row for the product, with a 0 for each column.
 */
static void multiply_row(const double *row, const struct matrix *matrix, double *product) {
  for (size_t i = 0; i < matrix->row_count; i++) {
    const double *matrix_row = &matrix->items[i * matrix->column_count];
    num_add_multiple(row[i], matrix_row, product, matrix->column_count);
  }
}

/** {@inheritdoc} */
enum matrix_status matrix_multiply_into(const struct matrix *left, const struct matrix *right, struct matrix *product_out) {
  if (!can_take_product(left, right, product_out)) {
    return MATRIX_BAD_ARGUMENT;
  }
  size_t count = matrix_internal_count_values(product_out);
  num_clear(product_out->items, count);
  for (size_t row = 0; row < left->row_count; row++) {
    const double *left_row = &left->items[row * left->column_count];
    double *product_row = &product_out->items[row * product_out->column_count];
    multiply_row(left_row, right, product_row);
  }
  return MATRIX_OK;
}

/** {@inheritdoc} */
struct matrix* matrix_create_scaled(const struct matrix *matrix, double factor) {
  if (!matrix_has_values(matrix)) {
    return NULL;
  }
  struct matrix *products = matrix_create(matrix->row_count, matrix->column_count);
  if (matrix_scale_into(matrix, factor, products) != MATRIX_OK) {
    matrix_destroy(&products);
  }
  return products;
}

/** {@inheritdoc} */
enum matrix_status matrix_scale_into(const struct matrix *matrix, double factor, struct matrix *products_out) {
  if (!matrix_internal_can_take_results(products_out, matrix)) {
    return MATRIX_BAD_ARGUMENT;
  }
  size_t count = matrix_internal_count_values(matrix);
  num_scale(factor, matrix->items, products_out->items, count);
  return MATRIX_OK;
}

/** {@inheritdoc} */
struct vector* vector_create_matrix_product(const struct matrix *matrix, const struct vector *vector) {
  if (!matrix_has_values(matrix)) {
    return NULL;
  }
  struct vector *product = vector_create(matrix->row_count);
  if (matrix_multiply_vector_into(matrix, vector, product) != MATRIX_OK) {
    vector_destroy(&product);
  }
  return product;
}

/**
 * Tell whether a vector can take the product of a matrix and another vector. It can't be the
 * other one, because each value of that is read for all values of the product.
 *
 * @param const struct matrix *matrix
 *   The matrix, or NULL.
 * @param const struct vector *vector
 *   The other vector, or NULL.
 * @param const struct vector *product
 *   The vector for the product, or NULL.
 *
 * @return bool
 *   True when all have values, the sizes fit, and the product shares no memory with the others.
 */
static bool can_take_vector_product(const struct matrix *matrix, const struct vector *vector, const struct vector *product) {
  if (!matrix_has_values(matrix) || !vector_has_values(vector) || !vector_has_values(product)) {
    return false;
  }
  if (matrix->column_count != vector->count || product->count != matrix->row_count) {
    return false;
  }
  size_t count = matrix_internal_count_values(matrix);
  const struct allocator_block blocks[] = {
    allocator_read_doubles(matrix->items, count),
    allocator_read_doubles(vector->items, vector->count),
    allocator_written_doubles(product->items, product->count),
  };
  return allocator_are_apart(blocks, sizeof(blocks) / sizeof(blocks[0]));
}

/** {@inheritdoc} */
enum matrix_status matrix_multiply_vector_into(const struct matrix *matrix, const struct vector *vector, struct vector *product_out) {
  if (!can_take_vector_product(matrix, vector, product_out)) {
    return MATRIX_BAD_ARGUMENT;
  }
  for (size_t row = 0; row < matrix->row_count; row++) {
    const double *values = &matrix->items[row * matrix->column_count];
    product_out->items[row] = num_dot_product(values, vector->items, vector->count);
  }
  return MATRIX_OK;
}

/** {@inheritdoc} */
struct matrix* matrix_create_transposed(const struct matrix *matrix) {
  if (!matrix_has_values(matrix)) {
    return NULL;
  }
  struct matrix *transposed = matrix_create(matrix->column_count, matrix->row_count);
  if (matrix_transpose_into(matrix, transposed) != MATRIX_OK) {
    matrix_destroy(&transposed);
  }
  return transposed;
}

/**
 * Tell whether a matrix can take the transposed form of another one. It can't be that one,
 * because a value would take the place of another one that isn't read yet.
 *
 * @param const struct matrix *matrix
 *   The other matrix, or NULL.
 * @param const struct matrix *transposed
 *   The matrix for the result, or NULL.
 *
 * @return bool
 *   True when both have values, the one has as many rows as the other one has columns, and the
 *   other way round, and they share no memory.
 */
static bool can_take_transposed(const struct matrix *matrix, const struct matrix *transposed) {
  if (!matrix_has_values(matrix) || !matrix_has_values(transposed)) {
    return false;
  }
  if (transposed->row_count != matrix->column_count || transposed->column_count != matrix->row_count) {
    return false;
  }
  size_t size = matrix_internal_count_values(matrix) * sizeof(double);
  return !allocator_are_overlapping(matrix->items, size, transposed->items, size);
}

/** {@inheritdoc} */
enum matrix_status matrix_transpose_into(const struct matrix *matrix, struct matrix *transposed_out) {
  if (!can_take_transposed(matrix, transposed_out)) {
    return MATRIX_BAD_ARGUMENT;
  }
  for (size_t row = 0; row < matrix->row_count; row++) {
    const double *values = &matrix->items[row * matrix->column_count];
    for (size_t column = 0; column < matrix->column_count; column++) {
      size_t index = (column * transposed_out->column_count) + row;
      transposed_out->items[index] = values[column];
    }
  }
  return MATRIX_OK;
}
