#include <stdio.h>
#include <stdlib.h>
#include <test.h>
#include "../include/matrixmath.h"
#include "operation_refusal_unit_tests.h"
#include "unit_test_checks.h"

/**
 * The value that every item of the objects holds. A refused call must leave it.
 */
#define REFUSAL_VALUE 5.0

/**
 * The objects that the checks call the operations with.
 */
struct refusal_objects {

  /**
   * A matrix of 2 rows and 3 columns.
   *
   * @var struct matrix *wide.
   */
  struct matrix *wide;

  /**
   * A matrix of 3 rows and 3 columns: only its rows differ from the wide one's.
   *
   * @var struct matrix *square.
   */
  struct matrix *square;

  /**
   * A matrix of 2 rows and 2 columns: only its columns differ from the wide
   * one's.
   *
   * @var struct matrix *narrow.
   */
  struct matrix *narrow;

  /**
   * A vector of 3 items.
   *
   * @var struct vector *three.
   */
  struct vector *three;

  /**
   * A vector of 2 items.
   *
   * @var struct vector *two.
   */
  struct vector *two;
};

/**
 * Create the objects, each filled with REFUSAL_VALUE.
 *
 * @param struct refusal_objects *objects
 *   The structure to set.
 *
 * @return int
 *   0 when all of them are there, otherwise 1.
 */
static int refusal_objects_create(struct refusal_objects *objects) {
  objects->wide = matrix_create(2, 3);
  objects->square = matrix_create(3, 3);
  objects->narrow = matrix_create(2, 2);
  objects->three = vector_create(3);
  objects->two = vector_create(2);
  // A fill fails only for a missing object.
  int status = 0;
  status |= matrix_fill(objects->wide, REFUSAL_VALUE);
  status |= matrix_fill(objects->square, REFUSAL_VALUE);
  status |= matrix_fill(objects->narrow, REFUSAL_VALUE);
  status |= vector_fill(objects->three, REFUSAL_VALUE);
  status |= vector_fill(objects->two, REFUSAL_VALUE);
  return status;
}

/**
 * Free the objects.
 *
 * @param struct refusal_objects *objects
 *   The objects; those that are missing are left out.
 */
static void refusal_objects_destroy(struct refusal_objects *objects) {
  matrix_destroy(objects->wide);
  matrix_destroy(objects->square);
  matrix_destroy(objects->narrow);
  vector_destroy(objects->three);
  vector_destroy(objects->two);
}

/**
 * Count the values that aren't REFUSAL_VALUE any more.
 *
 * @param const double *items
 *   The values.
 * @param int count
 *   How many there are.
 *
 * @return int
 *   The number of changed values.
 */
static int count_changed_items(const double *items, int count) {
  int changed_count = 0;
  for (int i = 0; i < count; i++) {
    if (items[i] != REFUSAL_VALUE) {
      changed_count++;
    }
  }
  return changed_count;
}

/**
 * Check that the refused calls wrote into none of the objects.
 *
 * @param struct refusal_objects *objects
 *   The objects.
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int check_objects_unchanged(struct refusal_objects *objects) {
  int changed_count = 0;
  changed_count += count_changed_items(objects->wide->items, 6);
  changed_count += count_changed_items(objects->square->items, 9);
  changed_count += count_changed_items(objects->narrow->items, 4);
  changed_count += count_changed_items(objects->three->items, 3);
  changed_count += count_changed_items(objects->two->items, 2);
  return unit_test_value("the number of values that the refused calls changed", changed_count, 0, 0.0);
}

/**
 * Check the operations that return a new matrix or vector from a matrix.
 *
 * @param struct refusal_objects *objects
 *   The objects.
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int check_matrix_results(struct refusal_objects *objects) {
  struct matrix *(*const operations[])(const struct matrix *, const struct matrix *) = {matrix_add, matrix_sub};
  const char *names[] = {"matrix_add() of two shapes", "matrix_sub() of two shapes"};
  struct matrix *others[] = {objects->square, objects->narrow};
  int exit_status = EXIT_SUCCESS;
  // A sum and a difference need the same rows and the same columns.
  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 2; j++) {
      struct matrix *result = operations[i](objects->wide, others[j]);
      int check_status = unit_test_report(names[i], result == NULL, "gives NULL");
      exit_status = unit_test_keep_status(exit_status, check_status);
      matrix_destroy(result);
    }
  }
  // A product needs as many columns on the left as rows on the right.
  struct matrix *product = matrix_mul(objects->wide, objects->wide);
  int product_status = unit_test_report("matrix_mul() of 2x3 and 2x3", product == NULL, "gives NULL");
  exit_status = unit_test_keep_status(exit_status, product_status);
  matrix_destroy(product);
  struct vector *vector_product = matrix_mul_vector(objects->wide, objects->two);
  product_status = unit_test_report("matrix_mul_vector() of 2x3 and 2 items", vector_product == NULL, "gives NULL");
  exit_status = unit_test_keep_status(exit_status, product_status);
  vector_destroy(vector_product);
  return exit_status;
}

/**
 * Check the operations that write into a matrix of the caller.
 *
 * @param struct refusal_objects *objects
 *   The objects.
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int check_matrix_destinations(struct refusal_objects *objects) {
  int (*const operations[])(const struct matrix *, const struct matrix *, struct matrix *) = {matrix_add_dest, matrix_sub_dest};
  const char *operand_names[] = {"matrix_add_dest() of two shapes", "matrix_sub_dest() of two shapes"};
  const char *destination_names[] = {"matrix_add_dest() into another shape", "matrix_sub_dest() into another shape"};
  struct matrix *others[] = {objects->square, objects->narrow};
  int exit_status = EXIT_SUCCESS;
  for (int j = 0; j < 2; j++) {
    // Once the second matrix has another shape, and once the destination.
    for (int i = 0; i < 2; i++) {
      int status = operations[i](objects->wide, others[j], objects->wide);
      int check_status = unit_test_value(operand_names[i], status, 1, 0.0);
      exit_status = unit_test_keep_status(exit_status, check_status);
      status = operations[i](objects->wide, objects->wide, others[j]);
      check_status = unit_test_value(destination_names[i], status, 1, 0.0);
      exit_status = unit_test_keep_status(exit_status, check_status);
    }
    int status = matrix_scalar_mul_dest(2.0, objects->wide, others[j]);
    int check_status = unit_test_value("matrix_scalar_mul_dest() into another shape", status, 1, 0.0);
    exit_status = unit_test_keep_status(exit_status, check_status);
    status = matrix_copy(objects->wide, others[j]);
    check_status = unit_test_value("matrix_copy() into another shape", status, 1, 0.0);
    exit_status = unit_test_keep_status(exit_status, check_status);
  }
  return exit_status;
}

/**
 * Check the two functions that take the values of a matrix from an array.
 *
 * @param struct refusal_objects *objects
 *   The objects.
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int check_matrix_arrays(struct refusal_objects *objects) {
  double values[9] = {0};
  // The wide matrix has 2 rows and 3 columns, and none of these shapes is it.
  const int rows[] = {0, 2, 3, 2};
  const int columns[] = {3, 0, 3, 2};
  int exit_status = EXIT_SUCCESS;
  for (int i = 0; i < 4; i++) {
    int status = matrix_fill_from_array(objects->wide, values, rows[i], columns[i]);
    int check_status = unit_test_value("matrix_fill_from_array() with another shape", status, 1, 0.0);
    exit_status = unit_test_keep_status(exit_status, check_status);
  }
  // A new matrix needs an array, and at least one row and one column.
  double *arrays[] = {NULL, values, values};
  const int new_rows[] = {2, 0, 2};
  const int new_columns[] = {3, 3, 0};
  const char *names[] = {"matrix_from_array() without an array", "matrix_from_array() without rows", "matrix_from_array() without columns"};
  for (int i = 0; i < 3; i++) {
    struct matrix *result = matrix_from_array(arrays[i], new_rows[i], new_columns[i]);
    int check_status = unit_test_report(names[i], result == NULL, "gives NULL");
    exit_status = unit_test_keep_status(exit_status, check_status);
    matrix_destroy(result);
  }
  return exit_status;
}

/**
 * Check the operations that return a new vector.
 *
 * @param struct refusal_objects *objects
 *   The objects.
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int check_vector_results(struct refusal_objects *objects) {
  struct vector *three = objects->three;
  struct vector *(*const operations[])(const struct vector *, const struct vector *) = {vector_add, vector_sub, vector_hadamard_product, vector_concatenate, vector_concatenate};
  const char *names[] = {"vector_add() of 3 and 2 items", "vector_sub() of 3 and 2 items", "vector_hadamard_product() of 3 and 2 items", "vector_concatenate() without the first vector", "vector_concatenate() without the second vector"};
  struct vector *first[] = {three, three, three, NULL, three};
  struct vector *second[] = {objects->two, objects->two, objects->two, three, NULL};
  int exit_status = EXIT_SUCCESS;
  for (int i = 0; i < 5; i++) {
    struct vector *result = operations[i](first[i], second[i]);
    int check_status = unit_test_report(names[i], result == NULL, "gives NULL");
    exit_status = unit_test_keep_status(exit_status, check_status);
    vector_destroy(result);
  }
  // There is no copy of a missing vector.
  struct vector *copy = vector_clone(NULL);
  int copy_status = unit_test_report("vector_clone() of a missing vector", copy == NULL, "gives NULL");
  exit_status = unit_test_keep_status(exit_status, copy_status);
  vector_destroy(copy);
  return exit_status;
}

/**
 * Check the operations that write into a vector or a number of the caller.
 *
 * @param struct refusal_objects *objects
 *   The objects.
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int check_vector_destinations(struct refusal_objects *objects) {
  struct vector *three = objects->three;
  struct vector *two = objects->two;
  int (*const operations[])(const struct vector *, const struct vector *, struct vector *) = {vector_add_dest, vector_sub_dest};
  const char *names[] = {"vector_add_dest() with a vector that is missing or has 2 items", "vector_sub_dest() with a vector that is missing or has 2 items"};
  // In each row one vector doesn't fit to the others.
  struct vector *vectors[][3] = {{NULL, three, three}, {three, NULL, three}, {three, three, NULL}, {three, two, three}, {three, three, two}};
  int exit_status = EXIT_SUCCESS;
  for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 5; j++) {
      int status = operations[i](vectors[j][0], vectors[j][1], vectors[j][2]);
      int check_status = unit_test_value(names[i], status, 1, 0.0);
      exit_status = unit_test_keep_status(exit_status, check_status);
    }
  }
  int scale_status = vector_scalar_mul_dest(2.0, three, two);
  int check_status = unit_test_value("vector_scalar_mul_dest() of 3 items into 2", scale_status, 1, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  // A refused product leaves the number as it was.
  double product = REFUSAL_VALUE;
  int product_status = vector_dot_product(three, two, &product);
  check_status = unit_test_value("vector_dot_product() of 3 and 2 items", product_status, 1, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  check_status = unit_test_value("the number after the refused product", product, REFUSAL_VALUE, UNIT_TEST_VALUE_TOLERANCE);
  return unit_test_keep_status(exit_status, check_status);
}

/**
 * Double a value; the callback for vector_walk().
 *
 * @param double value
 *   The value.
 *
 * @return double
 *   Twice the value.
 */
static double double_value(double value) {
  return 2.0 * value;
}

/**
 * Check vector_walk() and vector_copy() with a missing argument.
 *
 * @param struct refusal_objects *objects
 *   The objects.
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int check_vector_missing_arguments(struct refusal_objects *objects) {
  int exit_status = EXIT_SUCCESS;
  int status = vector_walk(NULL, double_value);
  int check_status = unit_test_value("vector_walk() without a vector", status, 1, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  status = vector_walk(objects->three, NULL);
  check_status = unit_test_value("vector_walk() without a callback", status, 1, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  status = vector_copy(NULL, objects->three);
  check_status = unit_test_value("vector_copy() without a source", status, 1, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  status = vector_copy(objects->three, NULL);
  check_status = unit_test_value("vector_copy() without a destination", status, 1, 0.0);
  return unit_test_keep_status(exit_status, check_status);
}

/**
 * Check vector_set() and vector_get() with a missing vector, and with the
 * positions right before the first item and right after the last one.
 *
 * @param struct refusal_objects *objects
 *   The objects.
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int check_vector_positions(struct refusal_objects *objects) {
  struct vector *vectors[] = {NULL, objects->three, objects->three};
  const int positions[] = {0, -1, 3};
  int exit_status = EXIT_SUCCESS;
  for (int i = 0; i < 3; i++) {
    const double *item = vector_set(vectors[i], positions[i], 1.0);
    int check_status = unit_test_report("vector_set() outside of a vector", item == NULL, "gives NULL");
    exit_status = unit_test_keep_status(exit_status, check_status);
    item = vector_get(vectors[i], positions[i]);
    check_status = unit_test_report("vector_get() outside of a vector", item == NULL, "gives NULL");
    exit_status = unit_test_keep_status(exit_status, check_status);
  }
  return exit_status;
}

/**
 * Check that vector_destroy_multiple() leaves a list alone when it is missing or
 * its size is 0.
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int check_vector_lists(void) {
  struct vector **list = vector_create_multiple(1);
  int exit_status = unit_test_report("vector_create_multiple(1)", list != NULL, "gives a result");
  if (list == NULL) {
    return exit_status;
  }
  list[0] = vector_create(1);
  vector_destroy_multiple(NULL, 1);
  vector_destroy_multiple(list, 0);
  // The list and its vector can still be used: a freed one stops the checks of
  // the memory here.
  const double *item = vector_set(list[0], 0, 1.0);
  int check_status = unit_test_report("vector_set() after vector_destroy_multiple() of size 0", item != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, check_status);
  vector_destroy_multiple(list, 1);
  return exit_status;
}

/** {@inheritdoc} */
int operation_refusal_tests(void) {
  printf("------------ What the operations refuse. ------------\n");
  int (*const checks[])(struct refusal_objects *) = {check_matrix_results, check_matrix_destinations, check_matrix_arrays, check_vector_results, check_vector_destinations, check_vector_missing_arguments, check_vector_positions, check_objects_unchanged};
  const size_t check_count = sizeof(checks) / sizeof(checks[0]);
  struct refusal_objects objects;
  if (refusal_objects_create(&objects) != 0) {
    printf("[Failed] The objects for the refused calls could not be created.\n");
    refusal_objects_destroy(&objects);
    return EXIT_FAILURE;
  }
  // The last check looks at what the calls before it left in the objects.
  int exit_status = EXIT_SUCCESS;
  for (size_t i = 0; i < check_count; i++) {
    int check_status = checks[i](&objects);
    exit_status = unit_test_keep_status(exit_status, check_status);
  }
  refusal_objects_destroy(&objects);
  int list_status = check_vector_lists();
  return unit_test_keep_status(exit_status, list_status);
}
