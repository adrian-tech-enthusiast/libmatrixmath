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
 * @file matrixmath_status_codes.h
 * @brief How a call of libmatrixmath ends. matrixmath.h includes this file.
 */

#ifndef MATRIXMATH_STATUS_CODES_H
#define MATRIXMATH_STATUS_CODES_H

/**
 * How a call ended.
 */
enum matrix_status {

  /**
   * It worked.
   */
  MATRIX_OK = 0,

  /**
   * The call is wrong: an object is missing or has no values, the sizes don't fit together, there
   * is no such place, or the result would overwrite a value that is still needed.
   */
  MATRIX_BAD_ARGUMENT = 1,

  /**
   * A number of a factorization or of its solution is infinite or NaN. It was so in the data, or
   * the result is too large for a double.
   */
  MATRIX_NOT_FINITE = 2,

  /**
   * The matrix has no Cholesky factor, or is so close to one without a factor that a double can't
   * tell.
   */
  MATRIX_NOT_POSITIVE_DEFINITE = 3,

  /**
   * The stream didn't take the text.
   */
  MATRIX_WRITE_FAILED = 4,
};

/**
 * Give the sentence for a status, for a message of the program.
 *
 * @param enum matrix_status status
 *   The status.
 *
 * @return const char*
 *   The sentence, in English and with its point. It stays as long as the program. A number that is
 *   no status has a sentence too, so the answer is never NULL.
 */
const char* matrix_status_text(enum matrix_status status);

#endif // MATRIXMATH_STATUS_CODES_H
