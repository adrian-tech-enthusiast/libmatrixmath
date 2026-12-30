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
 * @brief What an operation asks about its vectors first: have they values, and the same size?
 */

#ifndef VECTOR_LAYOUT_H
#define VECTOR_LAYOUT_H

#include "../include/matrixmath.h"

/**
 * Tell whether a vector is there and has values.
 *
 * @param const struct vector *vector
 *   The vector, or NULL.
 *
 * @return int
 *   1 when it has at least one value, otherwise 0. A struct that was only set
 *   to 0 has none, and neither has one whose array was forgotten.
 */
int vector_internal_has_values(const struct vector *vector);

/**
 * Tell whether two vectors have values, and the same number of them.
 *
 * @param const struct vector *a
 *   The first vector, or NULL.
 * @param const struct vector *b
 *   The second vector, or NULL.
 *
 * @return int
 *   1 when both have as many values, and at least one, otherwise 0.
 */
int vector_internal_has_same_size(const struct vector *a, const struct vector *b);

/**
 * Tell whether a vector can take the results of an operation with another one.
 *
 * @param const struct vector *dest
 *   The vector for the results, or NULL.
 * @param const struct vector *operand
 *   The vector that is read, or NULL.
 *
 * @return int
 *   1 when both have values and the same size, and their values are one array or
 *   don't overlap; otherwise 0.
 */
int vector_internal_can_take_result(const struct vector *dest, const struct vector *operand);

#endif // VECTOR_LAYOUT_H
