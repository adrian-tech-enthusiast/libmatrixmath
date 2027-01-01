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
 * @file text_unit_tests.c
 * @brief The tests of the text of a vector and a matrix.
 */

#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <test.h>
#include <test_files.h>
#include <test_surroundings.h>
#include "../include/matrixmath.h"
#include "test_checks.h"
#include "text_unit_tests.h"

/**
 * The memory of a disk that fills up. It is larger than the longest text of these tests.
 */
#define DISK_BUFFER_SIZE 1024

/**
 * A vector or a matrix, and its text.
 */
struct text_case {

  /**
   * What is written, for the line of the check.
   *
   * @var const char *name.
   */
  const char *name;

  /**
   * The vector, or NULL for a matrix.
   *
   * @var const struct vector *vector.
   */
  const struct vector *vector;

  /**
   * The matrix, or NULL for a vector.
   *
   * @var const struct matrix *matrix.
   */
  const struct matrix *matrix;

  /**
   * The text.
   *
   * @var const char *expected.
   */
  const char *expected;
};

/**
 * Write the vector or the matrix of a case.
 *
 * @param const struct text_case *test
 *   The case.
 * @param FILE *stream
 *   The stream.
 *
 * @return enum matrix_status
 *   What the function returned.
 */
static enum matrix_status write_case(const struct text_case *test, FILE *stream) {
  return (test->matrix == NULL) ? vector_write_text(test->vector, stream) : matrix_write_text(test->matrix, stream);
}

/**
 * Write a case to an empty file, and compare what stands in it then.
 *
 * @param const struct text_case *test
 *   The case.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_text(const struct text_case *test) {
  FILE *stream = unit_test_open_text("");
  if (stream == NULL) {
    return unit_test_report(test->name, "gets an empty file", false);
  }
  enum matrix_status status = write_case(test, stream);
  size_t failure_count = unit_test_report(test->name, "is written", status == MATRIX_OK);
  int seek_result = fseek(stream, 0, SEEK_SET);
  failure_count += unit_test_report(test->name, "can be read again", seek_result == 0);
  failure_count += unit_test_stream_text(test->name, stream, test->expected);
  fclose(stream);
  return failure_count;
}

/**
 * Write a case to disks that have room for a part of its text only, one for each length. Each
 * answers MATRIX_WRITE_FAILED, and nothing is written after the part that failed: it would stand
 * at the beginning of the memory of the disk, which has an "x" there.
 *
 * @param const struct text_case *test
 *   The case.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_full_disks(const struct text_case *test) {
  size_t length = strlen(test->expected);
  size_t right_count = 0;
  for (size_t room = 0; room <= length; room++) {
    char buffer[DISK_BUFFER_SIZE] = "";
    FILE *disk = unit_test_open_nearly_full_disk(buffer, sizeof(buffer), room);
    if (disk == NULL) {
      return unit_test_report(test->name, "gets a disk that fills up", false);
    }
    enum matrix_status status = write_case(test, disk);
    enum matrix_status expected_status = (room < length) ? MATRIX_WRITE_FAILED : MATRIX_OK;
    right_count += status == expected_status && buffer[0] == 'x';
    (void)fclose(disk); // It fails, as every disk here does.
  }
  return unit_test_report(test->name, "tells each disk that has no room for all of it, and stops there", right_count == length + 1);
}

/**
 * Check each case in the language of the program.
 *
 * @param void *context
 *   Not used.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_plain_texts(void *context) {
  (void)context;
  double values[] = {4.0, 3.0, -0.125, 1.0 / 3.0, 1e-14, 1000.0};
  const struct vector one = make_vector(values, 1);
  const struct vector six = make_vector(values, 6);
  const struct matrix single = make_matrix(values, 1, 1);
  const struct matrix wide = make_matrix(values, 2, 3);
  const struct text_case cases[] = {
    {"a vector with one value", &one, NULL, "[4.0000000000000]"},
    {"a vector with six values", &six, NULL, "[4.0000000000000, 3.0000000000000, -0.1250000000000, 0.3333333333333, 0.0000000000000, 1000.0000000000000]"},
    {"a matrix with one value", NULL, &single, "[\n [ 4.0000000000000 ]\n]"},
    {"a matrix of 2x3", NULL, &wide, "[\n [ 4.0000000000000  3.0000000000000  -0.1250000000000 ]\n [ 0.3333333333333  0.0000000000000  1000.0000000000000 ]\n]"},
  };
  size_t failure_count = 0;
  for (size_t i = 0; i < sizeof(cases) / sizeof(cases[0]); i++) {
    failure_count += check_text(&cases[i]);
    failure_count += check_full_disks(&cases[i]);
  }
  return failure_count;
}

/**
 * Check a vector and a matrix in a language with a decimal comma.
 *
 * @param void *context
 *   Not used.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_spanish_texts(void *context) {
  (void)context;
  double values[] = {0.5, -2.25};
  const struct vector pair = make_vector(values, 2);
  const struct matrix row = make_matrix(values, 1, 2);
  const struct text_case cases[] = {
    {"a vector in Spanish", &pair, NULL, "[0,5000000000000, -2,2500000000000]"},
    {"a matrix in Spanish", NULL, &row, "[\n [ 0,5000000000000  -2,2500000000000 ]\n]"},
  };
  size_t failure_count = check_text(&cases[0]);
  return failure_count + check_text(&cases[1]);
}

/**
 * Write objects that are missing or have no values, and then objects without a stream. The file
 * stays empty.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_refused_texts(void) {
  double value = 1.0;
  const struct vector one = make_vector(&value, 1);
  const struct matrix single = make_matrix(&value, 1, 1);
  const struct vector empty_vector = {.count = 0};
  const struct matrix empty_matrix = {.row_count = 0};
  FILE *stream = unit_test_open_text("");
  if (stream == NULL) {
    return unit_test_report("the refused texts", "get an empty file", false);
  }
  const struct refused_call calls[] = {
    {"vector_write_text() without a vector", vector_write_text(NULL, stream)},
    {"vector_write_text() without values", vector_write_text(&empty_vector, stream)},
    {"vector_write_text() without a stream", vector_write_text(&one, NULL)},
    {"matrix_write_text() without a matrix", matrix_write_text(NULL, stream)},
    {"matrix_write_text() without values", matrix_write_text(&empty_matrix, stream)},
    {"matrix_write_text() without a stream", matrix_write_text(&single, NULL)},
  };
  size_t failure_count = check_refused_calls(calls, sizeof(calls) / sizeof(calls[0]));
  int seek_result = fseek(stream, 0, SEEK_SET);
  failure_count += unit_test_report("the file after the refused texts", "can be read again", seek_result == 0);
  failure_count += unit_test_stream_text("the file after the refused texts", stream, "");
  fclose(stream);
  return failure_count;
}

/** {@inheritdoc} */
size_t run_text_unit_tests(void) {
  size_t failure_count = check_plain_texts(NULL);
  failure_count += unit_test_in_language("es_ES.utf8", "0,5", check_spanish_texts, NULL);
  failure_count += check_refused_texts();
  return failure_count;
}
