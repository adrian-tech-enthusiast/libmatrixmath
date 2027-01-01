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
 * @brief What an operation asks about the arrays of its objects.
 */

#ifndef VALUES_H
#define VALUES_H

#include <stdbool.h>
#include <stddef.h>

/**
 * Tell whether an array can have so many values.
 *
 * @param size_t count
 *   The number of values. SIZE_MAX is a product or a sum that didn't fit.
 *
 * @return bool
 *   True when there is at least one, and when a size_t can hold their bytes.
 */
bool matrixmath_internal_can_hold(size_t count);

/**
 * Tell whether results may be written into an array while another one is read.
 *
 * @param const double *operand
 *   The array that is read.
 * @param const double *results
 *   The array for the results.
 * @param size_t count
 *   The number of values in each array.
 *
 * @return bool
 *   True when they are one array, or don't overlap. False when one begins inside the other: a
 *   result would then take the place of a value that isn't read yet, or change an operand that the
 *   caller wants to keep.
 */
bool matrixmath_internal_can_replace(const double *operand, const double *results, size_t count);

#endif // VALUES_H
