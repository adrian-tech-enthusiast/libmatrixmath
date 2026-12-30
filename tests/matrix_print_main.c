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
 * @file matrix_print_main.c
 * @brief Print matrices, for the comparison with tests/expected/matrix_print.txt.
 */

#include <stdio.h>
#include <stdlib.h>
#include <test.h>
#include "../include/matrixmath.h"

/**
 * Print a missing matrix, one that was only set to 0, one that was never filled,
 * and one with values. That one is printed in Spanish too, which has a comma as its decimal
 * sign.
 *
 * @return int
 *   EXIT_SUCCESS when all of them were printed, otherwise EXIT_FAILURE.
 */
int main(void) {
  double values[] = {1.0, -2.5, 0.0, 4.0, 0.125, 1000.0};
  const struct matrix empty = {.rows = 0};
  const struct matrix matrix = {.items = values, .rows = 2, .columns = 3};
  struct matrix *fresh = matrix_create(1, 2);
  if (fresh == NULL) {
    return EXIT_FAILURE;
  }

  // The first two print nothing.
  printf("Matrices without values:\n");
  matrix_print(NULL);
  matrix_print(&empty);
  printf("Matrices with values:\n");
  matrix_print(fresh);
  matrix_print(&matrix);
  matrix_destroy(fresh);
  printf("In a language with a decimal comma:\n");
  int language_status = unit_test_enter_language("es_ES.utf8", "0,5");
  matrix_print(&matrix);
  unit_test_leave_language();
  return (language_status == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}
