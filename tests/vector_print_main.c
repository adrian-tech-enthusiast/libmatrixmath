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
 * @file vector_print_main.c
 * @brief Print vectors, for the comparison with tests/expected/vector_print.txt.
 */

#include <stdio.h>
#include <stdlib.h>
#include <test.h>
#include "../include/matrixmath.h"

/**
 * Print a missing vector, one that was only set to 0, one that was never filled,
 * and three with values. The last one is printed in Spanish too, which has a comma as its
 * decimal sign.
 *
 * @return int
 *   EXIT_SUCCESS when all of them were printed, otherwise EXIT_FAILURE.
 */
int main(void) {
  double values[] = {4.0, 3.0, -0.125, 1.0 / 3.0};
  const struct vector empty = {.count = 0};
  const struct vector pair = {.items = values, .count = 2};
  const struct vector one = {.items = values, .count = 1};
  const struct vector four = {.items = values, .count = 4};
  struct vector *fresh = vector_create(3);
  if (fresh == NULL) {
    return EXIT_FAILURE;
  }

  // The first two print nothing.
  printf("Vectors without values:\n");
  vector_print(NULL);
  vector_print(&empty);
  printf("Vectors with values:\n");
  vector_print(fresh);
  vector_print(&pair);
  vector_print(&one);
  vector_print(&four);
  printf("Inside of a line: ");
  vector_print_values(NULL);
  vector_print_values(&empty);
  vector_print_values(&pair);
  printf(" and ");
  vector_print_values(&one);
  printf(".\n");
  vector_destroy(fresh);
  printf("In a language with a decimal comma:\n");
  int language_status = unit_test_enter_language("es_ES.utf8", "0,5");
  vector_print(&four);
  unit_test_leave_language();
  return (language_status == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}
