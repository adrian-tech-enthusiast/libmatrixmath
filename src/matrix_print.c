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
 * @file matrix_print.c
 * @brief Print a matrix to the standard output, for a look at its values.
 */

#include <stdio.h>
#include "../include/matrixmath.h"
#include "matrix_layout.h"

/**
 * Print one row on a line of its own.
 *
 * @param const double *values
 *   The values of the row.
 * @param int count
 *   The number of values.
 */
static void print_row(const double *values, int count) {
  printf(" [");
  for (int i = 0; i < count; i++) {
    printf(" %.13f ", values[i]);
  }
  printf("]\n");
}

/** {@inheritdoc} */
void matrix_print(const struct matrix *matrix) {
  if (!matrix_internal_has_values(matrix)) {
    return;
  }
  printf("[\n");
  for (int row = 0; row < matrix->rows; row++) {
    const double *values = &matrix->items[row * matrix->columns];
    print_row(values, matrix->columns);
  }
  printf("]\n");
}
