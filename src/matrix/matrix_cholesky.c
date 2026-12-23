#include <stddef.h>
#include <math.h>
#include "../../include/matrixmath.h"

/**
 * Computes A(i, j) minus the sum of L(i, k) * L(j, k) for every k < j.
 *
 * @param const struct matrix *a
 *   The matrix A to factor.
 * @param const struct matrix *factor
 *   The factor L, whose entries before (i, j) are already set.
 * @param int i
 *   The row of the entry.
 * @param int j
 *   The column of the entry.
 *
 * @return double
 *   The remainder that the entry (i, j) of the factor is made from.
 */
static double matrix_cholesky_remainder(const struct matrix *a, const struct matrix *factor, int i, int j) {
  int item_index = (i * a->columns) + j;
  double sum = a->items[item_index];
  for (int k = 0; k < j; k++) {
    int l_i_index = (i * a->columns) + k;
    double l_i_value = factor->items[l_i_index];
    int l_j_index = (j * a->columns) + k;
    double l_j_value = factor->items[l_j_index];
    double term = l_i_value * l_j_value;
    sum = sum - term;
  }
  return sum;
}

/**
 * Sets the entry (i, j) of the factor from its remainder.
 *
 * @param struct matrix *factor
 *   The factor L.
 * @param int i
 *   The row of the entry.
 * @param int j
 *   The column of the entry, at most i.
 * @param double remainder
 *   The value matrix_cholesky_remainder() computed for the entry.
 *
 * @return int
 *   0 when the entry is set, or 1 when the pivot isn't a finite positive number.
 */
static int matrix_cholesky_set_entry(struct matrix *factor, int i, int j, double remainder) {
  int item_index = (i * factor->columns) + j;
  if (i != j) {
    // The off-diagonal entry is the remainder divided by the diagonal value
    // L(j, j), which row j computed before this row.
    int diagonal_index = (j * factor->columns) + j;
    double diagonal = factor->items[diagonal_index];
    factor->items[item_index] = remainder / diagonal;
    return 0;
  }
  // The diagonal entry is the square root of the pivot; the pivot must be a
  // finite positive number, so a NaN, an infinity or a value of 0 or less marks
  // a matrix that is not positive-definite, or an input that holds a NaN or an
  // infinity, and the factorization fails.
  if (isfinite(remainder) == 0 || remainder <= 0.0) {
    return 1;
  }
  factor->items[item_index] = sqrt(remainder);
  return 0;
}

/** {@inheritdoc} */
int matrix_cholesky_dest(const struct matrix *a, struct matrix *dest) {
  // Check the operands and the destination are present before reading them.
  if (a == NULL || dest == NULL) {
    return 1;
  }
  // The factorization needs a square matrix: A = L * L^T has one size.
  if (a->rows != a->columns) {
    return 1;
  }
  // Check if the destination matrix matches the expected dimensions.
  if (dest->rows != a->rows || dest->columns != a->columns) {
    return 1;
  }
  // The Cholesky-Banachiewicz factorization (Higham, 2009, the first algorithm
  // of "Computation", with L = R^T): for every row i it computes the
  // lower-triangular entries L(i, j) of the factor from the entries of A.
  // L(i, j) is A(i, j) minus the sum of L(i, k) * L(j, k) for k < j, divided
  // by L(j, j); the diagonal L(i, i) is the square root of A(i, i) minus the
  // sum of L(i, k) * L(i, k) for k < i. A pivot that is not a finite positive
  // number marks a matrix that is not positive-definite, or an input that holds
  // a NaN or an infinity, so the factorization fails.
  for (int i = 0; i < a->rows; i++) {
    for (int j = 0; j <= i; j++) {
      double remainder = matrix_cholesky_remainder(a, dest, i, j);
      if (matrix_cholesky_set_entry(dest, i, j, remainder) != 0) {
        return 1;
      }
    }
  }
  // Zero the strictly upper triangle of the destination, so it holds the full
  // factor and the product of the factor with its transpose is A again.
  for (int j = 0; j < a->rows; j++) {
    for (int k = j + 1; k < a->columns; k++) {
      int item_index = (j * a->columns) + k;
      dest->items[item_index] = 0.0;
    }
  }
  // The factorization succeeded.
  return 0;
}

/** {@inheritdoc} */
int matrix_cholesky_solve_dest(const struct matrix *l, const struct vector *b, struct vector *dest) {
  // Check the operands and the destination are present before reading them.
  if (l == NULL || b == NULL || dest == NULL) {
    return 1;
  }
  // The factor must be square: A = L * L^T has one size.
  if (l->rows != l->columns) {
    return 1;
  }
  // The right-hand side and the solution have the size of the factor.
  if (b->capacity != l->rows || dest->capacity != l->rows) {
    return 1;
  }
  // A diagonal value that is zero would divide by zero, and a NaN or an
  // infinity would give a wrong solution; check the whole diagonal before
  // writing anything, so a failing solve leaves the destination alone.
  for (int i = 0; i < l->rows; i++) {
    int diagonal_index = (i * l->columns) + i;
    double pivot = l->items[diagonal_index];
    if (isfinite(pivot) == 0 || pivot == 0.0) {
      return 1;
    }
  }
  // The forward substitution solves L y = b for y, writing y into dest: y(i)
  // is b(i) minus the sum of L(i, k) * y(k) for k < i, divided by L(i, i).
  for (int i = 0; i < l->rows; i++) {
    double sum = b->items[i];
    for (int k = 0; k < i; k++) {
      int l_index = (i * l->columns) + k;
      double l_value = l->items[l_index];
      double y_k = dest->items[k];
      double term = l_value * y_k;
      sum = sum - term;
    }
    int diagonal_index = (i * l->columns) + i;
    double pivot = l->items[diagonal_index];
    double y_i = sum / pivot;
    dest->items[i] = y_i;
  }
  // The backward substitution solves L^T x = y for x, in place in dest from
  // the last entry up: x(i) is y(i) minus the sum of L(k, i) * x(k) for
  // k > i, divided by L(i, i).
  for (int i = l->rows - 1; i >= 0; i--) {
    double sum = dest->items[i];
    for (int k = i + 1; k < l->rows; k++) {
      int l_index = (k * l->columns) + i;
      double l_value = l->items[l_index];
      double x_k = dest->items[k];
      double term = l_value * x_k;
      sum = sum - term;
    }
    int diagonal_index = (i * l->columns) + i;
    double pivot = l->items[diagonal_index];
    double x_i = sum / pivot;
    dest->items[i] = x_i;
  }
  // The solve succeeded.
  return 0;
}
