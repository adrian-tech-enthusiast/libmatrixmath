#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "unit_test_checks.h"

// The tolerance of every value check: the family's long double test
// callbacks (unit_test_callbackl in libactivation and libloss) compare
// within 0.0000000000001.
#define UNIT_TEST_VALUE_TOLERANCE 0.0000000000001L

/**
 * {@inheritdoc}
 */
int unit_test_keep_status(int exit_status, int check_status) {
  if (check_status == EXIT_FAILURE) {
    return EXIT_FAILURE;
  }
  return exit_status;
}

/**
 * {@inheritdoc}
 */
int unit_test_check_not_null(const void *result, const char *result_name) {
  if (result == NULL) {
    printf("[Failed] %s failed: expected a pointer, got NULL.\n", result_name);
    return EXIT_FAILURE;
  }
  printf("[Passed] %s is not NULL.\n", result_name);
  return EXIT_SUCCESS;
}

/**
 * {@inheritdoc}
 */
int unit_test_check_int(int actual, int expected, const char *check_name) {
  if (actual != expected) {
    printf("[Failed] %s failed: expected %d, got %d.\n", check_name, expected, actual);
    return EXIT_FAILURE;
  }
  printf("[Passed] %s is %d.\n", check_name, actual);
  return EXIT_SUCCESS;
}

/**
 * {@inheritdoc}
 */
int unit_test_check_long_double(long double actual, long double expected, const char *check_name) {
  // Use a small tolerance for floating-point comparison; fabsl keeps the
  // difference a long double, as fabs would truncate it to a double.
  long double value_difference = actual - expected;
  long double difference = fabsl(value_difference);
  if (isnan(difference) || difference >= UNIT_TEST_VALUE_TOLERANCE) {
    printf("[Failed] %s failed: expected %.11Lf, got %.11Lf.\n", check_name, expected, actual);
    return EXIT_FAILURE;
  }
  printf("[Passed] %s is %.11Lf.\n", check_name, actual);
  return EXIT_SUCCESS;
}

/**
 * {@inheritdoc}
 */
int unit_test_check_vector_item(struct vector *object, int index, long double expected, const char *object_name) {
  // Read the item; a missing item fails the check.
  long double *item_value = vector_getl(object, index);
  if (item_value == NULL) {
    printf("[Failed] %s item %d failed: expected %.11Lf, got no item.\n", object_name, index, expected);
    return EXIT_FAILURE;
  }
  // Compare the item within the tolerance; fabsl keeps the difference a
  // long double, as fabs would truncate it to a double.
  long double actual_value = *item_value;
  long double value_difference = actual_value - expected;
  long double difference = fabsl(value_difference);
  if (isnan(difference) || difference >= UNIT_TEST_VALUE_TOLERANCE) {
    printf("[Failed] %s item %d failed: expected %.11Lf, got %.11Lf.\n", object_name, index, expected, actual_value);
    return EXIT_FAILURE;
  }
  printf("[Passed] %s item %d is %.11Lf.\n", object_name, index, actual_value);
  return EXIT_SUCCESS;
}

/**
 * {@inheritdoc}
 */
int unit_test_check_vector_item_in_range(struct vector *object, int index, long double min, long double max, const char *object_name) {
  // Read the item; a missing item fails the check.
  long double *item_value = vector_getl(object, index);
  if (item_value == NULL) {
    printf("[Failed] %s item %d failed: expected a value inside [%.11Lf, %.11Lf], got no item.\n", object_name, index, min, max);
    return EXIT_FAILURE;
  }
  long double actual_value = *item_value;
  if (isnan(actual_value) || actual_value < min || actual_value > max) {
    printf("[Failed] %s item %d failed: expected a value inside [%.11Lf, %.11Lf], got %.11Lf.\n", object_name, index, min, max, actual_value);
    return EXIT_FAILURE;
  }
  printf("[Passed] %s item %d is %.11Lf, inside [%.11Lf, %.11Lf].\n", object_name, index, actual_value, min, max);
  return EXIT_SUCCESS;
}

/**
 * {@inheritdoc}
 */
int unit_test_check_matrix_item(struct matrix *object, int j, int k, long double expected, const char *object_name) {
  // Read the item; a missing item fails the check.
  long double *item_value = matrix_getl(object, j, k);
  if (item_value == NULL) {
    printf("[Failed] %s item (%d, %d) failed: expected %.11Lf, got no item.\n", object_name, j, k, expected);
    return EXIT_FAILURE;
  }
  // Compare the item within the tolerance; fabsl keeps the difference a
  // long double, as fabs would truncate it to a double.
  long double actual_value = *item_value;
  long double value_difference = actual_value - expected;
  long double difference = fabsl(value_difference);
  if (isnan(difference) || difference >= UNIT_TEST_VALUE_TOLERANCE) {
    printf("[Failed] %s item (%d, %d) failed: expected %.11Lf, got %.11Lf.\n", object_name, j, k, expected, actual_value);
    return EXIT_FAILURE;
  }
  printf("[Passed] %s item (%d, %d) is %.11Lf.\n", object_name, j, k, actual_value);
  return EXIT_SUCCESS;
}

/**
 * {@inheritdoc}
 */
int unit_test_check_matrix_item_in_range(struct matrix *object, int j, int k, long double min, long double max, const char *object_name) {
  // Read the item; a missing item fails the check.
  long double *item_value = matrix_getl(object, j, k);
  if (item_value == NULL) {
    printf("[Failed] %s item (%d, %d) failed: expected a value inside [%.11Lf, %.11Lf], got no item.\n", object_name, j, k, min, max);
    return EXIT_FAILURE;
  }
  long double actual_value = *item_value;
  if (isnan(actual_value) || actual_value < min || actual_value > max) {
    printf("[Failed] %s item (%d, %d) failed: expected a value inside [%.11Lf, %.11Lf], got %.11Lf.\n", object_name, j, k, min, max, actual_value);
    return EXIT_FAILURE;
  }
  printf("[Passed] %s item (%d, %d) is %.11Lf, inside [%.11Lf, %.11Lf].\n", object_name, j, k, actual_value, min, max);
  return EXIT_SUCCESS;
}
