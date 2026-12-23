#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "unit_test_checks.h"

/**
 * The tolerance of every value check: 1e-9 sits above double's rounding for
 * the test magnitudes (values up to about 3000 have a spacing near 4.5e-13)
 * and is still tight; every known answer in the tests is exactly representable.
 */
#define UNIT_TEST_VALUE_TOLERANCE 0.000000001

/** {@inheritdoc} */
int unit_test_keep_status(int exit_status, int check_status) {
  if (check_status == EXIT_FAILURE) {
    return EXIT_FAILURE;
  }
  return exit_status;
}

/** {@inheritdoc} */
int unit_test_check_not_null(const void *result, const char *result_name) {
  if (result == NULL) {
    printf("[Failed] %s failed: expected a pointer, got NULL.\n", result_name);
    return EXIT_FAILURE;
  }
  printf("[Passed] %s is not NULL.\n", result_name);
  return EXIT_SUCCESS;
}

/** {@inheritdoc} */
int unit_test_check_null(const void *result, const char *result_name) {
  if (result != NULL) {
    printf("[Failed] %s failed: expected NULL, got a pointer.\n", result_name);
    return EXIT_FAILURE;
  }
  printf("[Passed] %s is NULL.\n", result_name);
  return EXIT_SUCCESS;
}

/** {@inheritdoc} */
int unit_test_check_int(int actual, int expected, const char *check_name) {
  if (actual != expected) {
    printf("[Failed] %s failed: expected %d, got %d.\n", check_name, expected, actual);
    return EXIT_FAILURE;
  }
  printf("[Passed] %s is %d.\n", check_name, actual);
  return EXIT_SUCCESS;
}

/** {@inheritdoc} */
int unit_test_check_double(double actual, double expected, const char *check_name) {
  // Use a small tolerance for floating-point comparison; fabs keeps the
  // difference a double.
  double value_difference = actual - expected;
  double difference = fabs(value_difference);
  if (isnan(difference) || difference >= UNIT_TEST_VALUE_TOLERANCE) {
    printf("[Failed] %s failed: expected %.11f, got %.11f.\n", check_name, expected, actual);
    return EXIT_FAILURE;
  }
  printf("[Passed] %s is %.11f.\n", check_name, actual);
  return EXIT_SUCCESS;
}

/** {@inheritdoc} */
int unit_test_check_vector_item(struct vector *object, int index, double expected, const char *object_name) {
  // Read the item; a missing item fails the check.
  double *item_value = vector_get(object, index);
  if (item_value == NULL) {
    printf("[Failed] %s item %d failed: expected %.11f, got no item.\n", object_name, index, expected);
    return EXIT_FAILURE;
  }
  // Compare the item within the tolerance; fabs keeps the difference a double.
  double actual_value = *item_value;
  double value_difference = actual_value - expected;
  double difference = fabs(value_difference);
  if (isnan(difference) || difference >= UNIT_TEST_VALUE_TOLERANCE) {
    printf("[Failed] %s item %d failed: expected %.11f, got %.11f.\n", object_name, index, expected, actual_value);
    return EXIT_FAILURE;
  }
  printf("[Passed] %s item %d is %.11f.\n", object_name, index, actual_value);
  return EXIT_SUCCESS;
}

/** {@inheritdoc} */
int unit_test_check_matrix_item(struct matrix *object, int j, int k, double expected, const char *object_name) {
  // Read the item; a missing item fails the check.
  double *item_value = matrix_get(object, j, k);
  if (item_value == NULL) {
    printf("[Failed] %s item (%d, %d) failed: expected %.11f, got no item.\n", object_name, j, k, expected);
    return EXIT_FAILURE;
  }
  // Compare the item within the tolerance; fabs keeps the difference a double.
  double actual_value = *item_value;
  double value_difference = actual_value - expected;
  double difference = fabs(value_difference);
  if (isnan(difference) || difference >= UNIT_TEST_VALUE_TOLERANCE) {
    printf("[Failed] %s item (%d, %d) failed: expected %.11f, got %.11f.\n", object_name, j, k, expected, actual_value);
    return EXIT_FAILURE;
  }
  printf("[Passed] %s item (%d, %d) is %.11f.\n", object_name, j, k, actual_value);
  return EXIT_SUCCESS;
}

/** {@inheritdoc} */
int unit_test_set_vector_items(struct vector *object, const double *values, int count) {
  for (int i = 0; i < count; i++) {
    const double *stored_value = vector_set(object, i, values[i]);
    if (stored_value == NULL || *stored_value != values[i]) {
      printf("[Failed] vector_set() did not store %f at position %d.\n", values[i], i);
      return EXIT_FAILURE;
    }
  }
  return EXIT_SUCCESS;
}
