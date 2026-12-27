/**
 * @file values.c
 * @brief What the vectors and the matrices do with their values: one array, and a count.
 */
#include "values.h"

/** {@inheritdoc} */
void vector_values_copy(const double *source, double *copies, int count) {
  for (int i = 0; i < count; i++) {
    copies[i] = source[i];
  }
}

/** {@inheritdoc} */
void vector_values_fill(double *values, int count, double value) {
  for (int i = 0; i < count; i++) {
    values[i] = value;
  }
}

/** {@inheritdoc} */
void vector_values_add(const double *a, const double *b, double *sums, int count) {
  for (int i = 0; i < count; i++) {
    sums[i] = a[i] + b[i];
  }
}

/** {@inheritdoc} */
void vector_values_subtract(const double *a, const double *b, double *differences, int count) {
  for (int i = 0; i < count; i++) {
    differences[i] = a[i] - b[i];
  }
}

/** {@inheritdoc} */
void vector_values_scale(double scalar, const double *values, double *products, int count) {
  for (int i = 0; i < count; i++) {
    products[i] = scalar * values[i];
  }
}
