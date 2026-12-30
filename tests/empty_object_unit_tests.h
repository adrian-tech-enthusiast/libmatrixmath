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
 * @file empty_object_unit_tests.h
 * @brief The tests with a vector and a matrix that have no values, or have too many.
 */

#ifndef EMPTY_OBJECT_UNIT_TESTS_H
#define EMPTY_OBJECT_UNIT_TESTS_H

/**
 * Give every function an object without values, and some of them one whose array
 * is missing or whose size is too large: each of them has to refuse it.
 *
 * @return int
 *   EXIT_SUCCESS when every check passed, otherwise EXIT_FAILURE.
 */
int run_empty_object_unit_tests(void);

#endif // EMPTY_OBJECT_UNIT_TESTS_H
