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
 * @file operation_refusal_unit_tests.h
 * @brief The tests of what the functions refuse: missing objects, and sizes that don't fit.
 */

#ifndef OPERATION_REFUSAL_UNIT_TESTS_H
#define OPERATION_REFUSAL_UNIT_TESTS_H

/**
 * Test that a refused call returns NULL or 1, and changes nothing.
 *
 * @return int
 *   EXIT_SUCCESS when every check passed, otherwise EXIT_FAILURE.
 */
int run_operation_refusal_unit_tests(void);

#endif // OPERATION_REFUSAL_UNIT_TESTS_H
