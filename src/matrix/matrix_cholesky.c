/**
 * @file matrix_cholesky.c
 * @brief Factor a symmetric positive-definite matrix, and solve A x = b with the factor.
 */
#include <math.h>
#include <stddef.h>
#include "../../include/matrixmath.h"
#include "matrix_layout.h"

/**
 * Tell whether a number is finite and above 0.
 *
 * @param double value
 *   The number.
 *
 * @return int
 *   1 when it is, otherwise 0: also for a NaN and an infinity.
 */
static int is_finite_positive(double value) {
  return isfinite(value) && value > 0.0;
}

/**
 * Subtract the products of two arrays from a number: start - the sum of
 * a[k] * b[k].
 *
 * The products are subtracted one after the other, from the first to the last.
 *
 * @param double start
 *   The number to subtract from.
 * @param const double *a
 *   The first values.
 * @param const double *b
 *   The second values.
 * @param int count
 *   The number of values in each array.
 *
 * @return double
 *   What is left.
 */
static double subtract_products(double start, const double *a, const double *b, int count) {
  double rest = start;
  for (int k = 0; k < count; k++) {
    double product = a[k] * b[k];
    rest = rest - product;
  }
  return rest;
}

/**
 * Calculate one row of the factor L, up to its diagonal.
 *
 * Formula: below the diagonal, L(i, j) is A(i, j) minus the sum of
 * L(i, k) * L(j, k) for k < j, divided by L(j, j). On the diagonal, L(i, i) is
 * the square root of the pivot: A(i, i) minus the sum of L(i, k) * L(i, k) for
 * k < i. This is the first algorithm in the section "Computation" of Higham
 * (2009), with L = R^T.
 *
 * @param const struct matrix *a
 *   The matrix A.
 * @param struct matrix *factor
 *   The factor L, whose rows before this one are finished. It may be A itself:
 *   each value of A is read before its place is written.
 * @param int i
 *   The row.
 *
 * @return int
 *   0, or 1 when the pivot isn't a finite positive number. Then A isn't
 *   positive-definite, or it holds a NaN or an infinity.
 */
static int factor_row(const struct matrix *a, struct matrix *factor, int i) {
  const double *a_row = &a->items[i * a->columns];
  double *row = &factor->items[i * factor->columns];
  for (int j = 0; j < i; j++) {
    const double *finished_row = &factor->items[j * factor->columns];
    double remainder = subtract_products(a_row[j], row, finished_row, j);
    row[j] = remainder / finished_row[j];
  }
  double pivot = subtract_products(a_row[i], row, row, i);
  if (!is_finite_positive(pivot)) {
    return 1;
  }
  row[i] = sqrt(pivot);
  return 0;
}

/**
 * Set every value above the diagonal to 0.
 *
 * @param struct matrix *factor
 *   A square matrix.
 */
static void clear_above_diagonal(struct matrix *factor) {
  for (int j = 0; j < factor->rows; j++) {
    double *row = &factor->items[j * factor->columns];
    for (int k = j + 1; k < factor->columns; k++) {
      row[k] = 0.0;
    }
  }
}

/** {@inheritdoc} */
int matrix_cholesky_dest(const struct matrix *a, struct matrix *dest) {
  if (!matrix_has_same_size(a, dest) || a->rows != a->columns) {
    return 1;
  }
  for (int i = 0; i < a->rows; i++) {
    if (factor_row(a, dest, i) != 0) {
      return 1;
    }
  }
  clear_above_diagonal(dest);
  return 0;
}

/**
 * Tell whether the solve can divide by every value on the diagonal.
 *
 * @param const struct matrix *l
 *   The factor L, a square matrix.
 *
 * @return int
 *   1 when each of them is a finite number other than 0, otherwise 0.
 */
static int diagonal_is_usable(const struct matrix *l) {
  for (int i = 0; i < l->rows; i++) {
    const double *row = &l->items[i * l->columns];
    if (!isfinite(row[i]) || row[i] == 0.0) {
      return 0;
    }
  }
  return 1;
}

/**
 * Solve L y = b, from the first value to the last.
 *
 * Formula: y(i) is b(i) minus the sum of L(i, k) * y(k) for k < i, divided by
 * L(i, i).
 *
 * @param const struct matrix *l
 *   The factor L.
 * @param const double *b
 *   The right-hand side.
 * @param double *y
 *   Room for the solution. It may be b itself.
 */
static void substitute_forward(const struct matrix *l, const double *b, double *y) {
  for (int i = 0; i < l->rows; i++) {
    const double *row = &l->items[i * l->columns];
    double remainder = subtract_products(b[i], row, y, i);
    y[i] = remainder / row[i];
  }
}

/**
 * Solve L^T x = y in place, from the last value to the first.
 *
 * Formula: x(i) is y(i) minus the sum of L(k, i) * x(k) for k > i, divided by
 * L(i, i).
 *
 * @param const struct matrix *l
 *   The factor L.
 * @param double *x
 *   The right-hand side y, which becomes the solution x.
 */
static void substitute_backward(const struct matrix *l, double *x) {
  for (int i = l->rows - 1; i >= 0; i--) {
    double remainder = x[i];
    for (int k = i + 1; k < l->rows; k++) {
      int l_index = (k * l->columns) + i;
      double product = l->items[l_index] * x[k];
      remainder = remainder - product;
    }
    int diagonal_index = (i * l->columns) + i;
    x[i] = remainder / l->items[diagonal_index];
  }
}

/** {@inheritdoc} */
int matrix_cholesky_solve_dest(const struct matrix *l, const struct vector *b, struct vector *dest) {
  if (l == NULL || b == NULL || dest == NULL) {
    return 1;
  }
  if (l->rows != l->columns || b->capacity != l->rows || dest->capacity != l->rows) {
    return 1;
  }
  // The whole diagonal comes first, so a refused solve leaves dest as it was.
  if (!diagonal_is_usable(l)) {
    return 1;
  }
  substitute_forward(l, b->items, dest->items);
  substitute_backward(l, dest->items);
  return 0;
}
