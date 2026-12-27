/**
 * @file values.c
 * @brief The loops over the values of a vector or a matrix: one array, and a count.
 */

#include <float.h>
#include <limits.h>
#include <stddef.h>
#include <allocator.h>
#include "values.h"

/**
 * What the library assumes about the machine. A compiler that has it otherwise
 * stops here with the message.
 */
_Static_assert(CHAR_BIT == 8, "libmatrixmath needs bytes of 8 bits: the sizes of its values are counted in them");

_Static_assert(INT_MAX == 2147483647, "libmatrixmath needs an int of 32 bits: it counts the values of a matrix, and a long long holds the product of two");

_Static_assert(DBL_MANT_DIG == 53 && DBL_MAX_EXP == 1024, "libmatrixmath needs the usual double of 64 bits (IEEE 754): its results depend on how that rounds");

/** {@inheritdoc} */
void matrixmath_internal_values_copy(const double *source, double *copies, int count) {
  for (int i = 0; i < count; i++) {
    copies[i] = source[i];
  }
}

/** {@inheritdoc} */
void matrixmath_internal_values_fill(double *values, int count, double value) {
  for (int i = 0; i < count; i++) {
    values[i] = value;
  }
}

/** {@inheritdoc} */
void matrixmath_internal_values_add(const double *a, const double *b, double *sums, int count) {
  for (int i = 0; i < count; i++) {
    sums[i] = a[i] + b[i];
  }
}

/** {@inheritdoc} */
void matrixmath_internal_values_subtract(const double *a, const double *b, double *differences, int count) {
  for (int i = 0; i < count; i++) {
    differences[i] = a[i] - b[i];
  }
}

/** {@inheritdoc} */
void matrixmath_internal_values_scale(double scalar, const double *values, double *products, int count) {
  for (int i = 0; i < count; i++) {
    products[i] = scalar * values[i];
  }
}

/** {@inheritdoc} */
double matrixmath_internal_values_dot_product(const double *a, const double *b, int count) {
  double sum = 0.0;
  for (int i = 0; i < count; i++) {
    double product = a[i] * b[i];
    sum = sum + product;
  }
  return sum;
}

/** {@inheritdoc} */
int matrixmath_internal_values_can_replace(const double *operand, const double *dest, int count) {
  if (dest == operand) {
    return 1;
  }
  size_t size = (size_t)count * sizeof(double);
  return !allocator_blocks_overlap(operand, size, dest, size);
}
