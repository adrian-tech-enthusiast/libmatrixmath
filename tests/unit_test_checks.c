#include <stdio.h>
#include <stdlib.h>
#include <test.h>
#include "unit_test_checks.h"

/**
 * The room for a check's name: the name of an operation and the place of an item.
 */
#define NAME_SIZE 200

/** {@inheritdoc} */
int unit_test_keep_status(int exit_status, int check_status) {
  if (check_status == EXIT_FAILURE) {
    return EXIT_FAILURE;
  }
  return exit_status;
}

/** {@inheritdoc} */
int unit_test_check_vector_item(struct vector *object, int index, double expected, const char *object_name) {
  // Read the item; a missing item fails the check.
  double *item_value = vector_get(object, index);
  if (item_value == NULL) {
    printf("[Failed] %s item %d failed: expected %.11f, got no item.\n", object_name, index, expected);
    return EXIT_FAILURE;
  }
  char name[NAME_SIZE];
  (void)snprintf(name, sizeof(name), "%s item %d", object_name, index);  // A name that is cut still names the operation.
  return unit_test_value(name, *item_value, expected, UNIT_TEST_VALUE_TOLERANCE);
}

/** {@inheritdoc} */
int unit_test_check_matrix_item(struct matrix *object, int j, int k, double expected, const char *object_name) {
  // Read the item; a missing item fails the check.
  double *item_value = matrix_get(object, j, k);
  if (item_value == NULL) {
    printf("[Failed] %s item (%d, %d) failed: expected %.11f, got no item.\n", object_name, j, k, expected);
    return EXIT_FAILURE;
  }
  char name[NAME_SIZE];
  (void)snprintf(name, sizeof(name), "%s item (%d, %d)", object_name, j, k);  // A name that is cut still names the operation.
  return unit_test_value(name, *item_value, expected, UNIT_TEST_VALUE_TOLERANCE);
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
