#include <float.h>
#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <allocator.h>
#include <test.h>
#include "../include/matrixmath.h"
#include "stub_generator.h"
#include "unit_test_checks.h"
#include "vector_unit_tests.h"

/**
 * The range the random vectors are created with; with the stub generator the
 * random fills have the known answers the checks below expect.
 */
#define RANDOM_MIN 2.0
#define RANDOM_MAX 4.0

/**
 * The room for the name of a check of the limits of random values.
 */
#define LIMITS_LABEL_SIZE 160

/**
 * The file the vector_print capture test redirects standard output into.
 *
 * Standard C11's freopen can redirect standard output into a named file but
 * cannot save and restore the original standard output, so the capture test
 * runs last in the test program and removes the file after reading it; the
 * working directory is the repository root when .github/build.sh runs.
 */
#define VECTOR_PRINT_CAPTURE_FILE "vector_print_capture.txt"

/**
 * The text vector_print must write for the vector [4, 3]: "[" then every value
 * as %.13f separated by ", ", then "]"; a missing vector writes nothing, so
 * the same capture checks both.
 */
#define VECTOR_PRINT_EXPECTED_TEXT "[4.0000000000000, 3.0000000000000]"

/**
 * Cube callback function.
 *
 * @param double x
 *   The double value.
 *
 * @return double
 *   The value cubed.
 */
static double cube(double x) {
  return x * x * x;
}

/**
 * Check that the vector holds the expected values, one per position.
 *
 * @param struct vector *object
 *   The vector to read the items from.
 * @param const double *expected_values
 *   The expected value of each position, in order.
 * @param int expected_count
 *   The number of expected values.
 * @param const char *object_name
 *   The name of the checked vector, for the report.
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int vector_tests_check_items(struct vector *object, const double *expected_values, int expected_count, const char *object_name) {
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  for (int i = 0; i < expected_count; i++) {
    int item_status = unit_test_check_vector_item(object, i, expected_values[i], object_name);
    exit_status = unit_test_keep_status(exit_status, item_status);
  }
  // Return the exit status.
  return exit_status;
}

/**
 * Print the value at one position of a vector.
 *
 * @param struct vector *object
 *   The vector.
 * @param int index
 *   The position, counting from 0.
 *
 * @return int
 *   EXIT_SUCCESS when there is a value, otherwise EXIT_FAILURE.
 */
static int vector_tests_print_item(struct vector *object, int index) {
  double *item_value = vector_get(object, index);
  if (item_value == NULL) {
    printf("[Failed] The vector has no value at position %d.\n", index);
    return EXIT_FAILURE;
  }
  printf("The value at position %d is: [%f]\n", index, *item_value);
  return EXIT_SUCCESS;
}

/**
 * Check the vector setters and getters: fill a vector and read the values back.
 *
 * The fill value at position i is i / 10 - 1: position 2 holds -0.8 and
 * position 10 holds 0. The check also reads a position past the capacity, which
 * must give no item.
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int vector_tests_setters_and_getters(void) {
  printf("------------ Vector setters and getters. ------------\n");
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  // Create a vector of 20 elements.
  double values[20];
  const int capacity = sizeof(values) / sizeof(values[0]);
  struct vector *vector_object = vector_create(capacity);
  int create_status = unit_test_report("vector_create(20)", vector_object != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  if (vector_object == NULL) {
    // Nothing to fill or to free.
    return EXIT_FAILURE;
  }
  // Fill in the vector.
  for (int i = 0; i < capacity; i++) {
    values[i] = i / 10.0 - 1.0;
  }
  const int set_status = unit_test_set_vector_items(vector_object, values, capacity);
  exit_status = unit_test_keep_status(exit_status, set_status);
  // Print the vector.
  vector_println(vector_object);
  // Get value at a specific position.
  int item_status = vector_tests_print_item(vector_object, 2);
  exit_status = unit_test_keep_status(exit_status, item_status);
  item_status = vector_tests_print_item(vector_object, 10);
  exit_status = unit_test_keep_status(exit_status, item_status);
  // Check the two read-back values against the fill formula.
  item_status = unit_test_check_vector_item(vector_object, 2, -0.8, "vector_object");
  exit_status = unit_test_keep_status(exit_status, item_status);
  item_status = unit_test_check_vector_item(vector_object, 10, 0.0, "vector_object");
  exit_status = unit_test_keep_status(exit_status, item_status);
  // A position past the capacity gives no item.
  double *missing_item = vector_get(vector_object, capacity);
  int check_status = unit_test_report("vector_get(vector_object, 20) past the capacity", missing_item == NULL, "gives NULL");
  exit_status = unit_test_keep_status(exit_status, check_status);
  // Clear the used memory.
  vector_destroy(vector_object);
  // Return the exit status.
  return exit_status;
}

/**
 * Check the vector addition of a = [4, 3] and b = [1, 2].
 *
 * @param struct vector *a
 *   The first vector to add.
 * @param struct vector *b
 *   The second vector to add.
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int vector_tests_addition(struct vector *a, struct vector *b) {
  printf("------------ Vectors addition. ------------\n");
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  // Add the two vectors.
  struct vector *result1 = vector_add(a, b);
  int result_status = unit_test_report("vector_add(a, b)", result1 != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, result_status);
  if (result1 == NULL) {
    // Nothing to print or to free.
    return EXIT_FAILURE;
  }
  vector_println(a);
  vector_println(b);
  vector_println(result1);
  // The sum of a = [4, 3] and b = [1, 2] is [5, 5].
  double expected_values[] = {5.0, 5.0};
  int expected_count = sizeof(expected_values) / sizeof(expected_values[0]);
  int item_status = vector_tests_check_items(result1, expected_values, expected_count, "vector_add(a, b)");
  exit_status = unit_test_keep_status(exit_status, item_status);
  // Clear the used memory.
  vector_destroy(result1);
  // Return the exit status.
  return exit_status;
}

/**
 * Check the vector subtraction of a = [4, 3] and b = [1, 2].
 *
 * @param struct vector *a
 *   The first vector to subtract from.
 * @param struct vector *b
 *   The second vector to subtract.
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int vector_tests_subtraction(struct vector *a, struct vector *b) {
  printf("------------ Vectors subtraction. ------------\n");
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  // Subtract the two vectors.
  struct vector *result2 = vector_sub(a, b);
  int result_status = unit_test_report("vector_sub(a, b)", result2 != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, result_status);
  if (result2 == NULL) {
    // Nothing to print or to free.
    return EXIT_FAILURE;
  }
  vector_println(a);
  vector_println(b);
  vector_println(result2);
  // The difference of a = [4, 3] and b = [1, 2] is [3, 1].
  double expected_values[] = {3.0, 1.0};
  int expected_count = sizeof(expected_values) / sizeof(expected_values[0]);
  int item_status = vector_tests_check_items(result2, expected_values, expected_count, "vector_sub(a, b)");
  exit_status = unit_test_keep_status(exit_status, item_status);
  // Clear the used memory.
  vector_destroy(result2);
  // Return the exit status.
  return exit_status;
}

/**
 * Check the vector dot product of a = [4, 3] and b = [1, 2].
 *
 * The product lands in the double the test provides; the buffer starts at a
 * value no expected result holds, so a missing write fails the value check.
 *
 * @param struct vector *a
 *   The first vector to multiply.
 * @param struct vector *b
 *   The second vector to multiply.
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int vector_tests_dot_product(struct vector *a, struct vector *b) {
  printf("------------ Vector multiplication: dot product. ------------\n");
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  // The product buffer holds a value no expected result holds, so a write the
  // operation misses leaves the check below failing.
  double product = 99.0;
  // Multiply the two vectors into the provided double.
  int product_status = vector_dot_product(a, b, &product);
  int status_check = unit_test_value("vector_dot_product(a, b, &product) return value", product_status, 0, 0.0);
  exit_status = unit_test_keep_status(exit_status, status_check);
  vector_println(a);
  vector_println(b);
  printf("Vector multiplication - Dot product result is: [%f]\n", product);
  // The dot product of a = [4, 3] and b = [1, 2] is 4 * 1 + 3 * 2 = 10.
  int value_status = unit_test_value("vector_dot_product(a, b, &product)", product, 10.0, UNIT_TEST_VALUE_TOLERANCE);
  exit_status = unit_test_keep_status(exit_status, value_status);
  // Return the exit status.
  return exit_status;
}
/**
 * Check the multiplication of a = [4, 3] by the scalar 4.5.
 *
 * @param struct vector *a
 *   The vector to multiply.
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int vector_tests_scalar_multiplication(struct vector *a) {
  printf("------------ Vector multiplication by a scalar[4.5]. ------------\n");
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  // Multiply the vector by the scalar.
  struct vector *result3 = vector_scalar_mul(4.5, a);
  int result_status = unit_test_report("vector_scalar_mul(4.5, a)", result3 != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, result_status);
  if (result3 == NULL) {
    // Nothing to print or to free.
    return EXIT_FAILURE;
  }
  vector_println(a);
  vector_println(result3);
  // a scaled by 4.5 is [4 * 4.5, 3 * 4.5] = [18, 13.5].
  double expected_values[] = {18.0, 13.5};
  int expected_count = sizeof(expected_values) / sizeof(expected_values[0]);
  int item_status = vector_tests_check_items(result3, expected_values, expected_count, "vector_scalar_mul(4.5, a)");
  exit_status = unit_test_keep_status(exit_status, item_status);
  // Clear the used memory.
  vector_destroy(result3);
  // Return the exit status.
  return exit_status;
}

/**
 * Check the concatenation of a = [4, 3] and b = [1, 2], and that two stack
 * vectors whose capacities pass INT_MAX together fail the concatenation with
 * NULL, so the sum of the capacities stays inside int (#16).
 *
 * @param struct vector *a
 *   The first vector to concatenate.
 * @param struct vector *b
 *   The second vector to concatenate.
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int vector_tests_concatenation(struct vector *a, struct vector *b) {
  printf("------------ Vector concatenation. ------------\n");
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  // Concatenate the two vectors.
  struct vector *result4 = vector_concatenate(a, b);
  int result_status = unit_test_report("vector_concatenate(a, b)", result4 != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, result_status);
  if (result4 == NULL) {
    // Nothing to print or to free.
    return EXIT_FAILURE;
  }
  vector_println(a);
  vector_println(b);
  vector_println(result4);
  // a followed by b is [4, 3, 1, 2].
  double expected_values[] = {4.0, 3.0, 1.0, 2.0};
  int expected_count = sizeof(expected_values) / sizeof(expected_values[0]);
  int item_status = vector_tests_check_items(result4, expected_values, expected_count, "vector_concatenate(a, b)");
  exit_status = unit_test_keep_status(exit_status, item_status);
  // Clear the used memory.
  vector_destroy(result4);
  // The concatenation of a vector with capacity INT_MAX and one with capacity
  // 1 must fail with NULL: the sum of the capacities would pass INT_MAX. The
  // two vectors live on the stack and hold no storage.
  struct vector wide_a;
  wide_a.capacity = INT_MAX;
  wide_a.items = NULL;
  struct vector wide_b;
  wide_b.capacity = 1;
  wide_b.items = NULL;
  struct vector *wide_result = vector_concatenate(&wide_a, &wide_b);
  int wide_status = unit_test_report("vector_concatenate(capacity INT_MAX vector, capacity 1 vector)", wide_result == NULL, "gives NULL");
  exit_status = unit_test_keep_status(exit_status, wide_status);
  // Return the exit status.
  return exit_status;
}

/**
 * Check the vector walk: every item of [1, 2, 3, 4, 5] cubed. The walk
 * returns 0 when it succeeded (#16 fixes the inverted return value).
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int vector_tests_walk(void) {
  printf("------------ Vector Walk. ------------\n");
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  // Create the vector to walk.
  const double values[] = {1.0, 2.0, 3.0, 4.0, 5.0};
  const int capacity = sizeof(values) / sizeof(values[0]);
  struct vector *result5 = vector_create(capacity);
  int result_status = unit_test_report("vector_create(5)", result5 != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, result_status);
  if (result5 == NULL) {
    // Nothing to fill, to walk or to free.
    return EXIT_FAILURE;
  }
  const int set_status = unit_test_set_vector_items(result5, values, capacity);
  exit_status = unit_test_keep_status(exit_status, set_status);
  vector_println(result5);
  // Walk the vector with the cube callback.
  int walk_status = vector_walk(result5, &cube);
  int walk_check = unit_test_value("vector_walk(result5, &cube) return value", walk_status, 0, 0.0);
  exit_status = unit_test_keep_status(exit_status, walk_check);
  vector_println(result5);
  // The cube of [1, 2, 3, 4, 5] is [1, 8, 27, 64, 125].
  double expected_values[] = {1.0, 8.0, 27.0, 64.0, 125.0};
  int expected_count = sizeof(expected_values) / sizeof(expected_values[0]);
  int item_status = vector_tests_check_items(result5, expected_values, expected_count, "vector_walk(result5, &cube)");
  exit_status = unit_test_keep_status(exit_status, item_status);
  // Clear the used memory.
  vector_destroy(result5);
  // Return the exit status.
  return exit_status;
}

/**
 * Check the vector Hadamard product of a = [4, 3] and b = [1, 2].
 *
 * @param struct vector *a
 *   The first vector to multiply.
 * @param struct vector *b
 *   The second vector to multiply.
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int vector_tests_hadamard_product(struct vector *a, struct vector *b) {
  printf("------------ Vector Hadamard product. ------------\n");
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  vector_println(a);
  vector_println(b);
  // Multiply the two vectors item by item.
  struct vector *result6 = vector_hadamard_product(a, b);
  int result_status = unit_test_report("vector_hadamard_product(a, b)", result6 != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, result_status);
  if (result6 == NULL) {
    // Nothing to print or to free.
    return EXIT_FAILURE;
  }
  vector_println(result6);
  // The Hadamard product of a = [4, 3] and b = [1, 2] is [4 * 1, 3 * 2] = [4, 6].
  double expected_values[] = {4.0, 6.0};
  int expected_count = sizeof(expected_values) / sizeof(expected_values[0]);
  int item_status = vector_tests_check_items(result6, expected_values, expected_count, "vector_hadamard_product(a, b)");
  exit_status = unit_test_keep_status(exit_status, item_status);
  // Clear the used memory.
  vector_destroy(result6);
  // Return the exit status.
  return exit_status;
}

/**
 * Check the clone of a = [4, 3].
 *
 * @param struct vector *a
 *   The vector to copy.
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int vector_tests_clone(struct vector *a) {
  printf("------------ Vector Clone. ------------\n");
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  vector_println(a);
  // Clone the vector.
  struct vector *result7 = vector_clone(a);
  int result_status = unit_test_report("vector_clone(a)", result7 != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, result_status);
  if (result7 == NULL) {
    // Nothing to print or to free.
    return EXIT_FAILURE;
  }
  vector_println(result7);
  // The clone of a = [4, 3] holds the same values.
  double expected_values[] = {4.0, 3.0};
  int expected_count = sizeof(expected_values) / sizeof(expected_values[0]);
  int item_status = vector_tests_check_items(result7, expected_values, expected_count, "vector_clone(a)");
  exit_status = unit_test_keep_status(exit_status, item_status);
  // Clear the used memory.
  vector_destroy(result7);
  // Return the exit status.
  return exit_status;
}

/**
 * Check the two-operand vector operations on created but unfilled vectors:
 * vector_create zeroes the values block (#16), so the vectors read as zeros
 * and the operations have known answers: the sum, the difference and the
 * Hadamard product of two zero vectors are all zeros.
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int vector_tests_binary_operations_on_zero_vectors(void) {
  printf("------------ Vector binary operations on zero vectors. ------------\n");
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  // The two vectors were never filled; their storage reads as zeros.
  int capacity = 2;
  struct vector *zero_vector_a = vector_create(capacity);
  int create_status = unit_test_report("vector_create(2)", zero_vector_a != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  struct vector *zero_vector_b = vector_create(capacity);
  create_status = unit_test_report("vector_create(2)", zero_vector_b != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  if (zero_vector_a == NULL || zero_vector_b == NULL) {
    // A creation failed; free what exists and fail the suite.
    vector_destroy(zero_vector_a);
    vector_destroy(zero_vector_b);
    return exit_status;
  }
  // The sum of two zero vectors is [0, 0].
  struct vector *sum = vector_add(zero_vector_a, zero_vector_b);
  create_status = unit_test_report("vector_add(zero_vector_a, zero_vector_b)", sum != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  if (sum != NULL) {
    double expected_values[] = {0.0, 0.0};
    int expected_count = sizeof(expected_values) / sizeof(expected_values[0]);
    int item_status = vector_tests_check_items(sum, expected_values, expected_count, "vector_add(zero_vector_a, zero_vector_b)");
    exit_status = unit_test_keep_status(exit_status, item_status);
    vector_destroy(sum);
  }
  // The difference of two zero vectors is [0, 0].
  struct vector *difference = vector_sub(zero_vector_a, zero_vector_b);
  create_status = unit_test_report("vector_sub(zero_vector_a, zero_vector_b)", difference != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  if (difference != NULL) {
    double expected_values[] = {0.0, 0.0};
    int expected_count = sizeof(expected_values) / sizeof(expected_values[0]);
    int item_status = vector_tests_check_items(difference, expected_values, expected_count, "vector_sub(zero_vector_a, zero_vector_b)");
    exit_status = unit_test_keep_status(exit_status, item_status);
    vector_destroy(difference);
  }
  // The Hadamard product of two zero vectors is [0, 0].
  struct vector *product = vector_hadamard_product(zero_vector_a, zero_vector_b);
  create_status = unit_test_report("vector_hadamard_product(zero_vector_a, zero_vector_b)", product != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  if (product != NULL) {
    double expected_values[] = {0.0, 0.0};
    int expected_count = sizeof(expected_values) / sizeof(expected_values[0]);
    int item_status = vector_tests_check_items(product, expected_values, expected_count, "vector_hadamard_product(zero_vector_a, zero_vector_b)");
    exit_status = unit_test_keep_status(exit_status, item_status);
    vector_destroy(product);
  }
  // Clear the used memory.
  vector_destroy(zero_vector_a);
  vector_destroy(zero_vector_b);
  // Return the exit status.
  return exit_status;
}

/**
 * Check the scalar vector operations on a created but unfilled vector:
 * vector_create zeroes the values block (#16), so the operations have known
 * answers: scaling the zero vector keeps zeros, and subtracting it from a
 * scalar leaves the scalar in every position.
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int vector_tests_scalar_operations_on_zero_vector(void) {
  printf("------------ Vector scalar operations on a zero vector. ------------\n");
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  // The vector was never filled; its storage reads as zeros.
  int capacity = 2;
  struct vector *zero_vector = vector_create(capacity);
  int create_status = unit_test_report("vector_create(2)", zero_vector != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  if (zero_vector == NULL) {
    // The creation failed; fail the suite.
    return exit_status;
  }
  // The zero vector scaled by 4.5 is [0, 0].
  struct vector *scaled = vector_scalar_mul(4.5, zero_vector);
  create_status = unit_test_report("vector_scalar_mul(4.5, zero_vector)", scaled != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  if (scaled != NULL) {
    double expected_values[] = {0.0, 0.0};
    int expected_count = sizeof(expected_values) / sizeof(expected_values[0]);
    int item_status = vector_tests_check_items(scaled, expected_values, expected_count, "vector_scalar_mul(4.5, zero_vector)");
    exit_status = unit_test_keep_status(exit_status, item_status);
    vector_destroy(scaled);
  }
  // 4.5 minus the zero vector is [4.5, 4.5].
  struct vector *subtracted = vector_scalar_sub(4.5, zero_vector);
  create_status = unit_test_report("vector_scalar_sub(4.5, zero_vector)", subtracted != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  if (subtracted != NULL) {
    double expected_values[] = {4.5, 4.5};
    int expected_count = sizeof(expected_values) / sizeof(expected_values[0]);
    int item_status = vector_tests_check_items(subtracted, expected_values, expected_count, "vector_scalar_sub(4.5, zero_vector)");
    exit_status = unit_test_keep_status(exit_status, item_status);
    vector_destroy(subtracted);
  }
  // Clear the used memory.
  vector_destroy(zero_vector);
  // Return the exit status.
  return exit_status;
}

/**
 * Check that printing a vector that was never filled is safe: vector_create
 * zeroes the values block, so the print reads zeros. The sanitizer and the
 * Valgrind job check the reads (#16).
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int vector_tests_print_never_filled(void) {
  printf("------------ Vector print, never filled. ------------\n");
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  // Create the vector that was never filled.
  int capacity = 3;
  struct vector *fresh_vector = vector_create(capacity);
  int create_status = unit_test_report("vector_create(3)", fresh_vector != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  if (fresh_vector == NULL) {
    // Nothing to print or to free.
    return EXIT_FAILURE;
  }
  // Print the vector; the block was never written, so the print reads the
  // zeros vector_create left in it.
  vector_println(fresh_vector);
  // Clear the used memory.
  vector_destroy(fresh_vector);
  // Return the exit status.
  return exit_status;
}

/**
 * Check the vector operations with destination: the destination starts filled
 * with a value no expected result holds, so a write the operation misses
 * fails the item checks.
 *
 * @param struct vector *a
 *   The first operand, [4, 3].
 * @param struct vector *b
 *   The second operand, [1, 2].
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int vector_tests_dest_operations(struct vector *a, struct vector *b) {
  printf("------------ Vector operations with destination. ------------\n");
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  // The destination starts filled with a value no expected result holds, so a
  // write the operation misses leaves the checks below failing.
  struct vector *dest = vector_create(2);
  int create_status = unit_test_report("vector_create(2)", dest != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  if (dest == NULL) {
    // Nothing to operate on or to free.
    return exit_status;
  }
  vector_fill(dest, 99.0);
  // The sum lands in the destination: [5, 5].
  int sum_status = vector_add_dest(a, b, dest);
  int check_status = unit_test_value("vector_add_dest(a, b, dest) return value", sum_status, 0, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  double sum_expected[] = {5.0, 5.0};
  int expected_count = sizeof(sum_expected) / sizeof(sum_expected[0]);
  int item_status = vector_tests_check_items(dest, sum_expected, expected_count, "vector_add_dest(a, b, dest)");
  exit_status = unit_test_keep_status(exit_status, item_status);
  // The difference lands in the destination: [3, 1].
  int sub_status = vector_sub_dest(a, b, dest);
  check_status = unit_test_value("vector_sub_dest(a, b, dest) return value", sub_status, 0, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  double difference_expected[] = {3.0, 1.0};
  item_status = vector_tests_check_items(dest, difference_expected, expected_count, "vector_sub_dest(a, b, dest)");
  exit_status = unit_test_keep_status(exit_status, item_status);
  // The scaled values land in the destination: [18, 13.5].
  int scale_status = vector_scalar_mul_dest(4.5, a, dest);
  check_status = unit_test_value("vector_scalar_mul_dest(4.5, a, dest) return value", scale_status, 0, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  double scaled_expected[] = {18.0, 13.5};
  item_status = vector_tests_check_items(dest, scaled_expected, expected_count, "vector_scalar_mul_dest(4.5, a, dest)");
  exit_status = unit_test_keep_status(exit_status, item_status);
  // A destination of the wrong size fails the operation.
  struct vector *small_dest = vector_create(1);
  create_status = unit_test_report("vector_create(1)", small_dest != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  if (small_dest != NULL) {
    sum_status = vector_add_dest(a, b, small_dest);
    check_status = unit_test_value("vector_add_dest(a, b, small_dest) return value", sum_status, 1, 0.0);
    exit_status = unit_test_keep_status(exit_status, check_status);
    vector_destroy(small_dest);
  }
  // Clear the used memory.
  vector_destroy(dest);
  // Return the exit status.
  return exit_status;
}

/**
 * Check the vector fill and copy: the fill returns 0 on success and 1 on a
 * missing object, and the copy returns 0 on success and 1 on a missing object
 * or a destination too small for the source.
 *
 * @param struct vector *a
 *   The source vector, [4, 3].
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int vector_tests_fill_and_copy(struct vector *a) {
  printf("------------ Vector fill and copy. ------------\n");
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  // A missing object fails the fill with the error value.
  int fill_status = vector_fill(NULL, 4.5);
  int check_status = unit_test_value("vector_fill(NULL, 4.5) return value", fill_status, 1, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  // Fill a created vector with 4.5.
  struct vector *filled = vector_create(2);
  int create_status = unit_test_report("vector_create(2)", filled != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  if (filled == NULL) {
    // Nothing to fill or to free.
    return exit_status;
  }
  fill_status = vector_fill(filled, 4.5);
  check_status = unit_test_value("vector_fill(filled, 4.5) return value", fill_status, 0, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  double expected_values[] = {4.5, 4.5};
  int expected_count = sizeof(expected_values) / sizeof(expected_values[0]);
  int item_status = vector_tests_check_items(filled, expected_values, expected_count, "vector_fill(filled, 4.5)");
  exit_status = unit_test_keep_status(exit_status, item_status);
  // Copy a into a fresh destination of the same capacity: [4, 3].
  struct vector *copy_dest = vector_create(2);
  create_status = unit_test_report("vector_create(2)", copy_dest != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  if (copy_dest != NULL) {
    int copy_status = vector_copy(a, copy_dest);
    check_status = unit_test_value("vector_copy(a, copy_dest) return value", copy_status, 0, 0.0);
    exit_status = unit_test_keep_status(exit_status, check_status);
    double copy_expected[] = {4.0, 3.0};
    item_status = vector_tests_check_items(copy_dest, copy_expected, expected_count, "vector_copy(a, copy_dest)");
    exit_status = unit_test_keep_status(exit_status, item_status);
    vector_destroy(copy_dest);
  }
  // A destination too small for the source fails the copy.
  struct vector *small_dest = vector_create(1);
  create_status = unit_test_report("vector_create(1)", small_dest != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  if (small_dest != NULL) {
    int copy_status = vector_copy(a, small_dest);
    check_status = unit_test_value("vector_copy(a, small_dest) return value", copy_status, 1, 0.0);
    exit_status = unit_test_keep_status(exit_status, check_status);
    vector_destroy(small_dest);
  }
  // Clear the used memory.
  vector_destroy(filled);
  // Return the exit status.
  return exit_status;
}

/**
 * Check the copy into a destination larger than the source, the case the plan
 * asks for: the copy succeeds and fills the first values, the capacity of the
 * source, and the values past the source stay as the fill left them. The
 * destination starts filled with 99.0, a value no copied value holds, so a
 * write past the source's capacity fails the item checks.
 *
 * @param struct vector *a
 *   The source vector, [4, 3].
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int vector_tests_copy_into_larger_destination(struct vector *a) {
  printf("------------ Vector copy into a larger destination. ------------\n");
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  // The destination is larger than the source: capacity 5 for the source's 2.
  int dest_capacity = 5;
  struct vector *dest = vector_create(dest_capacity);
  int create_status = unit_test_report("vector_create(5)", dest != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  if (dest == NULL) {
    // Nothing to copy into or to free.
    return EXIT_FAILURE;
  }
  // The fill writes the sentinel over the whole destination.
  int fill_status = vector_fill(dest, 99.0);
  int check_status = unit_test_value("vector_fill(dest, 99.0) return value", fill_status, 0, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  // The copy into the larger destination succeeds.
  int copy_status = vector_copy(a, dest);
  check_status = unit_test_value("vector_copy(a, dest) return value", copy_status, 0, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  // The copy fills the first values, [4, 3]; the rest keep the sentinel.
  double expected_values[] = {4.0, 3.0, 99.0, 99.0, 99.0};
  int expected_count = sizeof(expected_values) / sizeof(expected_values[0]);
  int item_status = vector_tests_check_items(dest, expected_values, expected_count, "vector_copy(a, dest) into the larger destination");
  exit_status = unit_test_keep_status(exit_status, item_status);
  // Clear the used memory.
  vector_destroy(dest);
  // Return the exit status.
  return exit_status;
}

/**
 * Check the random vector creation: the caller's fixed-sequence stub generator
 * gives the fill known answers. With min 2.0 and max 4.0 the library scales
 * each stub value u into 2 + u * 2, and the stub returns 0.0, 0.25, 0.5 and
 * 0.75 cycling, so five items are [2, 2.5, 3, 3.5, 2]. A missing generator
 * fails the creation with NULL.
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int vector_tests_create_random(void) {
  printf("------------ Vector Create Random. ------------\n");
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  // The stub generator state starts at the first value of the fixed sequence.
  struct stub_generator_state generator_state;
  generator_state.index = 0;
  // Create the random vector with the stub generator.
  int capacity = 5;
  struct vector *vector_p = vector_create_random(capacity, RANDOM_MIN, RANDOM_MAX, stub_uniform, &generator_state);
  int create_status = unit_test_report("vector_create_random(5, 2.0, 4.0, stub_uniform, &generator_state)", vector_p != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  if (vector_p == NULL) {
    // Nothing to print or to free.
    return exit_status;
  }
  vector_println(vector_p);
  // The five items are the scaled stub values: [2, 2.5, 3, 3.5, 2].
  double expected_values[] = {2.0, 2.5, 3.0, 3.5, 2.0};
  int expected_count = sizeof(expected_values) / sizeof(expected_values[0]);
  int item_status = vector_tests_check_items(vector_p, expected_values, expected_count, "vector_create_random(5, 2.0, 4.0, stub_uniform, &generator_state)");
  exit_status = unit_test_keep_status(exit_status, item_status);
  // A missing generator fails the creation with NULL.
  struct vector *vector_q = vector_create_random(capacity, RANDOM_MIN, RANDOM_MAX, NULL, NULL);
  int check_status = unit_test_report("vector_create_random(5, 2.0, 4.0, NULL, NULL)", vector_q == NULL, "gives NULL");
  exit_status = unit_test_keep_status(exit_status, check_status);
  // Clear the used memory.
  vector_destroy(vector_p);
  // Return the exit status.
  return exit_status;
}

/**
 * Check the random vector fill: the caller's fixed-sequence stub generator
 * gives the fill known answers. With min 2.0 and max 4.0 the library scales
 * each stub value u into 2 + u * 2, so four items are [2, 2.5, 3, 3.5]. A
 * missing object or a missing generator fails the fill with the error value.
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int vector_tests_fill_random(void) {
  printf("------------ Vector Fill Random. ------------\n");
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  // The stub generator state starts at the first value of the fixed sequence.
  struct stub_generator_state generator_state;
  generator_state.index = 0;
  // Create the vector to fill.
  int capacity = 4;
  struct vector *vector_to_fill = vector_create(capacity);
  int create_status = unit_test_report("vector_create(4)", vector_to_fill != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  if (vector_to_fill == NULL) {
    // Nothing to fill or to free.
    return exit_status;
  }
  // Fill the vector with the scaled stub values.
  int fill_status = vector_fill_random(vector_to_fill, RANDOM_MIN, RANDOM_MAX, stub_uniform, &generator_state);
  int check_status = unit_test_value("vector_fill_random(vector_to_fill, 2.0, 4.0, stub_uniform, &generator_state) return value", fill_status, 0, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  vector_println(vector_to_fill);
  // The four items are the scaled stub values: [2, 2.5, 3, 3.5].
  double expected_values[] = {2.0, 2.5, 3.0, 3.5};
  int expected_count = sizeof(expected_values) / sizeof(expected_values[0]);
  int item_status = vector_tests_check_items(vector_to_fill, expected_values, expected_count, "vector_fill_random(vector_to_fill, 2.0, 4.0, stub_uniform, &generator_state)");
  exit_status = unit_test_keep_status(exit_status, item_status);
  // A missing object fails the fill with the error value.
  fill_status = vector_fill_random(NULL, RANDOM_MIN, RANDOM_MAX, stub_uniform, &generator_state);
  check_status = unit_test_value("vector_fill_random(NULL, 2.0, 4.0, stub_uniform, &generator_state) return value", fill_status, 1, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  // A missing generator fails the fill with the error value.
  fill_status = vector_fill_random(vector_to_fill, RANDOM_MIN, RANDOM_MAX, NULL, NULL);
  check_status = unit_test_value("vector_fill_random(vector_to_fill, 2.0, 4.0, NULL, NULL) return value", fill_status, 1, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  // Clear the used memory.
  vector_destroy(vector_to_fill);
  // Return the exit status.
  return exit_status;
}

/**
 * Check that random values refuse one pair of limits.
 *
 * @param const double min
 *   The lower limit.
 * @param const double max
 *   The upper limit.
 *
 * @return int
 *   EXIT_SUCCESS when the fill and the creation fail, no value changes and the
 *   generator isn't called, otherwise EXIT_FAILURE.
 */
static int vector_tests_refused_limits(const double min, const double max) {
  int exit_status = EXIT_SUCCESS;
  struct stub_generator_state generator_state = {.index = 0};
  struct vector *object = vector_create(2);
  int fill_status = vector_fill_random(object, 7.0, 7.0, stub_uniform, &generator_state);
  int check_status = unit_test_value("vector_fill_random(object, 7.0, 7.0, stub_uniform, &generator_state) return value", fill_status, 0, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  // The wrong limits: neither the values nor the generator may move.
  generator_state.index = 0;
  char check_name[LIMITS_LABEL_SIZE];
  snprintf(check_name, sizeof(check_name), "vector_fill_random(object, %g, %g, stub_uniform, &generator_state) return value", min, max);
  fill_status = vector_fill_random(object, min, max, stub_uniform, &generator_state);
  check_status = unit_test_value(check_name, fill_status, 1, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  check_status = unit_test_check_vector_item(object, 0, 7.0, "the untouched vector");
  exit_status = unit_test_keep_status(exit_status, check_status);
  check_status = unit_test_check_vector_item(object, 1, 7.0, "the untouched vector");
  exit_status = unit_test_keep_status(exit_status, check_status);
  check_status = unit_test_value("the number of calls to the generator", generator_state.index, 0, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  vector_destroy(object);
  // The creation fails with the fill.
  struct vector *created = vector_create_random(2, min, max, stub_uniform, &generator_state);
  check_status = unit_test_report("vector_create_random() with these limits", created == NULL, "gives NULL");
  exit_status = unit_test_keep_status(exit_status, check_status);
  vector_destroy(created);
  return exit_status;
}

/**
 * Check the limits that give no range for random values: "not a number", an
 * infinite one, a lower limit above the upper one, and two that lie further
 * apart than a double can say.
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int vector_tests_random_limits(void) {
  printf("------------ Vector Random Limits. ------------\n");
  const double lower_limits[] = {NAN, 0.0, NAN, -INFINITY, 0.0, INFINITY, 1.0, -DBL_MAX};
  const double upper_limits[] = {1.0, NAN, NAN, 0.0, INFINITY, INFINITY, 0.5, DBL_MAX};
  const size_t pair_count = sizeof(lower_limits) / sizeof(lower_limits[0]);
  int exit_status = EXIT_SUCCESS;
  for (size_t i = 0; i < pair_count; i++) {
    int pair_status = vector_tests_refused_limits(lower_limits[i], upper_limits[i]);
    exit_status = unit_test_keep_status(exit_status, pair_status);
  }
  return exit_status;
}

/**
 * Check the zero-filled and value-filled vector creators:
 * vector_create_zeros gives a vector of zeros, vector_create_with_value one
 * of its default value, and a capacity of zero or less fails both with NULL.
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int vector_tests_create_zeros_and_with_value(void) {
  printf("------------ Vector create zeros and with value. ------------\n");
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  // The zero-filled vector: every item reads as 0.0.
  int capacity = 3;
  struct vector *zero_vector = vector_create_zeros(capacity);
  int create_status = unit_test_report("vector_create_zeros(3)", zero_vector != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  if (zero_vector == NULL) {
    // Nothing to check or to free.
    return EXIT_FAILURE;
  }
  double zero_values[] = {0.0, 0.0, 0.0};
  int expected_count = sizeof(zero_values) / sizeof(zero_values[0]);
  int item_status = vector_tests_check_items(zero_vector, zero_values, expected_count, "vector_create_zeros(3)");
  exit_status = unit_test_keep_status(exit_status, item_status);
  // Clear the used memory.
  vector_destroy(zero_vector);
  // The value-filled vector: every item holds the default value.
  struct vector *value_vector = vector_create_with_value(capacity, 4.5);
  create_status = unit_test_report("vector_create_with_value(3, 4.5)", value_vector != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  if (value_vector != NULL) {
    double value_values[] = {4.5, 4.5, 4.5};
    item_status = vector_tests_check_items(value_vector, value_values, expected_count, "vector_create_with_value(3, 4.5)");
    exit_status = unit_test_keep_status(exit_status, item_status);
    // Clear the used memory.
    vector_destroy(value_vector);
  }
  // A capacity of zero or less fails both creators with NULL.
  struct vector *missing_vector = vector_create_zeros(0);
  create_status = unit_test_report("vector_create_zeros(0)", missing_vector == NULL, "gives NULL");
  exit_status = unit_test_keep_status(exit_status, create_status);
  missing_vector = vector_create_with_value(-1, 4.5);
  create_status = unit_test_report("vector_create_with_value(-1, 4.5)", missing_vector == NULL, "gives NULL");
  exit_status = unit_test_keep_status(exit_status, create_status);
  // Return the exit status.
  return exit_status;
}

/**
 * Check the vector list creators and destroyer: vector_create_multiple gives a
 * list of NULL-initialized items and fails a size of zero or less with NULL;
 * one item takes a vector and vector_destroy_multiple releases the whole list,
 * which the sanitizer and Valgrind jobs check for leaks and uninitialized
 * reads; the destroyer accepts a missing list.
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int vector_tests_create_multiple_and_destroy_multiple(void) {
  printf("------------ Vector create multiple and destroy multiple. ------------\n");
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  // A size of zero or less fails the creator with NULL.
  struct vector **missing_list = vector_create_multiple(0);
  int create_status = unit_test_report("vector_create_multiple(0)", missing_list == NULL, "gives NULL");
  exit_status = unit_test_keep_status(exit_status, create_status);
  missing_list = vector_create_multiple(-1);
  create_status = unit_test_report("vector_create_multiple(-1)", missing_list == NULL, "gives NULL");
  exit_status = unit_test_keep_status(exit_status, create_status);
  // The list of three items starts NULL-initialized.
  int list_size = 3;
  struct vector **items = vector_create_multiple(list_size);
  create_status = unit_test_report("vector_create_multiple(3)", items != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  if (items == NULL) {
    // Nothing to fill or to destroy.
    return EXIT_FAILURE;
  }
  for (int i = 0; i < list_size; i++) {
    if (items[i] == NULL) {
      printf("[Passed] vector_create_multiple(3) item %d is NULL.\n", i);
    } else {
      printf("[Failed] vector_create_multiple(3) item %d failed: expected NULL, got a pointer.\n", i);
      exit_status = EXIT_FAILURE;
    }
  }
  // One of the three items takes a vector; the others stay missing.
  struct vector *listed_vector = vector_create(2);
  create_status = unit_test_report("vector_create(2)", listed_vector != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  items[1] = listed_vector;
  // The destroyer releases the whole list, the vector and the list block.
  vector_destroy_multiple(items, list_size);
  // The destroyer accepts a missing list and does nothing.
  vector_destroy_multiple(NULL, list_size);
  printf("[Passed] vector_destroy_multiple released the list and its items and accepted a missing list.\n");
  // Return the exit status.
  return exit_status;
}

/**
 * Check the subtraction of a vector from a scalar on a filled vector:
 * vector_scalar_sub(4.5, a) gives 4.5 minus each item of a = [4, 3], the
 * formula the header defines, result[i] = scalar - a[i].
 *
 * @param struct vector *a
 *   The vector to subtract from the scalar, [4, 3].
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int vector_tests_scalar_subtraction(struct vector *a) {
  printf("------------ Vector subtraction by a scalar. ------------\n");
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  // 4.5 minus each item of a = [4, 3] is [0.5, 1.5].
  struct vector *result = vector_scalar_sub(4.5, a);
  int result_status = unit_test_report("vector_scalar_sub(4.5, a)", result != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, result_status);
  if (result == NULL) {
    // Nothing to check or to free.
    return EXIT_FAILURE;
  }
  double expected_values[] = {0.5, 1.5};
  int expected_count = sizeof(expected_values) / sizeof(expected_values[0]);
  int item_status = vector_tests_check_items(result, expected_values, expected_count, "vector_scalar_sub(4.5, a)");
  exit_status = unit_test_keep_status(exit_status, item_status);
  // Clear the used memory.
  vector_destroy(result);
  // Return the exit status.
  return exit_status;
}

/**
 * Check that the pointer-returning vector operations return NULL when an
 * operand is missing, instead of dereferencing it (#16).
 *
 * @param struct vector *a
 *   The first vector, [4, 3].
 * @param struct vector *b
 *   The second vector, [1, 2].
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int vector_tests_missing_operand_results(struct vector *a, struct vector *b) {
  printf("------------ Vector operations with a missing operand. ------------\n");
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  // Each missing-operand case below must return NULL.
  struct vector *missing_add = vector_add(NULL, b);
  int check_status = unit_test_report("vector_add(NULL, b)", missing_add == NULL, "gives NULL");
  exit_status = unit_test_keep_status(exit_status, check_status);
  missing_add = vector_add(a, NULL);
  check_status = unit_test_report("vector_add(a, NULL)", missing_add == NULL, "gives NULL");
  exit_status = unit_test_keep_status(exit_status, check_status);
  struct vector *missing_sub = vector_sub(NULL, b);
  check_status = unit_test_report("vector_sub(NULL, b)", missing_sub == NULL, "gives NULL");
  exit_status = unit_test_keep_status(exit_status, check_status);
  missing_sub = vector_sub(a, NULL);
  check_status = unit_test_report("vector_sub(a, NULL)", missing_sub == NULL, "gives NULL");
  exit_status = unit_test_keep_status(exit_status, check_status);
  struct vector *missing_product = vector_hadamard_product(NULL, b);
  check_status = unit_test_report("vector_hadamard_product(NULL, b)", missing_product == NULL, "gives NULL");
  exit_status = unit_test_keep_status(exit_status, check_status);
  missing_product = vector_hadamard_product(a, NULL);
  check_status = unit_test_report("vector_hadamard_product(a, NULL)", missing_product == NULL, "gives NULL");
  exit_status = unit_test_keep_status(exit_status, check_status);
  struct vector *missing_scaled = vector_scalar_mul(4.5, NULL);
  check_status = unit_test_report("vector_scalar_mul(4.5, NULL)", missing_scaled == NULL, "gives NULL");
  exit_status = unit_test_keep_status(exit_status, check_status);
  missing_scaled = vector_scalar_sub(4.5, NULL);
  check_status = unit_test_report("vector_scalar_sub(4.5, NULL)", missing_scaled == NULL, "gives NULL");
  exit_status = unit_test_keep_status(exit_status, check_status);
  // Return the exit status.
  return exit_status;
}

/**
 * Check that the status-returning vector operations return their error value
 * when an operand is missing, instead of dereferencing it (#16).
 *
 * @param struct vector *a
 *   The first vector, [4, 3].
 * @param struct vector *b
 *   The second vector, [1, 2].
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int vector_tests_missing_operand_status(struct vector *a, struct vector *b) {
  printf("------------ Vector operations with a missing operand: statuses. ------------\n");
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  // The product buffer holds a value no expected result holds; the checks
  // below read the status only, so the buffer value does not matter.
  double product = 99.0;
  // Each missing-operand case below must return the error value, 1.
  int dot_status = vector_dot_product(NULL, b, &product);
  int check_status = unit_test_value("vector_dot_product(NULL, b, &product) return value", dot_status, 1, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  dot_status = vector_dot_product(a, NULL, &product);
  check_status = unit_test_value("vector_dot_product(a, NULL, &product) return value", dot_status, 1, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  dot_status = vector_dot_product(a, b, NULL);
  check_status = unit_test_value("vector_dot_product(a, b, NULL) return value", dot_status, 1, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  int add_status = vector_add_dest(NULL, b, a);
  check_status = unit_test_value("vector_add_dest(NULL, b, a) return value", add_status, 1, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  add_status = vector_add_dest(a, NULL, a);
  check_status = unit_test_value("vector_add_dest(a, NULL, a) return value", add_status, 1, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  add_status = vector_add_dest(a, b, NULL);
  check_status = unit_test_value("vector_add_dest(a, b, NULL) return value", add_status, 1, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  int sub_status = vector_sub_dest(NULL, b, a);
  check_status = unit_test_value("vector_sub_dest(NULL, b, a) return value", sub_status, 1, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  sub_status = vector_sub_dest(a, NULL, a);
  check_status = unit_test_value("vector_sub_dest(a, NULL, a) return value", sub_status, 1, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  int scale_status = vector_scalar_mul_dest(4.5, NULL, a);
  check_status = unit_test_value("vector_scalar_mul_dest(4.5, NULL, a) return value", scale_status, 1, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  scale_status = vector_scalar_mul_dest(4.5, a, NULL);
  check_status = unit_test_value("vector_scalar_mul_dest(4.5, a, NULL) return value", scale_status, 1, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  // Return the exit status.
  return exit_status;
}

/**
 * Run the vector operation sections on the two vectors and keep the exit
 * status of every section.
 *
 * @param struct vector *a
 *   The first vector of the operation sections.
 * @param struct vector *b
 *   The second vector of the operation sections.
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int vector_tests_run_sections(struct vector *a, struct vector *b) {
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  // Run the operation sections.
  int section_status = vector_tests_addition(a, b);
  exit_status = unit_test_keep_status(exit_status, section_status);
  section_status = vector_tests_subtraction(a, b);
  exit_status = unit_test_keep_status(exit_status, section_status);
  section_status = vector_tests_dot_product(a, b);
  exit_status = unit_test_keep_status(exit_status, section_status);
  section_status = vector_tests_scalar_multiplication(a);
  exit_status = unit_test_keep_status(exit_status, section_status);
  section_status = vector_tests_concatenation(a, b);
  exit_status = unit_test_keep_status(exit_status, section_status);
  section_status = vector_tests_walk();
  exit_status = unit_test_keep_status(exit_status, section_status);
  section_status = vector_tests_hadamard_product(a, b);
  exit_status = unit_test_keep_status(exit_status, section_status);
  section_status = vector_tests_clone(a);
  exit_status = unit_test_keep_status(exit_status, section_status);
  section_status = vector_tests_binary_operations_on_zero_vectors();
  exit_status = unit_test_keep_status(exit_status, section_status);
  section_status = vector_tests_scalar_operations_on_zero_vector();
  exit_status = unit_test_keep_status(exit_status, section_status);
  section_status = vector_tests_print_never_filled();
  exit_status = unit_test_keep_status(exit_status, section_status);
  section_status = vector_tests_dest_operations(a, b);
  exit_status = unit_test_keep_status(exit_status, section_status);
  section_status = vector_tests_fill_and_copy(a);
  exit_status = unit_test_keep_status(exit_status, section_status);
  section_status = vector_tests_copy_into_larger_destination(a);
  exit_status = unit_test_keep_status(exit_status, section_status);
  section_status = vector_tests_create_random();
  exit_status = unit_test_keep_status(exit_status, section_status);
  section_status = vector_tests_fill_random();
  exit_status = unit_test_keep_status(exit_status, section_status);
  section_status = vector_tests_random_limits();
  exit_status = unit_test_keep_status(exit_status, section_status);
  section_status = vector_tests_missing_operand_results(a, b);
  exit_status = unit_test_keep_status(exit_status, section_status);
  section_status = vector_tests_missing_operand_status(a, b);
  exit_status = unit_test_keep_status(exit_status, section_status);
  section_status = vector_tests_create_zeros_and_with_value();
  exit_status = unit_test_keep_status(exit_status, section_status);
  section_status = vector_tests_create_multiple_and_destroy_multiple();
  exit_status = unit_test_keep_status(exit_status, section_status);
  section_status = vector_tests_scalar_subtraction(a);
  exit_status = unit_test_keep_status(exit_status, section_status);
  // Return the exit status.
  return exit_status;
}

/**
 * Main controller function.
 *
 * @return int
 *   The constant that represent the exit status.
 */
int vector_tests(void) {
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  // Run the setters and getters section.
  int section_status = vector_tests_setters_and_getters();
  exit_status = unit_test_keep_status(exit_status, section_status);
  // Create the two vectors the operation sections use: a = [4, 3] and b = [1, 2].
  int capacity = 2;
  struct vector *a = vector_create(capacity);
  int create_status = unit_test_report("vector_create(2)", a != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  struct vector *b = vector_create(capacity);
  create_status = unit_test_report("vector_create(2)", b != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  if (a == NULL || b == NULL) {
    // Every operation section needs both vectors; free what exists and fail.
    vector_destroy(a);
    vector_destroy(b);
    return EXIT_FAILURE;
  }
  // Fill in the vectors.
  const double a_values[] = {4.0, 3.0};
  const double b_values[] = {1.0, 2.0};
  int set_status = unit_test_set_vector_items(a, a_values, capacity);
  exit_status = unit_test_keep_status(exit_status, set_status);
  set_status = unit_test_set_vector_items(b, b_values, capacity);
  exit_status = unit_test_keep_status(exit_status, set_status);
  // Run the operation sections and keep the exit status of every check.
  section_status = vector_tests_run_sections(a, b);
  exit_status = unit_test_keep_status(exit_status, section_status);
  // Clear the used memory.
  vector_destroy(a);
  vector_destroy(b);
  // Return the exit status of every check.
  return exit_status;
}

/**
 * Read a whole file back into a heap block.
 *
 * @param const char *file_name
 *   The file to read.
 * @param char **captured_text
 *   On success, points to the file's text in a heap block, NUL-terminated;
 *   the caller frees it with allocator_free(). The helper sets it to NULL on failure.
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int vector_tests_read_capture_file(const char *file_name, char **captured_text) {
  // The text starts missing; only a success hands a block to the caller.
  *captured_text = NULL;
  // Open the file for reading.
  FILE *capture_file = fopen(file_name, "r");
  if (capture_file == NULL) {
    return EXIT_FAILURE;
  }
  // Go to the end of the file to measure its size.
  int seek_status = fseek(capture_file, 0, SEEK_END);
  if (seek_status != 0) {
    fclose(capture_file);
    return EXIT_FAILURE;
  }
  long captured_size = ftell(capture_file);
  if (captured_size < 0) {
    fclose(capture_file);
    return EXIT_FAILURE;
  }
  // Go back to the start of the file to read the text.
  seek_status = fseek(capture_file, 0, SEEK_SET);
  if (seek_status != 0) {
    fclose(capture_file);
    return EXIT_FAILURE;
  }
  // Read the text into a heap block, with its NUL terminator.
  char *text = allocator_allocate((size_t)captured_size + 1, sizeof(char));
  if (text == NULL) {
    fclose(capture_file);
    return EXIT_FAILURE;
  }
  size_t read_count = fread(text, 1, (size_t)captured_size, capture_file);
  text[read_count] = '\0';
  // Close the file; the close frees the stream.
  fclose(capture_file);
  // Hand the text to the caller.
  *captured_text = text;
  // Return success status.
  return EXIT_SUCCESS;
}

/**
 * Check what vector_print writes: the capture redirects standard output into
 * a temporary file, prints a missing vector, which writes nothing, then the
 * vector [4, 3], and compares the captured text with the expected one, byte
 * for byte.
 *
 * Standard C11's freopen can redirect standard output but cannot save and
 * restore the original, so this section runs last in the test program; main
 * calls it after every other suite. Its check reports on standard error,
 * which the redirect leaves alone.
 *
 * @return int
 *   The constant that represent the exit status.
 */
int vector_tests_output_capture(void) {
  // The section header prints to standard output before the redirect.
  printf("------------ Vector print output. ------------\n");
  // Flush what is buffered, so the capture holds the section's prints only.
  fflush(stdout);
  // Redirect standard output into the capture file.
  FILE *redirected_stream = freopen(VECTOR_PRINT_CAPTURE_FILE, "w", stdout);
  if (redirected_stream == NULL) {
    // Standard output cannot be redirected; report on standard error.
    fprintf(stderr, "[Failed] vector_print capture failed: standard output could not be redirected into %s.\n", VECTOR_PRINT_CAPTURE_FILE);
    return EXIT_FAILURE;
  }
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  // Print a missing vector, which writes nothing, then the vector [4, 3].
  vector_print(NULL);
  struct vector *pair = vector_create(2);
  if (pair == NULL) {
    // Report on standard error; the capture file is removed below.
    fprintf(stderr, "[Failed] vector_print capture failed: vector_create(2) returned NULL.\n");
    exit_status = EXIT_FAILURE;
  } else {
    const double values[] = {4.0, 3.0};
    if (unit_test_set_vector_items(pair, values, 2) != EXIT_SUCCESS) {
      fprintf(stderr, "[Failed] vector_print capture failed: the vector could not be filled.\n");
      exit_status = EXIT_FAILURE;
    }
    vector_print(pair);
    // Clear the used memory.
    vector_destroy(pair);
  }
  // Flush the captured text into the capture file.
  fflush(stdout);
  // Read the captured text back.
  char *captured_text = NULL;
  int read_status = vector_tests_read_capture_file(VECTOR_PRINT_CAPTURE_FILE, &captured_text);
  if (read_status == EXIT_FAILURE) {
    fprintf(stderr, "[Failed] vector_print capture failed: the capture file could not be read back.\n");
    exit_status = EXIT_FAILURE;
  } else {
    // Compare the captured text with the expected one, byte for byte.
    int text_status = strcmp(captured_text, VECTOR_PRINT_EXPECTED_TEXT);
    if (text_status != 0) {
      fprintf(stderr, "[Failed] vector_print output failed: expected %s, got %s.\n", VECTOR_PRINT_EXPECTED_TEXT, captured_text);
      exit_status = EXIT_FAILURE;
    } else {
      fprintf(stderr, "[Passed] vector_print(NULL) and vector_print of [4, 3] wrote the expected text.\n");
    }
    // Clear the used memory.
    allocator_free(captured_text);
  }
  // Remove the capture file; the test leaves nothing behind.
  int remove_status = remove(VECTOR_PRINT_CAPTURE_FILE);
  if (remove_status != 0) {
    fprintf(stderr, "[Failed] vector_print capture failed: the capture file %s could not be removed.\n", VECTOR_PRINT_CAPTURE_FILE);
    exit_status = EXIT_FAILURE;
  }
  // Return the exit status of every check.
  return exit_status;
}
