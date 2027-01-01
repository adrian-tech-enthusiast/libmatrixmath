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
 * @file vector_text.c
 * @brief Write a vector to a stream, for a person who looks at its values.
 */

#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include "../include/matrixmath.h"

/** {@inheritdoc} */
enum matrix_status vector_write_text(const struct vector *vector, FILE *stream) {
  if (!vector_has_values(vector) || stream == NULL) {
    return MATRIX_BAD_ARGUMENT;
  }
  bool is_written = (fprintf(stream, "[") >= 0);
  const char *separator = "";
  for (size_t i = 0; i < vector->count && is_written; i++) {
    is_written = (fprintf(stream, "%s%.13f", separator, vector->items[i]) >= 0);
    separator = ", ";
  }
  is_written = is_written && fprintf(stream, "]") >= 0;
  return is_written ? MATRIX_OK : MATRIX_WRITE_FAILED;
}
