/**
 * @file vector_operation_unit_tests.c
 * @brief The tests of what is calculated with vectors.
 */

#include <stdio.h>
#include <stdlib.h>
#include <test.h>
#include "../include/matrixmath.h"
#include "unit_test_checks.h"
#include "vector_operation_unit_tests.h"

/**
 * The number of values in every vector here.
 */
#define VALUE_COUNT 2

/**
 * The room for the name of a check.
 */
#define NAME_SIZE 100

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
   * @var struct vector *(*operation)(const struct vector *, const struct vector *).
   */
  struct vector *(*operation)(const struct vector *, const struct vector *);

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
  {"vector_add()", vector_add, {4.0, 3.0}, {1.0, 2.0}, {5.0, 5.0}},
  {"vector_add() of zeros", vector_add, {0.0, 0.0}, {0.0, 0.0}, {0.0, 0.0}},
  {"vector_sub()", vector_sub, {4.0, 3.0}, {1.0, 2.0}, {3.0, 1.0}},
  {"vector_sub() of zeros", vector_sub, {0.0, 0.0}, {0.0, 0.0}, {0.0, 0.0}},
  {"vector_hadamard_product()", vector_hadamard_product, {4.0, 3.0}, {1.0, 2.0}, {4.0, 6.0}},
  {"vector_hadamard_product() of zeros", vector_hadamard_product, {0.0, 0.0}, {0.0, 0.0}, {0.0, 0.0}},
};

/**
 * Check the operations that return a new vector.
 *
 * @return int
 *   EXIT_SUCCESS or EXIT_FAILURE.
 */
static int check_results(void) {
  int status = EXIT_SUCCESS;
  for (size_t i = 0; i < sizeof(result_cases) / sizeof(result_cases[0]); i++) {
    struct result_case test = result_cases[i];
    const struct vector a = {.items = test.a, .count = VALUE_COUNT};
    const struct vector b = {.items = test.b, .count = VALUE_COUNT};
    struct vector *result = test.operation(&a, &b);
    int case_status = unit_test_vector(test.name, result, test.expected, VALUE_COUNT);
    status = unit_test_both(status, case_status);
    vector_destroy(result);
  }
  return status;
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
   * @var int (*operation)(const struct vector *, const struct vector *, struct vector *).
   */
  int (*operation)(const struct vector *, const struct vector *, struct vector *);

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
  {"vector_add_dest()", vector_add_dest, {5.0, 5.0}},
  {"vector_sub_dest()", vector_sub_dest, {3.0, 1.0}},
};

/**
 * Check one operation with three destinations: a vector of its own, the first
 * operand and the second one.
 *
 * @param const struct destination_case *test
 *   The operation.
 *
 * @return int
 *   EXIT_SUCCESS or EXIT_FAILURE.
 */
static int check_three_destinations(const struct destination_case *test) {
  static const char *const places[] = {"a vector of its own", "the first operand", "the second operand"};
  int status = EXIT_SUCCESS;
  for (int i = 0; i < 3; i++) {
    double values[][VALUE_COUNT] = {{UNIT_TEST_EARLIER_VALUE, UNIT_TEST_EARLIER_VALUE}, {4.0, 3.0}, {1.0, 2.0}};
    const struct vector a = {.items = values[1], .count = VALUE_COUNT};
    const struct vector b = {.items = values[2], .count = VALUE_COUNT};
    struct vector dest = {.items = values[i], .count = VALUE_COUNT};
    int result = test->operation(&a, &b, &dest);
    char name[NAME_SIZE];
    (void)snprintf(name, sizeof(name), "%s into %s", test->name, places[i]);  // A name that is cut still names the function.
    int call_status = unit_test_report(name, result == 0, "returns 0");
    int value_status = unit_test_vector(name, &dest, test->expected, VALUE_COUNT);
    int case_status = unit_test_both(call_status, value_status);
    status = unit_test_both(status, case_status);
  }
  return status;
}

/**
 * Check the operations that write into a vector of the caller.
 *
 * @return int
 *   EXIT_SUCCESS or EXIT_FAILURE.
 */
static int check_destinations(void) {
  int status = EXIT_SUCCESS;
  for (size_t i = 0; i < sizeof(destination_cases) / sizeof(destination_cases[0]); i++) {
    int case_status = check_three_destinations(&destination_cases[i]);
    status = unit_test_both(status, case_status);
  }
  return status;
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
   * @var struct vector *(*operation)(double, const struct vector *).
   */
  struct vector *(*operation)(double, const struct vector *);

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
  {"vector_scalar_mul()", vector_scalar_mul, {4.0, 3.0}, {18.0, 13.5}},
  {"vector_scalar_mul() of zeros", vector_scalar_mul, {0.0, 0.0}, {0.0, 0.0}},
  {"vector_scalar_sub()", vector_scalar_sub, {4.0, 3.0}, {0.5, 1.5}},
  {"vector_scalar_sub() of zeros", vector_scalar_sub, {0.0, 0.0}, {4.5, 4.5}},
};

/**
 * Check the operations with a number that return a new vector.
 *
 * @return int
 *   EXIT_SUCCESS or EXIT_FAILURE.
 */
static int check_scalar_results(void) {
  int status = EXIT_SUCCESS;
  for (size_t i = 0; i < sizeof(scalar_cases) / sizeof(scalar_cases[0]); i++) {
    struct scalar_case test = scalar_cases[i];
    const struct vector vector = {.items = test.values, .count = VALUE_COUNT};
    struct vector *result = test.operation(4.5, &vector);
    int case_status = unit_test_vector(test.name, result, test.expected, VALUE_COUNT);
    status = unit_test_both(status, case_status);
    vector_destroy(result);
  }
  return status;
}

/**
 * Multiply a vector by a number, first into another vector and then into itself.
 *
 * @return int
 *   EXIT_SUCCESS or EXIT_FAILURE.
 */
static int check_scalar_destinations(void) {
  double values[] = {4.0, 3.0};
  double products[] = {UNIT_TEST_EARLIER_VALUE, UNIT_TEST_EARLIER_VALUE};
  const double expected[] = {18.0, 13.5};
  struct vector vector = {.items = values, .count = VALUE_COUNT};
  struct vector dest = {.items = products, .count = VALUE_COUNT};
  int dest_result = vector_scalar_mul_dest(4.5, &vector, &dest);
  int own_result = vector_scalar_mul_dest(4.5, &vector, &vector);
  int call_status = unit_test_report("vector_scalar_mul_dest(), also into its operand,", dest_result == 0 && own_result == 0, "returns 0");
  int dest_status = unit_test_vector("vector_scalar_mul_dest() into a vector of its own", &dest, expected, VALUE_COUNT);
  int own_status = unit_test_vector("vector_scalar_mul_dest() into its operand", &vector, expected, VALUE_COUNT);
  int value_status = unit_test_both(dest_status, own_status);
  return unit_test_both(call_status, value_status);
}

/**
 * Calculate a dot product: 4 * 1 + 3 * 2.
 *
 * @return int
 *   EXIT_SUCCESS or EXIT_FAILURE.
 */
static int check_dot_product(void) {
  double a_values[] = {4.0, 3.0};
  double b_values[] = {1.0, 2.0};
  const struct vector a = {.items = a_values, .count = VALUE_COUNT};
  const struct vector b = {.items = b_values, .count = VALUE_COUNT};
  double product = UNIT_TEST_EARLIER_VALUE;
  int result = vector_dot_product(&a, &b, &product);
  int call_status = unit_test_report("vector_dot_product()", result == 0, "returns 0");
  int value_status = unit_test_value("vector_dot_product()", product, 10.0, 0.0);
  return unit_test_both(call_status, value_status);
}

/** {@inheritdoc} */
int run_vector_operation_unit_tests(void) {
  static const unit_test_check checks[] = {
    check_results,
    check_destinations,
    check_scalar_results,
    check_scalar_destinations,
    check_dot_product,
  };
  return unit_test_run_checks(checks, sizeof(checks) / sizeof(checks[0]));
}
