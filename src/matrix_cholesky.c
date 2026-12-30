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
 * @file matrix_cholesky.c
 * @brief Factor a symmetric positive-definite matrix, and solve A x = b with the factor.
 *
 * The factor and the first half of the solve work row by row, with the same step:
 * subtract the products of two rows from a number. The second half of the solve needs the
 * transposed factor, so it goes down each column of the factor with a loop of its own.
 */

#include <float.h>
#include <math.h>
#include <stddef.h>
#include <num.h>
#include "../include/matrixmath.h"
#include "matrix_layout.h"
#include "vector_layout.h"

/**
 * Calculate one row of the factor L, up to its diagonal.
 *
 * Formula: below the diagonal, L(i, j) is A(i, j) minus the sum of
 * L(i, k) * L(j, k) for k < j, divided by L(j, j). On the diagonal, L(i, i) is
 * the square root of the pivot: A(i, i) minus the sum of L(i, k) * L(i, k) for
 * k < i. This is the first algorithm in the section "Computation" of Higham
 * (2009), with L = R^T.
 *
 * A pivot is A(i, i) less a sum that can be nearly as large, so rounding moves it by
 * about n * DBL_EPSILON * A(i, i), for a matrix with n rows. A pivot up to that has no
 * right digit, and 0 as its limit would let the rounding decide.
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
 *   0, or 1 when the pivot isn't finite, or isn't above that limit. Then A isn't
 *   positive-definite, or is too close to a matrix that isn't, or it holds a NaN or
 *   an infinity.
 */
static int factor_row(const struct matrix *a, struct matrix *factor, int i) {
  const double *a_row = &a->items[i * a->columns];
  double *row = &factor->items[i * factor->columns];
  for (int j = 0; j < i; j++) {
    const double *finished_row = &factor->items[j * factor->columns];
    double remainder = num_subtract_products(a_row[j], row, finished_row, (size_t)j);
    row[j] = remainder / finished_row[j];
  }
  double rounding_limit = a->rows * DBL_EPSILON * a_row[i];
  double pivot = num_subtract_products(a_row[i], row, row, (size_t)i);

  // For an infinity on the diagonal, the limit is infinite too, and nothing is above it.
  int is_above_rounding = (pivot > rounding_limit);
  if (is_above_rounding == 0) {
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
  for (int i = 0; i < factor->rows; i++) {
    double *row = &factor->items[i * factor->columns];
    int first = i + 1;
    int count = factor->columns - first;
    num_fill(0.0, &row[first], (size_t)count);
  }
}

/**
 * Tell whether a row can belong to a factor: a finite positive value on the
 * diagonal, and zeros behind it.
 *
 * It counts all the values that aren't 0, and doesn't stop at the first one: the
 * compiler can look at several values at once then. On one machine, a solve with 3 rows
 * took 227 cycles, and 247 with a loop that stops. With 100 rows, it was 8 % less too.
 *
 * @param const double *row
 *   The row.
 * @param int i
 *   Which row it is, so where its diagonal value stands.
 * @param int count
 *   The number of values in the row.
 *
 * @return int
 *   1 when it can, otherwise 0.
 */
static int is_factor_row(const double *row, int i, int count) {
  int nonzero_count = 0;
  for (int k = i + 1; k < count; k++) {
    nonzero_count += (row[k] != 0.0);
  }
  return num_is_finite_positive(row[i]) && nonzero_count == 0;
}

/**
 * Tell whether a matrix can be a factor, as matrix_cholesky_dest() writes it.
 *
 * @param const struct matrix *matrix
 *   The matrix.
 *
 * @return int
 *   1 when it is square and every row can belong to a factor, otherwise 0.
 */
static int is_factor(const struct matrix *matrix) {
  if (matrix->rows != matrix->columns) {
    return 0;
  }
  for (int i = 0; i < matrix->rows; i++) {
    const double *row = &matrix->items[i * matrix->columns];
    if (!is_factor_row(row, i, matrix->columns)) {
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
 * @param const struct matrix *factor
 *   The factor L.
 * @param const double *b
 *   The right-hand side.
 * @param double *y
 *   Room for the solution. It may be b itself.
 */
static void substitute_forward(const struct matrix *factor, const double *b, double *y) {
  for (int i = 0; i < factor->rows; i++) {
    const double *row = &factor->items[i * factor->columns];
    double remainder = num_subtract_products(b[i], row, y, (size_t)i);
    y[i] = remainder / row[i];
  }
}

/**
 * Solve L^T x = y in place, from the last value to the first.
 *
 * Formula: x(i) is y(i) minus the sum of L(k, i) * x(k) for k > i, divided by
 * L(i, i).
 *
 * @param const struct matrix *factor
 *   The factor L.
 * @param double *x
 *   The right-hand side y, which becomes the solution x.
 */
static void substitute_backward(const struct matrix *factor, double *x) {
  for (int i = factor->rows - 1; i >= 0; i--) {
    double remainder = x[i];
    for (int k = i + 1; k < factor->rows; k++) {
      int index = (k * factor->columns) + i;
      double product = factor->items[index] * x[k];
      remainder = remainder - product;
    }
    int diagonal_index = (i * factor->columns) + i;
    x[i] = remainder / factor->items[diagonal_index];
  }
}

/** {@inheritdoc} */
int matrix_cholesky_dest(const struct matrix *a, struct matrix *dest) {
  if (!matrix_internal_can_take_result(dest, a) || a->rows != a->columns) {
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

/** {@inheritdoc} */
int matrix_cholesky_solve_dest(const struct matrix *factor, const struct vector *b, struct vector *dest) {
  if (!matrix_internal_has_values(factor) || !vector_internal_can_take_result(dest, b)) {
    return 1;
  }

  // The solution would take the place of values of the factor that are still needed.
  if (matrix_internal_shares_memory(factor, dest->items, (size_t)dest->count)) {
    return 1;
  }
  if (b->count != factor->rows || !is_factor(factor)) {
    return 1;
  }
  substitute_forward(factor, b->items, dest->items);
  substitute_backward(factor, dest->items);

  // A NaN or an infinity in the factor or in b always reaches the solution, but
  // for an infinity on the diagonal, which is_factor() refuses.
  if (!num_are_finite(dest->items, (size_t)dest->count)) {
    return 1;
  }
  return 0;
}
