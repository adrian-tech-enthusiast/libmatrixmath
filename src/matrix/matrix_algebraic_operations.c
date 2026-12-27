/**
 * @file matrix_algebraic_operations.c
 * @brief Calculate with matrices: sums, differences, products and the transpose.
 */
#include <stddef.h>
#include "../../include/matrixmath.h"
#include "../values.h"
#include "../vector/vector_layout.h"
#include "matrix_layout.h"

/** {@inheritdoc} */
struct matrix *matrix_add(const struct matrix *a, const struct matrix *b) {
  if (!matrix_has_same_size(a, b)) {
    return NULL;
  }
  struct matrix *sums = matrix_create(a->rows, a->columns);
  if (sums == NULL) {
    return NULL;
  }
  int value_count = matrix_value_count(a);
  vector_values_add(a->items, b->items, sums->items, value_count);
  return sums;
}

/** {@inheritdoc} */
int matrix_add_dest(const struct matrix *a, const struct matrix *b, struct matrix *dest) {
  if (!matrix_has_same_size(a, b) || !matrix_has_same_size(a, dest)) {
    return 1;
  }
  int value_count = matrix_value_count(a);
  vector_values_add(a->items, b->items, dest->items, value_count);
  return 0;
}

/** {@inheritdoc} */
struct matrix *matrix_sub(const struct matrix *a, const struct matrix *b) {
  if (!matrix_has_same_size(a, b)) {
    return NULL;
  }
  struct matrix *differences = matrix_create(a->rows, a->columns);
  if (differences == NULL) {
    return NULL;
  }
  int value_count = matrix_value_count(a);
  vector_values_subtract(a->items, b->items, differences->items, value_count);
  return differences;
}

/** {@inheritdoc} */
int matrix_sub_dest(const struct matrix *a, const struct matrix *b, struct matrix *dest) {
  if (!matrix_has_same_size(a, b) || !matrix_has_same_size(a, dest)) {
    return 1;
  }
  int value_count = matrix_value_count(a);
  vector_values_subtract(a->items, b->items, dest->items, value_count);
  return 0;
}

/**
 * Multiply a row by a column: the sum of the products of their values.
 *
 * The products are added one after the other, from the first to the last.
 *
 * @param const double *row
 *   The first value of the row. The others follow it.
 * @param const double *column
 *   The first value of the column.
 * @param int step
 *   How far apart the values of the column stand.
 * @param int count
 *   The number of values in each of them.
 *
 * @return double
 *   The sum.
 */
static double multiply_row_by_column(const double *row, const double *column, int step, int count) {
  double sum = 0.0;
  for (int i = 0; i < count; i++) {
    double product = row[i] * column[i * step];
    sum = sum + product;
  }
  return sum;
}

/** {@inheritdoc} */
struct matrix *matrix_mul(const struct matrix *a, const struct matrix *b) {
  if (!matrix_has_values(a) || !matrix_has_values(b) || a->columns != b->rows) {
    return NULL;
  }
  struct matrix *product = matrix_create(a->rows, b->columns);
  if (product == NULL) {
    return NULL;
  }
  for (int row = 0; row < a->rows; row++) {
    const double *a_row = &a->items[row * a->columns];
    double *product_row = &product->items[row * product->columns];
    for (int column = 0; column < b->columns; column++) {
      const double *b_column = &b->items[column];
      product_row[column] = multiply_row_by_column(a_row, b_column, b->columns, b->rows);
    }
  }
  return product;
}

/** {@inheritdoc} */
struct matrix *matrix_scalar_mul(double scalar, const struct matrix *matrix) {
  if (!matrix_has_values(matrix)) {
    return NULL;
  }
  struct matrix *products = matrix_create(matrix->rows, matrix->columns);
  if (products == NULL) {
    return NULL;
  }
  int value_count = matrix_value_count(matrix);
  vector_values_scale(scalar, matrix->items, products->items, value_count);
  return products;
}

/** {@inheritdoc} */
int matrix_scalar_mul_dest(double scalar, const struct matrix *matrix, struct matrix *dest) {
  if (!matrix_has_same_size(matrix, dest)) {
    return 1;
  }
  int value_count = matrix_value_count(matrix);
  vector_values_scale(scalar, matrix->items, dest->items, value_count);
  return 0;
}

/** {@inheritdoc} */
struct vector *matrix_mul_vector(const struct matrix *matrix, const struct vector *vector) {
  if (!matrix_has_values(matrix) || !vector_has_values(vector) || matrix->columns != vector->count) {
    return NULL;
  }
  struct vector *product = vector_create(matrix->rows);
  if (product == NULL) {
    return NULL;
  }
  for (int row = 0; row < matrix->rows; row++) {
    const double *values = &matrix->items[row * matrix->columns];
    product->items[row] = multiply_row_by_column(values, vector->items, 1, vector->count);
  }
  return product;
}

/** {@inheritdoc} */
struct matrix *matrix_transpose(const struct matrix *matrix) {
  if (!matrix_has_values(matrix)) {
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
