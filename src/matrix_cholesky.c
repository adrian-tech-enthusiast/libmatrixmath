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
#include <stdbool.h>
#include <stddef.h>
#include <allocator_overlap.h>
#include <num.h>
#include "../include/matrixmath.h"
#include "matrix_layout.h"
#include "vector_layout.h"

/**
 * Tell whether a pivot has a square root for the diagonal of the factor.
 *
 * @param double pivot
 *   The pivot.
 * @param double rounding_limit
 *   How large one can be from rounding alone.
 *
 * @return enum matrix_status
 *   MATRIX_OK; MATRIX_NOT_FINITE when it is infinite or NaN, because the matrix has such a number
 *   or the sum is too large; or MATRIX_NOT_POSITIVE_DEFINITE when it isn't above the limit.
 */
static enum matrix_status check_pivot(double pivot, double rounding_limit) {
  if (!num_is_finite(pivot)) {
    return MATRIX_NOT_FINITE;
  }
  return (pivot > rounding_limit) ? MATRIX_OK : MATRIX_NOT_POSITIVE_DEFINITE;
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
 * A pivot is A(i, i) less a sum that can be nearly as large, so rounding moves it by
 * about n * DBL_EPSILON * A(i, i), for a matrix with n rows. A pivot up to that has no
 * right digit, and 0 as its limit would let the rounding decide.
 *
 * @param const struct matrix *a
 *   The matrix A.
 * @param struct matrix *factor
 *   The factor L, whose rows before this one are finished. It may be A itself:
 *   each value of A is read before its place is written.
 * @param size_t i
 *   The row.
 *
 * @return enum matrix_status
 *   MATRIX_OK, or what is wrong with the pivot. The factor is no use then.
 */
static enum matrix_status factor_row(const struct matrix *a, struct matrix *factor, size_t i) {
  const double *a_row = &a->items[i * a->column_count];
  double *row = &factor->items[i * factor->column_count];
  for (size_t j = 0; j < i; j++) {
    const double *finished_row = &factor->items[j * factor->column_count];
    double remainder = num_subtract_products(a_row[j], row, finished_row, j);
    row[j] = remainder / finished_row[j];
  }
  double rounding_limit = (double)a->row_count * DBL_EPSILON * a_row[i];
  double pivot = num_subtract_products(a_row[i], row, row, i);
  enum matrix_status status = check_pivot(pivot, rounding_limit);
  if (status == MATRIX_OK) {
    row[i] = sqrt(pivot);
  }
  return status;
}

/**
 * Set every value above the diagonal to 0.
 *
 * @param struct matrix *factor
 *   A square matrix.
 */
static void clear_above_diagonal(struct matrix *factor) {
  for (size_t i = 0; i < factor->row_count; i++) {
    double *row = &factor->items[i * factor->column_count];
    size_t first = i + 1;
    num_clear(&row[first], factor->column_count - first);
  }
}

/**
 * Tell whether a row can belong to a factor: a finite positive value on the
 * diagonal, and zeros behind it.
 *
 * It counts all the values that aren't 0, and doesn't stop at the first one: the
 * compiler can look at several values at once then. On one machine, a solve with 100 rows
 * took a fifth less time than with a loop that stops, and one with 3 rows a few cycles more.
 *
 * @param const double *row
 *   The row.
 * @param size_t i
 *   Which row it is, so where its diagonal value stands.
 * @param size_t count
 *   The number of values in the row.
 *
 * @return bool
 *   True when it can.
 */
static bool is_factor_row(const double *row, size_t i, size_t count) {
  size_t nonzero_count = 0;
  for (size_t k = i + 1; k < count; k++) {
    nonzero_count += (row[k] != 0.0);
  }
  return num_is_finite_positive(row[i]) && nonzero_count == 0;
}

/**
 * Tell whether a matrix can be a factor, as matrix_cholesky_into() writes it.
 *
 * @param const struct matrix *matrix
 *   The matrix.
 *
 * @return bool
 *   True when it is square and every row can belong to a factor.
 */
static bool is_factor(const struct matrix *matrix) {
  if (matrix->row_count != matrix->column_count) {
    return false;
  }
  for (size_t i = 0; i < matrix->row_count; i++) {
    const double *row = &matrix->items[i * matrix->column_count];
    if (!is_factor_row(row, i, matrix->column_count)) {
      return false;
    }
  }
  return true;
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
  for (size_t i = 0; i < factor->row_count; i++) {
    const double *row = &factor->items[i * factor->column_count];
    double remainder = num_subtract_products(b[i], row, y, i);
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
  // A size_t is never below 0, so the loop counts the rows that are left.
  for (size_t left_count = factor->row_count; left_count > 0; left_count--) {
    size_t i = left_count - 1;
    double remainder = x[i];
    for (size_t k = left_count; k < factor->row_count; k++) {
      size_t index = (k * factor->column_count) + i;
      double product = factor->items[index] * x[k];
      remainder = remainder - product;
    }
    size_t diagonal_index = (i * factor->column_count) + i;
    x[i] = remainder / factor->items[diagonal_index];
  }
}

/** {@inheritdoc} */
enum matrix_status matrix_cholesky_into(const struct matrix *matrix, struct matrix *factor_out) {
  if (!matrix_internal_can_take_results(factor_out, matrix) || matrix->row_count != matrix->column_count) {
    return MATRIX_BAD_ARGUMENT;
  }
  for (size_t i = 0; i < matrix->row_count; i++) {
    enum matrix_status status = factor_row(matrix, factor_out, i);
    if (status != MATRIX_OK) {
      return status;
    }
  }
  clear_above_diagonal(factor_out);
  return MATRIX_OK;
}

/**
 * Tell whether a vector can take the solution of a system.
 *
 * @param const struct matrix *factor
 *   The factor L, or NULL.
 * @param const struct vector *right_side
 *   The right-hand side b, or NULL.
 * @param const struct vector *solution
 *   The vector for the solution, or NULL.
 *
 * @return bool
 *   True when all have values, the sizes fit, and the solution shares no memory with the factor,
 *   whose values are needed until the end. It may be b itself.
 */
static bool can_take_solution(const struct matrix *factor, const struct vector *right_side, const struct vector *solution) {
  if (!matrix_has_values(factor) || !vector_internal_can_take_results(solution, right_side)) {
    return false;
  }
  size_t factor_size = matrix_internal_count_values(factor) * sizeof(double);
  size_t solution_size = solution->count * sizeof(double);
  return right_side->count == factor->row_count && !allocator_are_overlapping(factor->items, factor_size, solution->items, solution_size);
}

/** {@inheritdoc} */
enum matrix_status matrix_cholesky_solve_into(const struct matrix *factor, const struct vector *right_side, struct vector *solution_out) {
  if (!can_take_solution(factor, right_side, solution_out) || !is_factor(factor)) {
    return MATRIX_BAD_ARGUMENT;
  }
  substitute_forward(factor, right_side->items, solution_out->items);
  substitute_backward(factor, solution_out->items);

  // A NaN or an infinity in the factor or in b always reaches the solution, but
  // for an infinity on the diagonal, which is_factor() refuses.
  return num_are_finite(solution_out->items, solution_out->count) ? MATRIX_OK : MATRIX_NOT_FINITE;
}
