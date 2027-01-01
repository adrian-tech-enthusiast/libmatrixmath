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
 * @file matrixmath_rows.h
 * @brief Three sums of products over the rows of a table that the program has as a plain array.
 *
 * A fit of weights needs them, such as one of least squares or a logistic regression: the scores of
 * the items, the gradient, and the matrix of the second derivatives or the covariance. Each row of
 * the table is one item.
 *
 * - No copy: the rows are often a part of a longer table, so these functions take the array itself,
 *   and no struct matrix.
 * - Block by block: the second and the third function add to what stands in the sums. A program
 *   that goes through a long table in blocks gets the same bits as with one call. It sets the sums
 *   to 0 before the first block.
 * - The order is a promise: each sum adds its products one at a time, from the first row to the
 *   last one. So the bits are those of a plain loop.
 *
 * The matrix of the squares is the lower triangle, which matrix_cholesky_into() reads.
 */

#ifndef MATRIXMATH_ROWS_H
#define MATRIXMATH_ROWS_H

#include <stddef.h>
#include "matrixmath_status_codes.h"

/**
 * Some rows of a table. The array belongs to the program.
 */
struct matrix_rows {

  /**
   * The values, row after row: row_count * column_count of them.
   *
   * @var const double *values.
   */
  const double *values;

  /**
   * The number of rows, at least 1.
   *
   * @var size_t row_count.
   */
  size_t row_count;

  /**
   * The number of columns, at least 1.
   *
   * @var size_t column_count.
   */
  size_t column_count;
};

/**
 * Multiply each row by a vector, such as the weights of a model: X * v.
 *
 * Each product begins with 0 and adds values[i] * vector[i], from the first column to the last one.
 *
 * @param const struct matrix_rows *rows
 *   The rows X.
 * @param const double *vector
 *   The vector, with one value for each column.
 * @param double *products_out
 *   Receives one number for each row. It shares no memory with the others.
 *
 * @return enum matrix_status
 *   MATRIX_OK, or MATRIX_BAD_ARGUMENT when one of them is missing, when the rows have no values, or
 *   when products_out shares memory with one of the others.
 */
enum matrix_status matrix_rows_multiply_vector_into(const struct matrix_rows *rows, const double *vector, double *products_out);

/**
 * Add up the rows, each times a factor of its own: sums + X^T * f. That is a gradient, when each
 * factor is the error of a row.
 *
 * Formula: sums[i] = sums[i] + factors[0] * X(0, i) + factors[1] * X(1, i) + ...
 *
 * @param const struct matrix_rows *rows
 *   The rows X.
 * @param const double *factors
 *   The factors, one for each row.
 * @param double *sums
 *   What the products are added to: one number for each column. It shares no memory with the
 *   others.
 *
 * @return enum matrix_status
 *   MATRIX_OK, or MATRIX_BAD_ARGUMENT when one of them is missing, when the rows have no values, or
 *   when sums shares memory with one of the others.
 */
enum matrix_status matrix_rows_add_multiples(const struct matrix_rows *rows, const double *factors, double *sums);

/**
 * Add up the products of each row with itself, each times a factor of its own. That is the matrix
 * of a fit of least squares, when each factor is the weight of a row.
 *
 * Formula: sums + X^T * D * X, where D has the factors on its diagonal. For each column j up to i,
 * sums(i, j) = sums(i, j) + (factors[0] * X(0, j)) * X(0, i) + (factors[1] * X(1, j)) * X(1, i) +
 * ...
 *
 * The matrix is symmetric, so only its lower triangle is written. The values above the diagonal
 * stay as they are.
 *
 * @param const struct matrix_rows *rows
 *   The rows X.
 * @param const double *factors
 *   The factors, one for each row.
 * @param double *sums
 *   What the products are added to: a square matrix with column_count rows and columns, row after
 *   row, such as the items of a struct matrix. It shares no memory with the others.
 *
 * @return enum matrix_status
 *   MATRIX_OK, or MATRIX_BAD_ARGUMENT when one of them is missing, when the rows have no values,
 *   when no memory can hold the square, or when sums shares memory with one of the others.
 */
enum matrix_status matrix_rows_add_squares(const struct matrix_rows *rows, const double *factors, double *sums);

#endif // MATRIXMATH_ROWS_H
