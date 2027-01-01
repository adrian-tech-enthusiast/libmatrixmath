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
 * @file vector_layout.h
 * @brief What an operation asks about its vectors.
 */

#ifndef VECTOR_LAYOUT_H
#define VECTOR_LAYOUT_H

#include <stdbool.h>
#include "../include/matrixmath.h"

/**
 * Tell whether two vectors have values, and the same number of them.
 *
 * @param const struct vector *first
 *   The first vector, or NULL.
 * @param const struct vector *second
 *   The second vector, or NULL.
 *
 * @return bool
 *   True when both have as many values, and at least one.
 */
bool vector_internal_has_same_size(const struct vector *first, const struct vector *second);

/**
 * Tell whether a vector can take the results of an operation with another one.
 *
 * @param const struct vector *results
 *   The vector for the results, or NULL.
 * @param const struct vector *operand
 *   The vector that is read, or NULL.
 *
 * @return bool
 *   True when both have values and the same size, and their values are one array or don't overlap.
 */
bool vector_internal_can_take_results(const struct vector *results, const struct vector *operand);

#endif // VECTOR_LAYOUT_H
