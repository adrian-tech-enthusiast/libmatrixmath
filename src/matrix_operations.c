/**
 * @file matrix_operations.c
 * @brief Calculate with matrices: sums, differences, products and the transpose.
 *
 * Several operations come as a pair: matrix_add() creates the matrix for its result, and
 * matrix_add_dest() writes into one of the caller. Neither calls the other. Both ask
 * matrix_layout.h whether the sizes fit, and then the same loop of values.h does the work.
 */

#include <stddef.h>
#include "../include/matrixmath.h"
#include "matrix_layout.h"
#include "values.h"
#include "vector_layout.h"

/** {@inheritdoc} */
struct matrix* matrix_add(const struct matrix *a, const struct matrix *b) {
  if (!matrix_internal_has_same_size(a, b)) {
    return NULL;
  }
  struct matrix *sums = matrix_create(a->rows, a->columns);
  if (sums == NULL) {
    return NULL;
  }
  int value_count = matrix_internal_value_count(a);
  matrixmath_internal_values_add(a->items, b->items, sums->items, value_count);
  return sums;
}

/** {@inheritdoc} */
int matrix_add_dest(const struct matrix *a, const struct matrix *b, struct matrix *dest) {
  if (!matrix_internal_can_take_result(dest, a) || !matrix_internal_can_take_result(dest, b)) {
    return 1;
  }
  int value_count = matrix_internal_value_count(a);
  matrixmath_internal_values_add(a->items, b->items, dest->items, value_count);
  return 0;
}

/** {@inheritdoc} */
struct matrix* matrix_sub(const struct matrix *a, const struct matrix *b) {
  if (!matrix_internal_has_same_size(a, b)) {
    return NULL;
  }
  struct matrix *differences = matrix_create(a->rows, a->columns);
  if (differences == NULL) {
    return NULL;
  }
  int value_count = matrix_internal_value_count(a);
  matrixmath_internal_values_subtract(a->items, b->items, differences->items, value_count);
  return differences;
}

/** {@inheritdoc} */
int matrix_sub_dest(const struct matrix *a, const struct matrix *b, struct matrix *dest) {
  if (!matrix_internal_can_take_result(dest, a) || !matrix_internal_can_take_result(dest, b)) {
    return 1;
  }
  int value_count = matrix_internal_value_count(a);
  matrixmath_internal_values_subtract(a->items, b->items, dest->items, value_count);
  return 0;
}

/**
 * Add a multiple of one row to another one.
 *
 * @param double factor
 *   What each value of the row is multiplied by.
 * @param const double *row
 *   The row.
 * @param double *sums
 *   The row that the products are added to.
 * @param int count
 *   The number of values in each of them.
 */
static void add_multiple(double factor, const double *row, double *sums, int count) {
  for (int i = 0; i < count; i++) {
    double product = factor * row[i];
    sums[i] = sums[i] + product;
  }
}

/**
 * Multiply one row by a matrix.
 *
 * Each value of the product is the sum of the products of the row and a column.
 * They are added row after row of the matrix, for all columns at once. So the
 * memory is read from the beginning to the end, which is much faster for a large
 * matrix, and the additions for one value keep their order.
 *
 * @param const double *row
 *   The row, with one value for each row of the matrix.
 * @param const struct matrix *matrix
 *   The matrix.
 * @param double *product
 *   The row for the product, with one value for each column. All of them are 0.
 */
static void multiply_row(const double *row, const struct matrix *matrix, double *product) {
  for (int i = 0; i < matrix->rows; i++) {
    const double *matrix_row = &matrix->items[i * matrix->columns];
    add_multiple(row[i], matrix_row, product, matrix->columns);
  }
}

/** {@inheritdoc} */
struct matrix* matrix_mul(const struct matrix *a, const struct matrix *b) {
  if (!matrix_internal_has_values(a) || !matrix_internal_has_values(b) || a->columns != b->rows) {
    return NULL;
  }
  struct matrix *product = matrix_create(a->rows, b->columns);
  if (product == NULL) {
    return NULL;
  }
  for (int row = 0; row < a->rows; row++) {
    const double *a_row = &a->items[row * a->columns];
    double *product_row = &product->items[row * product->columns];
    multiply_row(a_row, b, product_row);
  }
  return product;
}

/** {@inheritdoc} */
struct matrix* matrix_scalar_mul(double scalar, const struct matrix *matrix) {
  if (!matrix_internal_has_values(matrix)) {
    return NULL;
  }
  struct matrix *products = matrix_create(matrix->rows, matrix->columns);
  if (products == NULL) {
    return NULL;
  }
  int value_count = matrix_internal_value_count(matrix);
  matrixmath_internal_values_scale(scalar, matrix->items, products->items, value_count);
  return products;
}

/** {@inheritdoc} */
int matrix_scalar_mul_dest(double scalar, const struct matrix *matrix, struct matrix *dest) {
  if (!matrix_internal_can_take_result(dest, matrix)) {
    return 1;
  }
  int value_count = matrix_internal_value_count(matrix);
  matrixmath_internal_values_scale(scalar, matrix->items, dest->items, value_count);
  return 0;
}

/** {@inheritdoc} */
struct vector* matrix_mul_vector(const struct matrix *matrix, const struct vector *vector) {
  if (!matrix_internal_has_values(matrix) || !vector_internal_has_values(vector) || matrix->columns != vector->count) {
    return NULL;
  }
  struct vector *product = vector_create(matrix->rows);
  if (product == NULL) {
    return NULL;
  }
  for (int row = 0; row < matrix->rows; row++) {
    const double *values = &matrix->items[row * matrix->columns];
    product->items[row] = matrixmath_internal_values_dot_product(values, vector->items, vector->count);
  }
  return product;
}

/** {@inheritdoc} */
struct matrix* matrix_transpose(const struct matrix *matrix) {
  if (!matrix_internal_has_values(matrix)) {
    return NULL;
  }
  struct matrix *transposed = matrix_create(matrix->columns, matrix->rows);
  if (transposed == NULL) {
    return NULL;
  }
  for (int row = 0; row < matrix->rows; row++) {
    const double *values = &matrix->items[row * matrix->columns];
    for (int column = 0; column < matrix->columns; column++) {
      int transposed_index = (column * transposed->columns) + row;
      transposed->items[transposed_index] = values[column];
    }
  }
  return transposed;
}
