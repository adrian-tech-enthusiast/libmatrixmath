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

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <test_surroundings.h>
#include "../include/matrixmath.h"

/**
 * Print a matrix. The test compares what was printed.
 *
 * @param void *context
 *   The matrix, a struct matrix.
 *
 * @return size_t
 *   0: nothing is checked here.
 */
static size_t print_matrix(void *context) {
  const struct matrix *matrix = context;
  matrix_print(matrix);
  return 0;
}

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
  const struct matrix empty = {.row_count = 0};
  struct matrix matrix = {.items = values, .row_count = 2, .column_count = 3};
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
  matrix_destroy(&fresh);
  printf("In a language with a decimal comma:\n");
  size_t failure_count = unit_test_in_language("es_ES.utf8", "0,5", print_matrix, &matrix);
  return (failure_count == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}
