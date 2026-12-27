/**
 * @file matrix_algebraic_operations.c
 * @brief Calculate with matrices: sums, differences, products and the transpose.
 */
#include <stddef.h>
#include "../../include/matrixmath.h"
#include "../values.h"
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
  if (a == NULL || b == NULL || a->columns != b->rows) {
    return NULL;
  }
  struct matrix *result = matrix_create(a->rows, b->columns);
  if (result == NULL) {
    return NULL;
  }
  for (int j = 0; j < a->rows; j++) {
    const double *a_row = &a->items[j * a->columns];
    double *result_row = &result->items[j * result->columns];
    for (int k = 0; k < b->columns; k++) {
      const double *b_column = &b->items[k];
      result_row[k] = multiply_row_by_column(a_row, b_column, b->columns, b->rows);
    }
  }
  return result;
}

/** {@inheritdoc} */
struct matrix *matrix_scalar_mul(double scalar, const struct matrix *a) {
  if (a == NULL) {
    return NULL;
  }
  struct matrix *products = matrix_create(a->rows, a->columns);
  if (products == NULL) {
    return NULL;
  }
  int value_count = matrix_value_count(a);
  vector_values_scale(scalar, a->items, products->items, value_count);
  return products;
}

/** {@inheritdoc} */
int matrix_scalar_mul_dest(double scalar, const struct matrix *a, struct matrix *dest) {
  if (!matrix_has_same_size(a, dest)) {
    return 1;
  }
  int value_count = matrix_value_count(a);
  vector_values_scale(scalar, a->items, dest->items, value_count);
  return 0;
}

/** {@inheritdoc} */
struct vector *matrix_mul_vector(const struct matrix *a, const struct vector *b) {
  if (a == NULL || b == NULL || a->columns != b->capacity) {
    return NULL;
  }
  struct vector *result = vector_create(a->rows);
  if (result == NULL) {
    return NULL;
  }
  for (int j = 0; j < a->rows; j++) {
    const double *a_row = &a->items[j * a->columns];
    result->items[j] = multiply_row_by_column(a_row, b->items, 1, b->capacity);
  }
  return result;
}

/** {@inheritdoc} */
struct matrix *matrix_transpose(const struct matrix *a) {
  if (a == NULL) {
    return NULL;
  }
  struct matrix *transposed = matrix_create(a->columns, a->rows);
  if (transposed == NULL) {
    return NULL;
  }
  for (int j = 0; j < a->rows; j++) {
    const double *a_row = &a->items[j * a->columns];
    for (int k = 0; k < a->columns; k++) {
      int transposed_index = (k * transposed->columns) + j;
      transposed->items[transposed_index] = a_row[k];
    }
  }
  return transposed;
}
