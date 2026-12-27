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

/**
 * How many values a vector and a matrix of these tests have.
 */
#define VALUE_COUNT 3

/**
 * What stands in them before a fill. No fill of these tests gives it.
 */
#define EARLIER_VALUE 99.0

/**
 * The room for the name of a check.
 */
#define NAME_SIZE 160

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
 * Tell whether an object holds these values, bit for bit but for the sign of 0.
 *
 * @param const double *values
 *   Its values.
 * @param const double *expected
 *   The right ones.
 *
 * @return int
 *   1 when they are the same, otherwise 0.
 */
static int holds_values(const double *values, const double *expected) {
  int same_count = 0;
  for (int i = 0; i < VALUE_COUNT; i++) {
    same_count += values[i] == expected[i];
  }
  return same_count == VALUE_COUNT;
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
  int is_right = status == expected_status && holds_values(vector->items, expected);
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
  int is_right = fill_status == 0 && status == expected_status && holds_values(matrix->items, expected);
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
 *   EXIT_SUCCESS or EXIT_FAILURE.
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
    (void)snprintf(name, sizeof(name), "random values from %g to %g", limits->minimum, limits->maximum);
    int status = unit_test_report(name, is_right && is_refused, "are refused, and nothing changes");
    failure_count += (status == EXIT_SUCCESS) ? 0 : 1;
  }
  return (failure_count == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}

/**
 * Leave out the fill, and leave out its generator.
 *
 * @return int
 *   EXIT_SUCCESS or EXIT_FAILURE.
 */
static int check_missing_generator(void) {
  static const double unchanged[VALUE_COUNT] = {EARLIER_VALUE, EARLIER_VALUE, EARLIER_VALUE};
  const struct random_fill fill = {.minimum = 0.0, .maximum = 1.0, .uniform = NULL, .state = NULL};
  int is_right = is_vector_fill_right(&fill, 1, unchanged) && is_matrix_fill_right(&fill, 1, unchanged);
  int is_refused = is_creation_refused(&fill);
  int generator_status = unit_test_report("a fill without a generator", is_right && is_refused, "is refused, and nothing changes");
  is_right = is_vector_fill_right(NULL, 1, unchanged) && is_matrix_fill_right(NULL, 1, unchanged);
  is_refused = is_creation_refused(NULL);
  int fill_status = unit_test_report("no fill at all", is_right && is_refused, "is refused, and nothing changes");
  return (generator_status == EXIT_SUCCESS) ? fill_status : EXIT_FAILURE;
}

/**
 * Take the ends of what a generator may give. The largest number below 1 rounds the sum up
 * to 2, and that isn't in the range any more.
 *
 * @return int
 *   EXIT_SUCCESS or EXIT_FAILURE.
 */
static int check_ends_of_range(void) {
  double largest_number = nextafter(1.0, 0.0);
  double largest_value = nextafter(2.0, 1.0);
  const double numbers[VALUE_COUNT] = {0.0, largest_number, 0.5};
  const double expected[VALUE_COUNT] = {1.0, largest_value, 1.5};
  struct number_list list = {.numbers = numbers, .call_count = 0};
  const struct random_fill fill = {.minimum = 1.0, .maximum = 2.0, .uniform = next_number, .state = &list};
  int is_right = is_vector_fill_right(&fill, 0, expected) && is_matrix_fill_right(&fill, 0, expected);
  return unit_test_report("random values from 1 to 2", is_right, "can be 1, and stay below 2");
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
 *   EXIT_SUCCESS or EXIT_FAILURE.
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
    is_right = is_right && is_matrix_fill_right(&fill, 1, expected) && is_creation_refused(&fill);
    char name[NAME_SIZE];
    (void)snprintf(name, sizeof(name), "a generator that gives %g", wrong_numbers[i]);
    int status = unit_test_report(name, is_right, "is refused");
    failure_count += (status == EXIT_SUCCESS) ? 0 : 1;
  }
  return (failure_count == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}

/** {@inheritdoc} */
int random_fill_tests(void) {
  printf("------------ Random fills. ------------\n");
  int (*const checks[])(void) = {check_limits, check_missing_generator, check_ends_of_range, check_wrong_generator};
  int exit_status = EXIT_SUCCESS;
  for (size_t i = 0; i < sizeof(checks) / sizeof(checks[0]); i++) {
    if (checks[i]() != EXIT_SUCCESS) {
      exit_status = EXIT_FAILURE;
    }
  }
  return exit_status;
}
