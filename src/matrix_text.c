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
 * @file matrix_text.c
 * @brief Write a matrix to a stream, for a person who looks at its values.
 */

#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include "../include/matrixmath.h"

/**
 * Write one row on a line of its own.
 *
 * @param const double *values
 *   The values of the row.
 * @param size_t count
 *   The number of values.
 * @param FILE *stream
 *   The stream.
 *
 * @return bool
 *   True when the stream took all of the line. Nothing follows a part that it didn't take.
 */
static bool write_row(const double *values, size_t count, FILE *stream) {
  bool is_written = (fprintf(stream, " [") >= 0);
  for (size_t i = 0; i < count && is_written; i++) {
    is_written = (fprintf(stream, " %.13f ", values[i]) >= 0);
  }
  return is_written && fprintf(stream, "]\n") >= 0;
}

/** {@inheritdoc} */
enum matrix_status matrix_write_text(const struct matrix *matrix, FILE *stream) {
  if (!matrix_has_values(matrix) || stream == NULL) {
    return MATRIX_BAD_ARGUMENT;
  }
  bool is_written = (fprintf(stream, "[\n") >= 0);
  for (size_t row = 0; row < matrix->row_count && is_written; row++) {
    const double *values = matrix_view_row(matrix, row);
    is_written = write_row(values, matrix->column_count, stream);
  }
  is_written = is_written && fprintf(stream, "]") >= 0;
  return is_written ? MATRIX_OK : MATRIX_WRITE_FAILED;
}
