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
 * @file random_fill_unit_tests.c
 * @brief The tests of what a random fill refuses, and of the ends of its range.
 */

#include <float.h>
#include <math.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <test.h>
#include "../include/matrixmath.h"
#include "random_fill_unit_tests.h"
#include "stub_generator.h"
#include "test_checks.h"

/**
 * How many values a vector and a matrix of these tests have.
 */
#define VALUE_COUNT 3

/**
 * A generator that gives the numbers of a list.
 */
struct number_list {

  /**
   * The numbers: VALUE_COUNT of them.
   *
   * @var const double *numbers.
   */
  const double *numbers;

  /**
   * How many it has given.
   *
   * @var int call_count.
   */
  int call_count;
};

/**
 * Give the next number of a list, from the start again after the last one.
 *
 * @param void *state
 *   The struct number_list.
 *
 * @return double
 *   The number.
 */
static double next_number(void *state) {
  struct number_list *list = state;
  double number = list->numbers[list->call_count % VALUE_COUNT];
  list->call_count++;
  return number;
}

/**
 * Fill a vector.
 *
 * @param const struct random_fill *fill
 *   The fill.
 * @param int expected_status
 *   What the call must return.
 * @param const double *expected
 *   What the vector must hold after it.
 *
 * @return int
 *   1 when both are right, otherwise 0.
 */
static int is_vector_fill_right(const struct random_fill *fill, int expected_status, const double *expected) {
  struct vector *vector = vector_create_with_value(VALUE_COUNT, EARLIER_VALUE);
  if (vector == NULL) {
    return 0;
  }
  int status = vector_fill_random(vector, fill);
  int is_right = status == expected_status && unit_test_are_same_numbers(vector->items, expected, VALUE_COUNT);
  vector_destroy(vector);
  return is_right;
}

/**
 * Fill a matrix with one row.
 *
 * @param const struct random_fill *fill
 *   The fill.
 * @param int expected_status
 *   What the call must return.
 * @param const double *expected
 *   What the matrix must hold after it.
 *
 * @return int
 *   1 when both are right, otherwise 0.
 */
static int is_matrix_fill_right(const struct random_fill *fill, int expected_status, const double *expected) {
  struct matrix *matrix = matrix_create(1, VALUE_COUNT);
  if (matrix == NULL) {
    return 0;
  }
  int fill_status = matrix_fill(matrix, EARLIER_VALUE);
  int status = matrix_fill_random(matrix, fill);
  int is_right = fill_status == 0 && status == expected_status && unit_test_are_same_numbers(matrix->items, expected, VALUE_COUNT);
  matrix_destroy(matrix);
  return is_right;
}

/**
 * Tell whether no vector and no matrix is created with a fill.
 *
 * @param const struct random_fill *fill
 *   The fill.
 *
 * @return int
 *   1 when both functions give NULL, otherwise 0.
 */
static int is_creation_refused(const struct random_fill *fill) {
  struct vector *vector = vector_create_random(VALUE_COUNT, fill);
  struct matrix *matrix = matrix_create_random(1, VALUE_COUNT, fill);
  int is_refused = vector == NULL && matrix == NULL;
  vector_destroy(vector);
  matrix_destroy(matrix);
  return is_refused;
}

/**
 * Two limits that give no range.
 */
struct limits {

  /**
   * The smallest value.
   *
   * @var double minimum.
   */
  double minimum;

  /**
   * The limit above it.
   *
   * @var double maximum.
   */
  double maximum;
};

/**
 * The limits: NaN and infinite ones, two in the wrong order, two that are the same, and two
 * that lie further apart than a double can say.
 */
static const struct limits refused_limits[] = {
  {NAN, 1.0},
  {0.0, NAN},
  {NAN, NAN},
  {-INFINITY, 0.0},
  {0.0, INFINITY},
  {INFINITY, INFINITY},
  {1.0, 0.5},
  {7.0, 7.0},
  {0.0, 0.0},
  {-DBL_MAX, DBL_MAX},
};

/**
 * Use limits that give no range. No value may change, and the generator isn't asked.
 *
 * @return int
 *   The number of failures.
 */
static int check_limits(void) {
  static const double numbers[VALUE_COUNT] = {0.0, 0.25, 0.5};
  static const double unchanged[VALUE_COUNT] = {EARLIER_VALUE, EARLIER_VALUE, EARLIER_VALUE};
  int failure_count = 0;
  for (size_t i = 0; i < sizeof(refused_limits) / sizeof(refused_limits[0]); i++) {
    const struct limits *limits = &refused_limits[i];
    struct number_list list = {.numbers = numbers, .call_count = 0};
    const struct random_fill fill = {.minimum = limits->minimum, .maximum = limits->maximum, .uniform = next_number, .state = &list};
    int is_right = is_vector_fill_right(&fill, 1, unchanged) && is_matrix_fill_right(&fill, 1, unchanged);
    int is_refused = is_creation_refused(&fill) && list.call_count == 0;
    char name[NAME_SIZE];
    (void)snprintf(name, sizeof(name), "random values from %g to %g", limits->minimum, limits->maximum); // The room is enough for two numbers.
    failure_count += unit_test_report(name, is_right != 0 && is_refused != 0, "are refused, and nothing changes");
  }
  return failure_count;
}

/**
 * Leave out the fill, and leave out its generator.
 *
 * @return int
 *   The number of failures.
 */
static int check_missing_generator(void) {
  static const double unchanged[VALUE_COUNT] = {EARLIER_VALUE, EARLIER_VALUE, EARLIER_VALUE};
  const struct random_fill fill = {.minimum = 0.0, .maximum = 1.0, .uniform = NULL, .state = NULL};
  int is_right = is_vector_fill_right(&fill, 1, unchanged) && is_matrix_fill_right(&fill, 1, unchanged);
  int is_refused = is_creation_refused(&fill);
  int failure_count = unit_test_report("a fill without a generator", is_right != 0 && is_refused != 0, "is refused, and nothing changes");
  is_right = is_vector_fill_right(NULL, 1, unchanged) && is_matrix_fill_right(NULL, 1, unchanged);
  is_refused = is_creation_refused(NULL);
  failure_count += unit_test_report("no fill at all", is_right != 0 && is_refused != 0, "is refused, and nothing changes");
  return failure_count;
}

/**
 * A range, and what the ends and the middle of a generator's numbers give in it.
 */
struct range_case {

  /**
   * The two limits.
   *
   * @var struct limits limits.
   */
  struct limits limits;

  /**
   * The values for 0, for the largest number below 1, and for 0.5.
   *
   * @var double expected[VALUE_COUNT].
   */
  double expected[VALUE_COUNT];
};

/**
 * The ranges. In both, the largest number below 1 rounds the sum up to the upper limit, and
 * that isn't in the range any more. The largest double below -1 is further away from 0 than
 * -1, and the one below 2 is nearer to it.
 */
static const struct range_case range_cases[] = {
  {{1.0, 2.0}, {1.0, 2.0 - DBL_EPSILON, 1.5}},
  {{-2.0, -1.0}, {-2.0, -1.0 - DBL_EPSILON, -1.5}},
};

/**
 * Take the ends of what a generator may give, in each range.
 *
 * @return int
 *   The number of failures.
 */
static int check_ends_of_range(void) {
  double largest_number = nextafter(1.0, 0.0);
  const double numbers[VALUE_COUNT] = {0.0, largest_number, 0.5};
  int failure_count = 0;
  for (size_t i = 0; i < sizeof(range_cases) / sizeof(range_cases[0]); i++) {
    const struct range_case *test = &range_cases[i];
    struct number_list list = {.numbers = numbers, .call_count = 0};
    const struct random_fill fill = {.minimum = test->limits.minimum, .maximum = test->limits.maximum, .uniform = next_number, .state = &list};
    int is_right = is_vector_fill_right(&fill, 0, test->expected) && is_matrix_fill_right(&fill, 0, test->expected);
    char name[NAME_SIZE];
    (void)snprintf(name, sizeof(name), "random values from %g to below %g", fill.minimum, fill.maximum); // The room is enough for two numbers.
    failure_count += unit_test_report(name, is_right, "reach the first limit, and stay below the second one");
  }
  return failure_count;
}

/**
 * The numbers that a generator must not give.
 */
static const double wrong_numbers[] = {NAN, INFINITY, -INFINITY, 1.0, 57.0, -0.25};

/**
 * Use a generator whose second number is wrong. The first value is new then, and the others
 * are as they were.
 *
 * @return int
 *   The number of failures.
 */
static int check_wrong_generator(void) {
  static const double expected[VALUE_COUNT] = {1.5, EARLIER_VALUE, EARLIER_VALUE};
  int failure_count = 0;
  for (size_t i = 0; i < sizeof(wrong_numbers) / sizeof(wrong_numbers[0]); i++) {
    const double numbers[VALUE_COUNT] = {0.5, wrong_numbers[i], 0.5};

    // Each call begins with the first number.
    struct number_list vector_list = {.numbers = numbers, .call_count = 0};
    struct number_list matrix_list = vector_list;
    struct random_fill fill = {.minimum = 1.0, .maximum = 2.0, .uniform = next_number, .state = &vector_list};
    int is_right = is_vector_fill_right(&fill, 1, expected);
    fill.state = &matrix_list;
    is_right = is_right != 0 && is_matrix_fill_right(&fill, 1, expected) && is_creation_refused(&fill);
    char name[NAME_SIZE];
    (void)snprintf(name, sizeof(name), "a generator that gives %g", wrong_numbers[i]); // The room is enough for a number.
    failure_count += unit_test_report(name, is_right, "is refused");
  }
  return failure_count;
}

/**
 * Fill with the generator that gives 0, 0.25, 0.5 and 0.75 again and again: from
 * 2 to 4, these are 2, 2.5, 3 and 3.5.
 *
 * @return int
 *   The number of failures.
 */
static int check_known_fills(void) {
  double expected_values[] = {2.0, 2.5, 3.0, 3.5, 2.0, 2.5};
  double vector_values[4] = {0.0};
  double matrix_values[6] = {0.0};
  struct vector vector = {.items = vector_values, .count = 4};
  struct matrix matrix = {.items = matrix_values, .rows = 2, .columns = 3};
  const struct matrix expected = {.items = expected_values, .rows = 2, .columns = 3};
  struct stub_generator_state state = {0};
  const struct random_fill fill = {.minimum = 2.0, .maximum = 4.0, .uniform = stub_uniform, .state = &state};
  int vector_result = vector_fill_random(&vector, &fill);

  // Four numbers later, the generator is at its start again.
  int matrix_result = matrix_fill_random(&matrix, &fill);
  int failure_count = unit_test_report("both random fills", vector_result == 0 && matrix_result == 0, "return 0");
  failure_count += check_vector_values("vector_fill_random()", &vector, expected_values, 4);
  failure_count += check_matrix_values("matrix_fill_random()", &matrix, &expected);
  return failure_count;
}

/**
 * Create a vector and a matrix with the same generator.
 *
 * @return int
 *   The number of failures.
 */
static int check_known_creations(void) {
  double expected_values[] = {2.0, 2.5, 3.0, 3.5, 2.0, 2.5};
  const struct matrix expected = {.items = expected_values, .rows = 2, .columns = 3};
  struct stub_generator_state vector_state = {0};
  struct stub_generator_state matrix_state = {0};
  struct random_fill fill = {.minimum = 2.0, .maximum = 4.0, .uniform = stub_uniform, .state = &vector_state};
  struct vector *vector = vector_create_random(5, &fill);
  fill.state = &matrix_state;
  struct matrix *matrix = matrix_create_random(2, 3, &fill);
  int failure_count = check_vector_values("vector_create_random()", vector, expected_values, 5);
  failure_count += check_matrix_values("matrix_create_random()", matrix, &expected);
  vector_destroy(vector);
  matrix_destroy(matrix);
  return failure_count;
}

/**
 * Fill a vector and a matrix that are missing, and create them without values.
 *
 * @return int
 *   The number of failures.
 */
static int check_missing_objects(void) {
  struct stub_generator_state state = {0};
  const struct random_fill fill = {.minimum = 2.0, .maximum = 4.0, .uniform = stub_uniform, .state = &state};
  const struct refused_call calls[] = {
    {"vector_fill_random() without a vector", vector_fill_random(NULL, &fill)},
    {"matrix_fill_random() without a matrix", matrix_fill_random(NULL, &fill)},
  };
  const struct refused_result results[] = {
    {"vector_create_random() with 0 values", vector_create_random(0, &fill)},
    {"matrix_create_random() with 0 rows", matrix_create_random(0, 3, &fill)},
  };
  int failure_count = check_refused_calls(calls, sizeof(calls) / sizeof(calls[0]));
  failure_count += check_refused_results(results, sizeof(results) / sizeof(results[0]));
  failure_count += unit_test_report("the generator", state.index == 0, "isn't called for them");
  return failure_count;
}

/** {@inheritdoc} */
int run_random_fill_unit_tests(void) {
  int failure_count = check_known_fills();
  failure_count += check_known_creations();
  failure_count += check_missing_objects();
  failure_count += check_limits();
  failure_count += check_missing_generator();
  failure_count += check_ends_of_range();
  failure_count += check_wrong_generator();
  return (failure_count == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}
