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
 * @file values.c
 * @brief Whether two arrays share memory, whether a result may take the place of an operand, and
 *   what the library assumes about its values.
 */

#include <float.h>
#include <limits.h>
#include <stddef.h>
#include <allocator_overlap.h>
#include "values.h"

/**
 * What the library assumes about the machine. A compiler that has it otherwise
 * stops here with the message.
 */
_Static_assert(CHAR_BIT == 8, "libmatrixmath needs bytes of 8 bits: the sizes of its values are counted in them");

_Static_assert(INT_MAX == 2147483647, "libmatrixmath needs an int of 32 bits: it counts the values of a matrix, and a long long holds the product of two");

_Static_assert(DBL_MANT_DIG == 53 && DBL_MAX_EXP == 1024, "libmatrixmath needs the usual double of 64 bits (IEEE 754): its results depend on how that rounds");

/** {@inheritdoc} */
int matrixmath_internal_values_overlap(const double *first, size_t first_count, const double *second, size_t second_count) {
  return allocator_are_overlapping(first, first_count * sizeof(double), second, second_count * sizeof(double)) ? 1 : 0;
}

/** {@inheritdoc} */
int matrixmath_internal_values_can_replace(const double *operand, const double *dest, size_t count) {
  return dest == operand || !matrixmath_internal_values_overlap(operand, count, dest, count);
}
