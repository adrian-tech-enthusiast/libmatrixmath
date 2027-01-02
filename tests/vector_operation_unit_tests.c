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
 * @file vector_operation_unit_tests.c
 * @brief The tests of what is calculated with vectors.
 */

#include <stdio.h>
#include <test.h>
#include "../include/matrixmath.h"
#include "test_checks.h"
#include "vector_operation_unit_tests.h"

/**
 * The number of values in every vector here.
 */
#define VALUE_COUNT 2

/**
 * An operation with two vectors that returns a new one.
 */
struct result_case {

  /**
   * The name of the check.
   *
   * @var const char *name.
   */
  const char *name;

  /**
   * The operation.
   *
   * @var struct vector* (*operation)(const struct vector *, const struct vector *).
   */
  struct vector* (*operation)(const struct vector *, const struct vector *);

  /**
   * The values of the first vector.
   *
   * @var double a[VALUE_COUNT].
   */
  double a[VALUE_COUNT];

  /**
   * The values of the second vector.
   *
   * @var double b[VALUE_COUNT].
   */
  double b[VALUE_COUNT];

  /**
   * The values of the result.
   *
   * @var double expected[VALUE_COUNT].
   */
  double expected[VALUE_COUNT];
};

/**
 * The operations that return a new vector.
 */
static const struct result_case result_cases[] = {
  {"vector_create_sum()", vector_create_sum, {4.0, 3.0}, {1.0, 2.0}, {5.0, 5.0}},
  {"vector_create_sum() of zeros", vector_create_sum, {0.0, 0.0}, {0.0, 0.0}, {0.0, 0.0}},
  {"vector_create_difference()", vector_create_difference, {4.0, 3.0}, {1.0, 2.0}, {3.0, 1.0}},
  {"vector_create_difference() of zeros", vector_create_difference, {0.0, 0.0}, {0.0, 0.0}, {0.0, 0.0}},
  {"vector_create_value_products()", vector_create_value_products, {4.0, 3.0}, {1.0, 2.0}, {4.0, 6.0}},
  {"vector_create_value_products() of zeros", vector_create_value_products, {0.0, 0.0}, {0.0, 0.0}, {0.0, 0.0}},
};

/**
 * Check the operations that return a new vector.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_results(void) {
  size_t failure_count = 0;
  for (size_t i = 0; i < sizeof(result_cases) / sizeof(result_cases[0]); i++) {
    struct result_case test = result_cases[i];
    const struct vector a = {.items = test.a, .count = VALUE_COUNT};
    const struct vector b = {.items = test.b, .count = VALUE_COUNT};
    struct vector *result = test.operation(&a, &b);
    failure_count += check_vector_values(test.name, result, test.expected, VALUE_COUNT);
    vector_destroy(&result);
  }
  return failure_count;
}

/**
 * An operation with two vectors that writes into a vector of the caller. The
 * operands are [4, 3] and [1, 2].
 */
struct destination_case {

  /**
   * The name of the function.
   *
   * @var const char *name.
   */
  const char *name;

  /**
   * The operation.
   *
   * @var enum matrix_status (*operation)(const struct vector *, const struct vector *,
   *   struct vector *).
   */
  enum matrix_status (*operation)(const struct vector *, const struct vector *, struct vector *);

  /**
   * The values of the result.
   *
   * @var double expected[VALUE_COUNT].
   */
  double expected[VALUE_COUNT];
};

/**
 * The operations that write into a vector of the caller.
 */
static const struct destination_case destination_cases[] = {
  {"vector_add_into()", vector_add_into, {5.0, 5.0}},
  {"vector_subtract_into()", vector_subtract_into, {3.0, 1.0}},
  {"vector_multiply_values_into()", vector_multiply_values_into, {4.0, 6.0}},
};

/**
 * Check one operation with three destinations: a vector of its own, the first
 * operand and the second one.
 *
 * @param const struct destination_case *test
 *   The operation.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_three_destinations(const struct destination_case *test) {
  static const char *const places[] = {"a vector of its own", "the first operand", "the second operand"};
  size_t failure_count = 0;
  for (size_t i = 0; i < 3; i++) {
    double values[][VALUE_COUNT] = {{EARLIER_VALUE, EARLIER_VALUE}, {4.0, 3.0}, {1.0, 2.0}};
    const struct vector a = make_vector(values[1], VALUE_COUNT);
    const struct vector b = make_vector(values[2], VALUE_COUNT);
    struct vector dest = make_vector(values[i], VALUE_COUNT);
    enum matrix_status result = test->operation(&a, &b, &dest);
    char name[NAME_SIZE];
    (void)snprintf(name, sizeof(name), "%s into %s", test->name, places[i]); // A name that is cut still names the function.
    failure_count += unit_test_report(name, "returns MATRIX_OK", result == MATRIX_OK);
    failure_count += check_vector_values(name, &dest, test->expected, VALUE_COUNT);
  }
  return failure_count;
}

/**
 * Check the operations that write into a vector of the caller.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_destinations(void) {
  size_t failure_count = 0;
  for (size_t i = 0; i < sizeof(destination_cases) / sizeof(destination_cases[0]); i++) {
    failure_count += check_three_destinations(&destination_cases[i]);
  }
  return failure_count;
}

/**
 * An operation of the number 4.5 with a vector.
 */
struct scalar_case {

  /**
   * The name of the check.
   *
   * @var const char *name.
   */
  const char *name;

  /**
   * The operation.
   *
   * @var struct vector* (*operation)(const struct vector *, double).
   */
  struct vector* (*operation)(const struct vector *, double);

  /**
   * The values of the vector.
   *
   * @var double values[VALUE_COUNT].
   */
  double values[VALUE_COUNT];

  /**
   * The values of the result.
   *
   * @var double expected[VALUE_COUNT].
   */
  double expected[VALUE_COUNT];
};

/**
 * The operations with a number.
 */
static const struct scalar_case scalar_cases[] = {
  {"vector_create_scaled()", vector_create_scaled, {4.0, 3.0}, {18.0, 13.5}},
  {"vector_create_scaled() of zeros", vector_create_scaled, {0.0, 0.0}, {0.0, 0.0}},
};

/**
 * Check the operations with a number that return a new vector.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_scalar_results(void) {
  size_t failure_count = 0;
  for (size_t i = 0; i < sizeof(scalar_cases) / sizeof(scalar_cases[0]); i++) {
    struct scalar_case test = scalar_cases[i];
    const struct vector vector = {.items = test.values, .count = VALUE_COUNT};
    struct vector *result = test.operation(&vector, 4.5);
    failure_count += check_vector_values(test.name, result, test.expected, VALUE_COUNT);
    vector_destroy(&result);
  }
  return failure_count;
}

/**
 * An operation of the number 4.5 with the vector [4, 3], which writes into a vector of the
 * caller.
 */
struct scalar_destination_case {

  /**
   * The name of the function.
   *
   * @var const char *name.
   */
  const char *name;

  /**
   * The operation.
   *
   * @var enum matrix_status (*operation)(const struct vector *, double, struct vector *).
   */
  enum matrix_status (*operation)(const struct vector *, double, struct vector *);

  /**
   * The values of the result.
   *
   * @var double expected[VALUE_COUNT].
   */
  double expected[VALUE_COUNT];
};

/**
 * The operations with a number that write into a vector of the caller.
 */
static const struct scalar_destination_case scalar_destination_cases[] = {
  {"vector_scale_into()", vector_scale_into, {18.0, 13.5}},
};

/**
 * Check these operations, first into another vector and then into the operand.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_scalar_destinations(void) {
  static const char *const places[] = {"a vector of its own", "its operand"};
  size_t failure_count = 0;
  for (size_t i = 0; i < sizeof(scalar_destination_cases) / sizeof(scalar_destination_cases[0]); i++) {
    const struct scalar_destination_case *test = &scalar_destination_cases[i];
    double values[][VALUE_COUNT] = {{EARLIER_VALUE, EARLIER_VALUE}, {4.0, 3.0}};
    const struct vector operand = make_vector(values[1], VALUE_COUNT);
    for (size_t k = 0; k < 2; k++) {
      struct vector dest = make_vector(values[k], VALUE_COUNT);
      enum matrix_status result = test->operation(&operand, 4.5, &dest);
      char name[NAME_SIZE];
      (void)snprintf(name, sizeof(name), "%s into %s", test->name, places[k]); // The room is enough for each name.
      failure_count += unit_test_report(name, "returns MATRIX_OK", result == MATRIX_OK);
      failure_count += check_vector_values(name, &dest, test->expected, VALUE_COUNT);
    }
  }
  return failure_count;
}

/**
 * Calculate a dot product: 4 * 1 + 3 * 5.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_dot_product(void) {
  double a_values[] = {4.0, 3.0};
  double b_values[] = {1.0, 5.0};
  const struct vector a = {.items = a_values, .count = VALUE_COUNT};
  const struct vector b = {.items = b_values, .count = VALUE_COUNT};
  double product = EARLIER_VALUE;
  enum matrix_status result = vector_dot_product(&a, &b, &product);
  size_t failure_count = unit_test_report("vector_dot_product()", "returns MATRIX_OK", result == MATRIX_OK);
  failure_count += unit_test_value("vector_dot_product()", product, 19.0);
  return failure_count;
}

/**
 * Write a dot product into the place of a value that it needs: 4 * 1 + 3 * 5.
 *
 * @param size_t place
 *   Which of the four values gives its place: the first vector has 0 and 1, and the second one 2
 *   and 3.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_dot_product_place(size_t place) {
  double values[] = {4.0, 3.0, 1.0, 5.0};
  double expected[] = {4.0, 3.0, 1.0, 5.0};
  const struct vector a = make_vector(values, VALUE_COUNT);
  const struct vector b = make_vector(&values[VALUE_COUNT], VALUE_COUNT);
  enum matrix_status result = vector_dot_product(&a, &b, &values[place]);
  expected[place] = 19.0;
  char name[NAME_SIZE];
  (void)snprintf(name, sizeof(name), "vector_dot_product() into the place of value %zu", place); // The room is enough for each name.
  size_t failure_count = unit_test_report(name, "returns MATRIX_OK", result == MATRIX_OK);
  failure_count += unit_test_array(name, values, expected, sizeof(values) / sizeof(values[0]));
  return failure_count;
}

/**
 * Calculate dot products that depend on the order of the additions, because 1e16 + 1 is
 * rounded to 1e16. From the last product to the first, they would be 0 and 1.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_order_of_additions(void) {
  double one_last[] = {1e16, -1e16, 1.0};
  double one_first[] = {1.0, 1e16, -1e16};
  double ones[] = {1.0, 1.0, 1.0};
  const struct vector a = make_vector(one_last, 3);
  const struct vector b = make_vector(one_first, 3);
  const struct vector factors = make_vector(ones, 3);
  double products[] = {EARLIER_VALUE, EARLIER_VALUE};
  const double expected[] = {1.0, 0.0};
  enum matrix_status a_result = vector_dot_product(&a, &factors, &products[0]);
  enum matrix_status b_result = vector_dot_product(&b, &factors, &products[1]);
  size_t failure_count = unit_test_report("vector_dot_product() of 3 values", "returns MATRIX_OK", a_result == MATRIX_OK && b_result == MATRIX_OK);
  failure_count += unit_test_array("the sums of vector_dot_product() from the first product to the last", products, expected, 2);
  return failure_count;
}

/** {@inheritdoc} */
size_t run_vector_operation_unit_tests(void) {
  size_t failure_count = check_results();
  failure_count += check_destinations();
  failure_count += check_scalar_results();
  failure_count += check_scalar_destinations();
  failure_count += check_dot_product();
  for (size_t place = 0; place < 2 * VALUE_COUNT; place++) {
    failure_count += check_dot_product_place(place);
  }
  failure_count += check_order_of_additions();
  return failure_count;
}
