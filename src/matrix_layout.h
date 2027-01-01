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
 * @brief What an operation asks about its matrices.
 */

#ifndef MATRIX_LAYOUT_H
#define MATRIX_LAYOUT_H

#include <stdbool.h>
#include <stddef.h>
#include "../include/matrixmath.h"

/**
 * Count the values of a matrix.
 *
 * @param const struct matrix *matrix
 *   The matrix, which has values.
 *
 * @return size_t
 *   Its rows times its columns.
 */
size_t matrix_internal_count_values(const struct matrix *matrix);

/**
 * Tell whether two matrices have values, in the same rows and columns.
 *
 * @param const struct matrix *first
 *   The first matrix, or NULL.
 * @param const struct matrix *second
 *   The second matrix, or NULL.
 *
 * @return bool
 *   True when both have values and the same size.
 */
bool matrix_internal_has_same_size(const struct matrix *first, const struct matrix *second);

/**
 * Tell whether a matrix can take the results of an operation with another one.
 *
 * @param const struct matrix *results
 *   The matrix for the results, or NULL.
 * @param const struct matrix *operand
 *   The matrix that is read, or NULL.
 *
 * @return bool
 *   True when both have values and the same size, and their values are one array or don't overlap.
 */
bool matrix_internal_can_take_results(const struct matrix *results, const struct matrix *operand);

#endif // MATRIX_LAYOUT_H
