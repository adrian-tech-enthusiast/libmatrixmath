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
 * @file cholesky_solution_unit_tests.h
 * @brief The tests of the solve with a Cholesky factor.
 */

#ifndef CHOLESKY_SOLUTION_UNIT_TESTS_H
#define CHOLESKY_SOLUTION_UNIT_TESTS_H

/**
 * Test which solutions are found, and which systems are refused.
 *
 * @return int
 *   EXIT_SUCCESS when every check passed, otherwise EXIT_FAILURE.
 */
int run_cholesky_solution_unit_tests(void);

#endif // CHOLESKY_SOLUTION_UNIT_TESTS_H
