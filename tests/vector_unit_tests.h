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
 * @file vector_unit_tests.h
 * @brief The tests of vectors: how they are made, read, filled, copied and joined.
 */

#ifndef VECTOR_UNIT_TESTS_H
#define VECTOR_UNIT_TESTS_H

/**
 * Test the functions of a vector that don't calculate.
 *
 * @return int
 *   EXIT_SUCCESS when every check passed, otherwise EXIT_FAILURE.
 */
int run_vector_unit_tests(void);

#endif // VECTOR_UNIT_TESTS_H
