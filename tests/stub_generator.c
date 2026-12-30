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
 * @file stub_generator.c
 * @brief A generator for the tests that always gives the same numbers.
 */

#include <stddef.h>
#include "stub_generator.h"

/** {@inheritdoc} */
double stub_uniform(void *state) {
  static const double numbers[] = {0.0, 0.25, 0.5, 0.75};
  struct stub_generator_state *generator_state = state;
  size_t position = (size_t)generator_state->index % (sizeof(numbers) / sizeof(numbers[0]));
  generator_state->index++;
  return numbers[position];
}
