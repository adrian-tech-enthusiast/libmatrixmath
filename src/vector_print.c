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
 * @file vector_print.c
 * @brief Print a vector to the standard output, for a look at its values.
 */

#include <stddef.h>
#include <stdio.h>
#include "../include/matrixmath.h"
#include "vector_layout.h"

/** {@inheritdoc} */
void vector_print_values(const struct vector *vector) {
  if (!vector_has_values(vector)) {
    return;
  }
  printf("[");
  const char *separator = "";
  for (size_t i = 0; i < vector->count; i++) {
    printf("%s%.13f", separator, vector->items[i]);
    separator = ", ";
  }
  printf("]");
}

/** {@inheritdoc} */
void vector_print(const struct vector *vector) {
  if (!vector_has_values(vector)) {
    return;
  }
  vector_print_values(vector);
  printf("\n");
}
