#include <stddef.h>
#include <math.h>
#include "../../include/matrixmath.h"

/**
 * {@inheritdoc}
 */
int matrix_cholesky_dest(struct matrix *a, struct matrix *dest) {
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
  // The Cholesky-Banachiewicz factorization: for every row i it computes the
  // lower-triangular entries L(i, j) of the factor from the entries of A.
  // L(i, j) is A(i, j) minus the sum of L(i, k) * L(j, k) for k < j, divided
  // by L(j, j); the diagonal L(i, i) is the square root of A(i, i) minus the
  // sum of L(i, k) * L(i, k) for k < i. A pivot that is not a finite positive
  // number marks a matrix that is not positive-definite, or an input that holds
  // a NaN or an infinity, so the factorization fails.
  for (int i = 0; i < a->rows; i++) {
    for (int j = 0; j <= i; j++) {
      int item_index = (i * a->columns) + j;
      double sum = a->items[item_index];
      for (int k = 0; k < j; k++) {
        int l_i_index = (i * a->columns) + k;
        double l_i_value = dest->items[l_i_index];
        int l_j_index = (j * a->columns) + k;
        double l_j_value = dest->items[l_j_index];
        double term = l_i_value * l_j_value;
        sum = sum - term;
      }
      if (i == j) {
        // The diagonal entry is the square root of the pivot; the pivot must be
        // a finite positive number, so a NaN, an infinity or a value of 0 or
        // less marks a matrix that is not positive-definite, or an input that
        // holds a NaN or an infinity, and the factorization fails.
        if (!isfinite(sum) || sum <= 0.0) {
          return 1;
        }
        double diagonal = sqrt(sum);
        dest->items[item_index] = diagonal;
      } else {
        // The off-diagonal entry is the pivot divided by the diagonal value
        // L(j, j), which row j computed before this row.
        int pivot_index = (j * a->columns) + j;
        double pivot = dest->items[pivot_index];
        double factor = sum / pivot;
        dest->items[item_index] = factor;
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

/**
 * {@inheritdoc}
 */
int matrix_cholesky_solve_dest(struct matrix *l, struct vector *b, struct vector *dest) {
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
    if (!isfinite(pivot) || pivot == 0.0) {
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
