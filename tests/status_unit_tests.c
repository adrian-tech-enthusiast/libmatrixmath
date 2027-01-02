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
 * @file status_unit_tests.c
 * @brief The tests of the sentences for the statuses.
 */

#include <stddef.h>
#include <test.h>
#include "../include/matrixmath.h"
#include "status_unit_tests.h"

/**
 * A status and its sentence.
 */
struct status_case {

  /**
   * What it is, for the line of the check.
   *
   * @var const char *name.
   */
  const char *name;

  /**
   * The status.
   *
   * @var enum matrix_status status.
   */
  enum matrix_status status;

  /**
   * Its sentence.
   *
   * @var const char *expected.
   */
  const char *expected;
};

/**
 * Every status, and the numbers right before and behind them, which are none.
 */
static const struct status_case status_cases[] = {
  {"the sentence for MATRIX_OK", MATRIX_OK, "It worked."},
  {"the sentence for MATRIX_BAD_ARGUMENT", MATRIX_BAD_ARGUMENT, "The call is wrong: an object is missing or has no values, the sizes don't fit, there is no such place, or two objects share a part."},
  {"the sentence for MATRIX_NOT_FINITE", MATRIX_NOT_FINITE, "A number is infinite or NaN, or too large for a double."},
  {"the sentence for MATRIX_NOT_POSITIVE_DEFINITE", MATRIX_NOT_POSITIVE_DEFINITE, "The matrix isn't positive-definite, or is too close to one that isn't."},
  {"the sentence for MATRIX_WRITE_FAILED", MATRIX_WRITE_FAILED, "The text can't be written: the stream didn't take it."},
  {"the sentence for the number behind them", (enum matrix_status)(MATRIX_WRITE_FAILED + 1), "This number is no status of libmatrixmath."},
  {"the sentence for the number before them", (enum matrix_status)-1, "This number is no status of libmatrixmath."},
};

/** {@inheritdoc} */
size_t run_status_unit_tests(void) {
  size_t failure_count = 0;
  for (size_t i = 0; i < sizeof(status_cases) / sizeof(status_cases[0]); i++) {
    const char *text = matrix_status_text(status_cases[i].status);
    failure_count += unit_test_text(status_cases[i].name, text, status_cases[i].expected);
  }
  return failure_count;
}
