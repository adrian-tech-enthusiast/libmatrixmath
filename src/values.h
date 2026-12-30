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
 * @file values.h
 * @brief The values of a vector or a matrix are one array: do two of them share memory, and may
 *   a result take the place of an operand?
 *
 * A matrix holds its rows one after the other in one block, so its values are
 * one array, like those of a vector. The loops of libnum work for both. They check
 * nothing: an operation asks vector_layout.h or matrix_layout.h first.
 *
 * When each result needs only the values at its own place, the array of the results may be
 * that of an operand: matrixmath_internal_values_can_replace() refuses an array that begins
 * inside another one. A product of matrices and a transposed matrix need values of other
 * places too, so they ask matrixmath_internal_values_overlap().
 */

#ifndef VALUES_H
#define VALUES_H

#include <stddef.h>

/**
 * Tell whether two arrays share memory.
 *
 * @param const double *first
 *   The first array.
 * @param size_t first_count
 *   The number of its values.
 * @param const double *second
 *   The second array.
 * @param size_t second_count
 *   The number of its values.
 *
 * @return int
 *   1 when a value of one stands in the other one too, otherwise 0.
 */
int matrixmath_internal_values_overlap(const double *first, size_t first_count, const double *second, size_t second_count);

/**
 * Tell whether results may be written into an array while another one is read.
 *
 * @param const double *operand
 *   The array that is read.
 * @param const double *dest
 *   The array for the results.
 * @param size_t count
 *   The number of values in each array.
 *
 * @return int
 *   1 when they are one array, or don't overlap; 0 when one begins inside the
 *   other. A result would then take the place of a value that isn't read yet, or
 *   change an operand that the caller wants to keep.
 */
int matrixmath_internal_values_can_replace(const double *operand, const double *dest, size_t count);

#endif // VALUES_H
