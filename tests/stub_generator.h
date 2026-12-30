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
 * @file stub_generator.h
 * @brief A generator for the tests that always gives the same numbers.
 */

#ifndef STUB_GENERATOR_H
#define STUB_GENERATOR_H

/**
 * The state of the generator. Set to 0, it stands before the first number.
 */
struct stub_generator_state {

  /**
   * How many numbers it has given so far.
   *
   * @var int index.
   */
  int index;
};

/**
 * Give 0, 0.25, 0.5 and 0.75, one after the other, and then from the start
 * again. So the values of a random fill are known.
 *
 * @param void *state
 *   A struct stub_generator_state.
 *
 * @return double
 *   The next number.
 */
double stub_uniform(void *state);

#endif // STUB_GENERATOR_H
