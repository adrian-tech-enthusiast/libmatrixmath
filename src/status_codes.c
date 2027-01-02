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
 * @file status_codes.c
 * @brief The sentences for the statuses.
 */

#include "../include/matrixmath_status_codes.h"

/** {@inheritdoc} */
const char* matrix_status_text(enum matrix_status status) {
  switch (status) {
    case MATRIX_OK:
      return "It worked.";
    case MATRIX_BAD_ARGUMENT:
      return "The call is wrong: an object is missing or has no values, the sizes don't fit, there is no such place, or two objects share a part.";
    case MATRIX_NOT_FINITE:
      return "A number is infinite or NaN, or too large for a double.";
    case MATRIX_NOT_POSITIVE_DEFINITE:
      return "The matrix isn't positive-definite, or is too close to one that isn't.";
    case MATRIX_WRITE_FAILED:
      return "The text can't be written: the stream didn't take it.";
    default:
      return "This number is no status of libmatrixmath.";
  }
}
