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
 * @file matrix_layout.h
 * @brief What an operation asks about its matrices first: have they values, and the same size?
 */

#ifndef MATRIX_LAYOUT_H
#define MATRIX_LAYOUT_H

#include <stddef.h>
#include "../include/matrixmath.h"

/**
 * Tell whether a matrix may have so many rows and columns.
 *
 * @param int rows
 *   The number of rows.
 * @param int columns
 *   The number of columns.
 *
 * @return int
 *   1 when both are positive and an int can count the values, otherwise 0.
 */
int matrix_internal_size_is_allowed(int rows, int columns);

/**
 * Tell whether a matrix is there and has values.
 *
 * @param const struct matrix *matrix
 *   The matrix, or NULL.
 *
 * @return int
 *   1 when it has its array and an allowed size, otherwise 0. A struct that was
 *   only set to 0 has neither.
 */
int matrix_internal_has_values(const struct matrix *matrix);

/**
 * Count the values of a matrix.
 *
 * @param const struct matrix *matrix
 *   The matrix.
 *
 * @return size_t
 *   Its rows times its columns. An int holds this too, for every matrix that
 *   matrix_internal_has_values().
 */
size_t matrix_internal_value_count(const struct matrix *matrix);

/**
 * Tell whether two matrices have values, in the same rows and columns.
 *
 * @param const struct matrix *a
 *   The first matrix, or NULL.
 * @param const struct matrix *b
 *   The second matrix, or NULL.
 *
 * @return int
 *   1 when both have values and the same size, otherwise 0.
 */
int matrix_internal_has_same_size(const struct matrix *a, const struct matrix *b);

/**
 * Tell whether a matrix can take the results of an operation with another one.
 *
 * @param const struct matrix *dest
 *   The matrix for the results, or NULL.
 * @param const struct matrix *operand
 *   The matrix that is read, or NULL.
 *
 * @return int
 *   1 when both have values and the same size, and their values are one array or
 *   don't overlap; otherwise 0.
 */
int matrix_internal_can_take_result(const struct matrix *dest, const struct matrix *operand);

/**
 * Tell whether a matrix shares memory with the values of another object.
 *
 * @param const struct matrix *matrix
 *   The matrix, which has values.
 * @param const double *values
 *   The other values.
 * @param size_t count
 *   Their number.
 *
 * @return int
 *   1 when it does, also when both begin at the same place; otherwise 0.
 */
int matrix_internal_shares_memory(const struct matrix *matrix, const double *values, size_t count);

#endif // MATRIX_LAYOUT_H
