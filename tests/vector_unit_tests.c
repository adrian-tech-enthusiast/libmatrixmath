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
 * @file vector_unit_tests.c
 * @brief The tests of vectors: how they are made, read, filled, copied and joined.
 */

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <test.h>
#include "../include/matrixmath.h"
#include "test_checks.h"
#include "vector_unit_tests.h"

/**
 * The number of values in the vector whose positions are tested.
 */
#define POSITION_COUNT 20

/**
 * Create a vector: its values are 0.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_creation(void) {
  const double expected[] = {0.0, 0.0, 0.0};
  struct vector *vector = vector_create(3);
  size_t failure_count = check_vector_values("vector_create()", vector, expected, 3);
  vector_destroy(&vector);
  return failure_count;
}

/**
 * Create a vector whose values are one number.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_creation_with_value(void) {
  const double expected[] = {4.5, 4.5, 4.5};
  struct vector *vector = vector_create_with_value(3, 4.5);
  size_t failure_count = check_vector_values("vector_create_with_value()", vector, expected, 3);
  vector_destroy(&vector);
  return failure_count;
}

/**
 * Ask for vectors without values, and for some that are too large.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_refused_sizes(void) {
  const struct refused_result results[] = {
    {"vector_create() with 0 values", vector_create(0)},
    {"vector_create() with SIZE_MAX values", vector_create(SIZE_MAX)},
    {"vector_create() with more bytes than a size_t can count", vector_create(SIZE_MAX / sizeof(double) + 1)},
    {"vector_create_with_value() with 0 values", vector_create_with_value(0, 4.5)},
    {"vector_create_with_value() with SIZE_MAX values", vector_create_with_value(SIZE_MAX, 4.5)},
  };
  return check_refused_results(results, sizeof(results) / sizeof(results[0]));
}

/**
 * Write and read each position of a vector.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_positions(void) {
  double values[POSITION_COUNT] = {0.0};
  double expected[POSITION_COUNT];
  struct vector vector = {.items = values, .count = POSITION_COUNT};
  size_t right_count = 0;
  for (size_t i = 0; i < POSITION_COUNT; i++) {
    expected[i] = (double)i / 10.0 - 1.0;
    const double *written_place = vector_set(&vector, i, expected[i]);
    const double *read_place = vector_get(&vector, i);
    right_count += written_place == &values[i] && read_place == &values[i];
  }
  size_t failure_count = unit_test_report("vector_set() and vector_get()", "give the place of each value", right_count == POSITION_COUNT);
  failure_count += check_vector_values("vector_set() at each position", &vector, expected, POSITION_COUNT);
  return failure_count;
}

/**
 * Fill a vector with one number.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_fill(void) {
  double values[] = {1.0, 2.0};
  const double expected[] = {4.5, 4.5};
  struct vector vector = {.items = values, .count = 2};
  enum matrix_status result = vector_fill(&vector, 4.5);
  size_t failure_count = unit_test_report("vector_fill()", "returns MATRIX_OK", result == MATRIX_OK);
  failure_count += check_vector_values("vector_fill()", &vector, expected, 2);
  return failure_count;
}

/**
 * Copy a vector into another one, and into itself.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_copy(void) {
  double values[] = {4.0, 3.0};
  double copied_values[] = {EARLIER_VALUE, EARLIER_VALUE};
  const double expected[] = {4.0, 3.0};
  struct vector source = {.items = values, .count = 2};
  struct vector dest = {.items = copied_values, .count = 2};
  enum matrix_status copy_result = vector_copy(&source, &dest);
  enum matrix_status own_copy_result = vector_copy(&source, &source);
  size_t failure_count = unit_test_report("vector_copy(), also into itself,", "returns MATRIX_OK", copy_result == MATRIX_OK && own_copy_result == MATRIX_OK);
  failure_count += check_vector_values("vector_copy()", &dest, expected, 2);
  failure_count += check_vector_values("the source of vector_copy()", &source, expected, 2);
  return failure_count;
}

/**
 * Clone a vector: the clone has values of its own.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_clone(void) {
  double values[] = {4.0, 3.0};
  const struct vector vector = {.items = values, .count = 2};
  struct vector *clone = vector_clone(&vector);
  bool is_apart = clone != NULL && clone->items != values;
  size_t failure_count = unit_test_report("vector_clone()", "gives values of its own", is_apart);
  failure_count += check_vector_values("vector_clone()", clone, values, 2);
  vector_destroy(&clone);
  return failure_count;
}

/**
 * Join two vectors of different sizes, in both orders.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_concatenation(void) {
  double long_values[] = {4.0, 3.0, 5.0};
  double short_values[] = {1.0, 2.0};
  const double long_first[] = {4.0, 3.0, 5.0, 1.0, 2.0};
  const double short_first[] = {1.0, 2.0, 4.0, 3.0, 5.0};
  const struct vector long_vector = {.items = long_values, .count = 3};
  const struct vector short_vector = {.items = short_values, .count = 2};
  struct vector *long_result = vector_concatenate(&long_vector, &short_vector);
  struct vector *short_result = vector_concatenate(&short_vector, &long_vector);
  size_t failure_count = check_vector_values("vector_concatenate() of 3 and 2 values", long_result, long_first, 5);
  failure_count += check_vector_values("vector_concatenate() of 2 and 3 values", short_result, short_first, 5);
  vector_destroy(&long_result);
  vector_destroy(&short_result);
  return failure_count;
}

/**
 * Join two vectors that have more values together than a size_t can count, or more bytes.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_too_long_concatenation(void) {
  double value = 1.0;
  const struct vector longest = {.items = &value, .count = SIZE_MAX};
  const struct vector half = {.items = &value, .count = SIZE_MAX / sizeof(double) / 2 + 1};
  const struct vector one = {.items = &value, .count = 1};
  const struct refused_result results[] = {
    {"vector_concatenate() of SIZE_MAX and 1 values", vector_concatenate(&longest, &one)},
    {"vector_concatenate() of 1 and SIZE_MAX values", vector_concatenate(&one, &longest)},
    {"vector_concatenate() to more bytes than a size_t can count", vector_concatenate(&half, &half)},
  };
  return check_refused_results(results, sizeof(results) / sizeof(results[0]));
}

/**
 * Give the cube of a number; the callback for vector_walk().
 *
 * @param double value
 *   The number.
 *
 * @return double
 *   Its cube.
 */
static double cube(double value) {
  return value * value * value;
}

/**
 * Replace each value of a vector by its cube.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_walk(void) {
  double values[] = {2.0, 3.0, 4.0, 5.0, 6.0};
  const double expected[] = {8.0, 27.0, 64.0, 125.0, 216.0};
  struct vector vector = {.items = values, .count = 5};
  enum matrix_status walk_result = vector_walk(&vector, cube);
  size_t failure_count = unit_test_report("vector_walk()", "returns MATRIX_OK", walk_result == MATRIX_OK);
  failure_count += check_vector_values("vector_walk()", &vector, expected, 5);
  return failure_count;
}

/**
 * How often add_call_number() was called. The function of a walk gets no context.
 */
static size_t walk_call_count = 0;

/**
 * Add the number of this call to a number; the callback for vector_walk().
 *
 * @param double value
 *   The number.
 *
 * @return double
 *   The sum.
 */
static double add_call_number(double value) {
  walk_call_count++;
  return value + (double)walk_call_count;
}

/**
 * Walk with a function whose answer depends on the order of the calls: one call for each
 * value, from the first to the last.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_walk_order(void) {
  double values[] = {10.0, 20.0, 30.0};
  const double expected[] = {11.0, 22.0, 33.0};
  struct vector vector = make_vector(values, 3);
  walk_call_count = 0;
  enum matrix_status walk_result = vector_walk(&vector, add_call_number);
  size_t failure_count = unit_test_report("vector_walk() with a function that counts", "calls it once for each value", walk_result == MATRIX_OK && walk_call_count == 3);
  failure_count += check_vector_values("vector_walk() from the first value to the last", &vector, expected, 3);
  return failure_count;
}

/**
 * Destroy a vector twice, and then one without an address. The group of these tests also counts the
 * blocks of memory that are left.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_destruction(void) {
  struct vector *vector = vector_create(2);
  size_t failure_count = unit_test_report("a vector", "is created", vector != NULL);
  vector_destroy(&vector);
  failure_count += unit_test_report("vector_destroy()", "sets the pointer to NULL", vector == NULL);
  vector_destroy(&vector);
  vector_destroy(NULL);
  return failure_count;
}

/** {@inheritdoc} */
size_t run_vector_unit_tests(void) {
  size_t failure_count = check_creation();
  failure_count += check_destruction();
  failure_count += check_creation_with_value();
  failure_count += check_refused_sizes();
  failure_count += check_positions();
  failure_count += check_fill();
  failure_count += check_copy();
  failure_count += check_clone();
  failure_count += check_concatenation();
  failure_count += check_too_long_concatenation();
  failure_count += check_walk();
  failure_count += check_walk_order();
  return failure_count;
}
