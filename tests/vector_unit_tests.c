/**
 * @file vector_unit_tests.c
 * @brief The tests of vectors: how they are made, read, filled, copied and joined.
 */

#include <limits.h>
#include <test.h>
#include "../include/matrixmath.h"
#include "unit_test_checks.h"
#include "vector_unit_tests.h"

/**
 * The number of values in the vector whose positions are tested.
 */
#define POSITION_COUNT 20

/**
 * Create a vector: its values are 0.
 *
 * @return int
 *   EXIT_SUCCESS or EXIT_FAILURE.
 */
static int check_creation(void) {
  const double expected[] = {0.0, 0.0, 0.0};
  struct vector *vector = vector_create(3);
  int status = unit_test_vector("vector_create()", vector, expected, 3);
  vector_destroy(vector);
  return status;
}

/**
 * Create a vector whose values are one number.
 *
 * @return int
 *   EXIT_SUCCESS or EXIT_FAILURE.
 */
static int check_creation_with_value(void) {
  const double expected[] = {4.5, 4.5, 4.5};
  struct vector *vector = vector_create_with_value(3, 4.5);
  int status = unit_test_vector("vector_create_with_value()", vector, expected, 3);
  vector_destroy(vector);
  return status;
}

/**
 * Ask for vectors without values.
 *
 * @return int
 *   EXIT_SUCCESS or EXIT_FAILURE.
 */
static int check_refused_sizes(void) {
  const struct unit_test_refused_result results[] = {
    {"vector_create() with 0 values", vector_create(0)},
    {"vector_create() with -1 values", vector_create(-1)},
    {"vector_create_with_value() with 0 values", vector_create_with_value(0, 4.5)},
    {"vector_create_with_value() with -1 values", vector_create_with_value(-1, 4.5)},
  };
  return unit_test_refused_results(results, sizeof(results) / sizeof(results[0]));
}

/**
 * Write and read each position of a vector.
 *
 * @return int
 *   EXIT_SUCCESS or EXIT_FAILURE.
 */
static int check_positions(void) {
  double values[POSITION_COUNT] = {0.0};
  double expected[POSITION_COUNT];
  struct vector vector = {.items = values, .count = POSITION_COUNT};
  int right_count = 0;
  for (int i = 0; i < POSITION_COUNT; i++) {
    expected[i] = i / 10.0 - 1.0;
    const double *written_place = vector_set(&vector, i, expected[i]);
    const double *read_place = vector_get(&vector, i);
    right_count += written_place == &values[i] && read_place == &values[i];
  }
  int place_status = unit_test_report("vector_set() and vector_get()", right_count == POSITION_COUNT, "give the place of each value");
  int value_status = unit_test_vector("vector_set() at each position", &vector, expected, POSITION_COUNT);
  return unit_test_both(place_status, value_status);
}

/**
 * Fill a vector with one number.
 *
 * @return int
 *   EXIT_SUCCESS or EXIT_FAILURE.
 */
static int check_fill(void) {
  double values[] = {1.0, 2.0};
  const double expected[] = {4.5, 4.5};
  struct vector vector = {.items = values, .count = 2};
  int result = vector_fill(&vector, 4.5);
  int call_status = unit_test_report("vector_fill()", result == 0, "returns 0");
  int value_status = unit_test_vector("vector_fill()", &vector, expected, 2);
  return unit_test_both(call_status, value_status);
}

/**
 * Copy a vector into another one, and into itself.
 *
 * @return int
 *   EXIT_SUCCESS or EXIT_FAILURE.
 */
static int check_copy(void) {
  double values[] = {4.0, 3.0};
  double copied_values[] = {UNIT_TEST_EARLIER_VALUE, UNIT_TEST_EARLIER_VALUE};
  const double expected[] = {4.0, 3.0};
  struct vector source = {.items = values, .count = 2};
  struct vector dest = {.items = copied_values, .count = 2};
  int copy_result = vector_copy(&source, &dest);
  int own_copy_result = vector_copy(&source, &source);
  int call_status = unit_test_report("vector_copy(), also into itself,", copy_result == 0 && own_copy_result == 0, "returns 0");
  int copy_status = unit_test_vector("vector_copy()", &dest, expected, 2);
  int source_status = unit_test_vector("the source of vector_copy()", &source, expected, 2);
  int value_status = unit_test_both(copy_status, source_status);
  return unit_test_both(call_status, value_status);
}

/**
 * Clone a vector: the clone has values of its own.
 *
 * @return int
 *   EXIT_SUCCESS or EXIT_FAILURE.
 */
static int check_clone(void) {
  double values[] = {4.0, 3.0};
  const struct vector vector = {.items = values, .count = 2};
  struct vector *clone = vector_clone(&vector);
  int is_apart = clone != NULL && clone->items != values;
  int place_status = unit_test_report("vector_clone()", is_apart, "gives values of its own");
  int value_status = unit_test_vector("vector_clone()", clone, values, 2);
  vector_destroy(clone);
  return unit_test_both(place_status, value_status);
}

/**
 * Join two vectors of different sizes, in both orders.
 *
 * @return int
 *   EXIT_SUCCESS or EXIT_FAILURE.
 */
static int check_concatenation(void) {
  double long_values[] = {4.0, 3.0, 5.0};
  double short_values[] = {1.0, 2.0};
  const double long_first[] = {4.0, 3.0, 5.0, 1.0, 2.0};
  const double short_first[] = {1.0, 2.0, 4.0, 3.0, 5.0};
  const struct vector long_vector = {.items = long_values, .count = 3};
  const struct vector short_vector = {.items = short_values, .count = 2};
  struct vector *long_result = vector_concatenate(&long_vector, &short_vector);
  struct vector *short_result = vector_concatenate(&short_vector, &long_vector);
  int long_status = unit_test_vector("vector_concatenate() of 3 and 2 values", long_result, long_first, 5);
  int short_status = unit_test_vector("vector_concatenate() of 2 and 3 values", short_result, short_first, 5);
  vector_destroy(long_result);
  vector_destroy(short_result);
  return unit_test_both(long_status, short_status);
}

/**
 * Join two vectors that have more values together than an int can count.
 *
 * @return int
 *   EXIT_SUCCESS or EXIT_FAILURE.
 */
static int check_too_long_concatenation(void) {
  double value = 1.0;
  const struct vector longest = {.items = &value, .count = INT_MAX};
  const struct vector one = {.items = &value, .count = 1};
  const struct unit_test_refused_result results[] = {
    {"vector_concatenate() of INT_MAX and 1 values", vector_concatenate(&longest, &one)},
    {"vector_concatenate() of 1 and INT_MAX values", vector_concatenate(&one, &longest)},
  };
  return unit_test_refused_results(results, sizeof(results) / sizeof(results[0]));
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
 * @return int
 *   EXIT_SUCCESS or EXIT_FAILURE.
 */
static int check_walk(void) {
  double values[] = {1.0, 2.0, 3.0, 4.0, 5.0};
  const double expected[] = {1.0, 8.0, 27.0, 64.0, 125.0};
  struct vector vector = {.items = values, .count = 5};
  int walk_result = vector_walk(&vector, cube);
  int walk_status = unit_test_report("vector_walk()", walk_result == 0, "returns 0");
  int value_status = unit_test_vector("vector_walk()", &vector, expected, 5);
  return unit_test_both(walk_status, value_status);
}

/** {@inheritdoc} */
int run_vector_unit_tests(void) {
  static const unit_test_check checks[] = {
    check_creation,
    check_creation_with_value,
    check_refused_sizes,
    check_positions,
    check_fill,
    check_copy,
    check_clone,
    check_concatenation,
    check_too_long_concatenation,
    check_walk,
  };
  return unit_test_run_checks(checks, sizeof(checks) / sizeof(checks[0]));
}
