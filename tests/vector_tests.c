#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "../include/matrixmath.h"
#include "unit_test_checks.h"
#include "vector_tests.h"

/**
 * Data min and max value.
 *
 * @todo: move this to the scaler and to the function params.
 */
#define RANGE_MIN -1
#define RANGE_MAX 1

/**
 * The range the random vectors are created with.
 */
#define RANDOM_MIN 0.1L
#define RANDOM_MAX 1.0L

/**
 * Scale a long double value to a range.
 *
 * @param long double x
 *   The long double value.
 * @param long double min
 *   The minimum value of the feature.
 * @param long double max
 *   The maximum value of the feature.
 *
 * @return long double
 *   The normalized value.
 */
static long double normalize_minmaxl(long double x, long double min, long double max) {
  return (RANGE_MAX - RANGE_MIN) * ((x - min) / (max - min)) + RANGE_MIN;
}

/**
 * Cube callback function.
 *
 * @param long double x
 *   The long double value.
 *
 * @return long double
 *   The value cubed.
 */
static long double cube(long double x) {
  return (x * x * x);
}

/**
 * Check the vector setters and getters: fill a vector and read the values back.
 *
 * The fill value at position i is normalize_minmaxl(i, 0, 20), which is
 * 2 * (i / 20) - 1: position 2 holds -0.8 and position 10 holds 0.
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int vector_tests_setters_and_getters(void) {
  printf("------------ Vector setters and getters. ------------\n");
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  // Create an vector of #20 elements.
  int capacity = 20;
  struct vector *VectorObject = vector_create(capacity);
  int create_status = unit_test_check_not_null(VectorObject, "vector_create(20)");
  exit_status = unit_test_keep_status(exit_status, create_status);
  if (VectorObject == NULL) {
    // Nothing to fill or to free.
    return EXIT_FAILURE;
  }
  // Fill in the vector.
  long double value = 0;
  for (int i = 0; i < capacity; i++) {
    value = normalize_minmaxl(i, 0, capacity);
    vector_setl(VectorObject, i, value);
  }
  // Print the vector.
  vector_println(VectorObject);
  // Get value at a specific position.
  long double *item_value = vector_getl(VectorObject, 2);
  printf("The value at position 2 is: [%Lf]\n", *item_value);
  item_value = vector_getl(VectorObject, 10);
  printf("The value at position 10 is: [%Lf]\n", *item_value);
  // Check the two read-back values against the fill formula.
  int item_status = unit_test_check_vector_item(VectorObject, 2, -0.8L, "VectorObject");
  exit_status = unit_test_keep_status(exit_status, item_status);
  item_status = unit_test_check_vector_item(VectorObject, 10, 0.0L, "VectorObject");
  exit_status = unit_test_keep_status(exit_status, item_status);
  // Clear the used memory.
  vector_destroy(VectorObject);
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
  int result_status = unit_test_check_not_null(result1, "vector_add(a, b)");
  exit_status = unit_test_keep_status(exit_status, result_status);
  if (result1 == NULL) {
    // Nothing to print or to free.
    return EXIT_FAILURE;
  }
  vector_println(a);
  vector_println(b);
  vector_println(result1);
  // The sum of a = [4, 3] and b = [1, 2] is [5, 5].
  long double expected_values[] = {5.0L, 5.0L};
  int expected_count = sizeof(expected_values) / sizeof(expected_values[0]);
  for (int i = 0; i < expected_count; i++) {
    int item_status = unit_test_check_vector_item(result1, i, expected_values[i], "vector_add(a, b)");
    exit_status = unit_test_keep_status(exit_status, item_status);
  }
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
  int result_status = unit_test_check_not_null(result2, "vector_sub(a, b)");
  exit_status = unit_test_keep_status(exit_status, result_status);
  if (result2 == NULL) {
    // Nothing to print or to free.
    return EXIT_FAILURE;
  }
  vector_println(a);
  vector_println(b);
  vector_println(result2);
  // The difference of a = [4, 3] and b = [1, 2] is [3, 1].
  long double expected_values[] = {3.0L, 1.0L};
  int expected_count = sizeof(expected_values) / sizeof(expected_values[0]);
  for (int i = 0; i < expected_count; i++) {
    int item_status = unit_test_check_vector_item(result2, i, expected_values[i], "vector_sub(a, b)");
    exit_status = unit_test_keep_status(exit_status, item_status);
  }
  // Clear the used memory.
  vector_destroy(result2);
  // Return the exit status.
  return exit_status;
}

/**
 * Check the vector dot product of a = [4, 3] and b = [1, 2].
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
  // Multiply the two vectors.
  long double *scalar_result = vector_dot_product(a, b);
  int result_status = unit_test_check_not_null(scalar_result, "vector_dot_product(a, b)");
  exit_status = unit_test_keep_status(exit_status, result_status);
  if (scalar_result == NULL) {
    // Nothing to print or to free.
    return EXIT_FAILURE;
  }
  vector_println(a);
  vector_println(b);
  printf("Vector multiplication - Dot product result is: [%Lf]\n", *scalar_result);
  // The dot product of a = [4, 3] and b = [1, 2] is 4 * 1 + 3 * 2 = 10.
  long double scalar_value = *scalar_result;
  int value_status = unit_test_check_long_double(scalar_value, 10.0L, "vector_dot_product(a, b)");
  exit_status = unit_test_keep_status(exit_status, value_status);
  // Clear the used memory: the result is a malloc'ed value the test owns.
  free(scalar_result);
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
  int result_status = unit_test_check_not_null(result3, "vector_scalar_mul(4.5, a)");
  exit_status = unit_test_keep_status(exit_status, result_status);
  if (result3 == NULL) {
    // Nothing to print or to free.
    return EXIT_FAILURE;
  }
  vector_println(a);
  vector_println(result3);
  // a scaled by 4.5 is [4 * 4.5, 3 * 4.5] = [18, 13.5].
  long double expected_values[] = {18.0L, 13.5L};
  int expected_count = sizeof(expected_values) / sizeof(expected_values[0]);
  for (int i = 0; i < expected_count; i++) {
    int item_status = unit_test_check_vector_item(result3, i, expected_values[i], "vector_scalar_mul(4.5, a)");
    exit_status = unit_test_keep_status(exit_status, item_status);
  }
  // Clear the used memory.
  vector_destroy(result3);
  // Return the exit status.
  return exit_status;
}

/**
 * Check the concatenation of a = [4, 3] and b = [1, 2].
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
  int result_status = unit_test_check_not_null(result4, "vector_concatenate(a, b)");
  exit_status = unit_test_keep_status(exit_status, result_status);
  if (result4 == NULL) {
    // Nothing to print or to free.
    return EXIT_FAILURE;
  }
  vector_println(a);
  vector_println(b);
  vector_println(result4);
  // a followed by b is [4, 3, 1, 2].
  long double expected_values[] = {4.0L, 3.0L, 1.0L, 2.0L};
  int expected_count = sizeof(expected_values) / sizeof(expected_values[0]);
  for (int i = 0; i < expected_count; i++) {
    int item_status = unit_test_check_vector_item(result4, i, expected_values[i], "vector_concatenate(a, b)");
    exit_status = unit_test_keep_status(exit_status, item_status);
  }
  // Clear the used memory.
  vector_destroy(result4);
  // Return the exit status.
  return exit_status;
}

/**
 * Check the vector walk: every item of [1, 2, 3, 4, 5] cubed.
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int vector_tests_walk(void) {
  printf("------------ Vector Walk. ------------\n");
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  // Create the vector to walk.
  int capacity = 5;
  struct vector *result5 = vector_create(capacity);
  int result_status = unit_test_check_not_null(result5, "vector_create(5)");
  exit_status = unit_test_keep_status(exit_status, result_status);
  if (result5 == NULL) {
    // Nothing to fill, to walk or to free.
    return EXIT_FAILURE;
  }
  for (int i = 0; i < capacity; i++) {
    vector_setl(result5, i, (i + 1));
  }
  vector_println(result5);
  // Walk the vector with the cube callback.
  int walk_status = vector_walk(result5, &cube);
  int walk_check = unit_test_check_int(walk_status, 1, "vector_walk(result5, &cube) return value");
  exit_status = unit_test_keep_status(exit_status, walk_check);
  vector_println(result5);
  // The cube of [1, 2, 3, 4, 5] is [1, 8, 27, 64, 125].
  long double expected_values[] = {1.0L, 8.0L, 27.0L, 64.0L, 125.0L};
  int expected_count = sizeof(expected_values) / sizeof(expected_values[0]);
  for (int i = 0; i < expected_count; i++) {
    int item_status = unit_test_check_vector_item(result5, i, expected_values[i], "vector_walk(result5, &cube)");
    exit_status = unit_test_keep_status(exit_status, item_status);
  }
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
  int result_status = unit_test_check_not_null(result6, "vector_hadamard_product(a, b)");
  exit_status = unit_test_keep_status(exit_status, result_status);
  if (result6 == NULL) {
    // Nothing to print or to free.
    return EXIT_FAILURE;
  }
  vector_println(result6);
  // The Hadamard product of a = [4, 3] and b = [1, 2] is [4 * 1, 3 * 2] = [4, 6].
  long double expected_values[] = {4.0L, 6.0L};
  int expected_count = sizeof(expected_values) / sizeof(expected_values[0]);
  for (int i = 0; i < expected_count; i++) {
    int item_status = unit_test_check_vector_item(result6, i, expected_values[i], "vector_hadamard_product(a, b)");
    exit_status = unit_test_keep_status(exit_status, item_status);
  }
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
  int result_status = unit_test_check_not_null(result7, "vector_clone(a)");
  exit_status = unit_test_keep_status(exit_status, result_status);
  if (result7 == NULL) {
    // Nothing to print or to free.
    return EXIT_FAILURE;
  }
  vector_println(result7);
  // The clone of a = [4, 3] holds the same values.
  long double expected_values[] = {4.0L, 3.0L};
  int expected_count = sizeof(expected_values) / sizeof(expected_values[0]);
  for (int i = 0; i < expected_count; i++) {
    int item_status = unit_test_check_vector_item(result7, i, expected_values[i], "vector_clone(a)");
    exit_status = unit_test_keep_status(exit_status, item_status);
  }
  // Clear the used memory.
  vector_destroy(result7);
  // Return the exit status.
  return exit_status;
}

/**
 * Check that the two-operand vector operations return NULL on unfilled
 * vectors: a vector built with vector_create holds its capacity but no
 * values, so the first read of an operand fails. This runs the operations'
 * failure paths, so the leak checks verify that the results the operations
 * built are released there (#14).
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int vector_tests_binary_operations_unfilled_operands(void) {
  printf("------------ Vector binary operations on unfilled vectors. ------------\n");
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  // Created vectors hold their capacity but no values, so the operations fail
  // on their first read and must release the results they built.
  int capacity = 2;
  struct vector *unfilled_vector_a = vector_create(capacity);
  int create_status = unit_test_check_not_null(unfilled_vector_a, "vector_create(2)");
  exit_status = unit_test_keep_status(exit_status, create_status);
  struct vector *unfilled_vector_b = vector_create(capacity);
  create_status = unit_test_check_not_null(unfilled_vector_b, "vector_create(2)");
  exit_status = unit_test_keep_status(exit_status, create_status);
  if (unfilled_vector_a == NULL || unfilled_vector_b == NULL) {
    // A creation failed; free what exists and fail the suite.
    vector_destroy(unfilled_vector_a);
    vector_destroy(unfilled_vector_b);
    return exit_status;
  }
  // The add must fail on the first unread value and return NULL.
  struct vector *sum = vector_add(unfilled_vector_a, unfilled_vector_b);
  if (sum != NULL) {
    printf("[Failed] vector_add(unfilled_vector_a, unfilled_vector_b) returned a vector instead of NULL.\n");
    vector_destroy(sum);
    vector_destroy(unfilled_vector_a);
    vector_destroy(unfilled_vector_b);
    return EXIT_FAILURE;
  }
  printf("[Passed] vector_add(unfilled_vector_a, unfilled_vector_b) is NULL on unfilled vectors.\n");
  // The subtraction must fail on the first unread value and return NULL.
  struct vector *difference = vector_sub(unfilled_vector_a, unfilled_vector_b);
  if (difference != NULL) {
    printf("[Failed] vector_sub(unfilled_vector_a, unfilled_vector_b) returned a vector instead of NULL.\n");
    vector_destroy(difference);
    vector_destroy(unfilled_vector_a);
    vector_destroy(unfilled_vector_b);
    return EXIT_FAILURE;
  }
  printf("[Passed] vector_sub(unfilled_vector_a, unfilled_vector_b) is NULL on unfilled vectors.\n");
  // The Hadamard product must fail on the first unread value and return NULL.
  struct vector *product = vector_hadamard_product(unfilled_vector_a, unfilled_vector_b);
  if (product != NULL) {
    printf("[Failed] vector_hadamard_product(unfilled_vector_a, unfilled_vector_b) returned a vector instead of NULL.\n");
    vector_destroy(product);
    vector_destroy(unfilled_vector_a);
    vector_destroy(unfilled_vector_b);
    return EXIT_FAILURE;
  }
  printf("[Passed] vector_hadamard_product(unfilled_vector_a, unfilled_vector_b) is NULL on unfilled vectors.\n");
  // Clear the used memory.
  vector_destroy(unfilled_vector_a);
  vector_destroy(unfilled_vector_b);
  // Return the exit status.
  return exit_status;
}

/**
 * Check that the scalar vector operations return NULL on an unfilled vector:
 * a vector built with vector_create holds its capacity but no values, so the
 * first read of the source fails. This runs the operations' failure paths, so
 * the leak checks verify that the results the operations built are released
 * there (#14).
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int vector_tests_scalar_operations_unfilled_source(void) {
  printf("------------ Vector scalar operations on an unfilled vector. ------------\n");
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  // A created vector holds its capacity but no values, so the operations fail
  // on their first read and must release the result they built.
  int capacity = 2;
  struct vector *unfilled_vector = vector_create(capacity);
  int create_status = unit_test_check_not_null(unfilled_vector, "vector_create(2)");
  exit_status = unit_test_keep_status(exit_status, create_status);
  if (unfilled_vector == NULL) {
    // The creation failed; fail the suite.
    return exit_status;
  }
  // The scalar multiply must fail on the first unread value and return NULL.
  struct vector *scaled = vector_scalar_mul(4.5, unfilled_vector);
  if (scaled != NULL) {
    printf("[Failed] vector_scalar_mul(4.5, unfilled_vector) returned a vector instead of NULL.\n");
    vector_destroy(scaled);
    vector_destroy(unfilled_vector);
    return EXIT_FAILURE;
  }
  printf("[Passed] vector_scalar_mul(4.5, unfilled_vector) is NULL on an unfilled vector.\n");
  // The scalar subtraction must fail on the first unread value and return NULL.
  struct vector *subtracted = vector_scalar_sub(4.5, unfilled_vector);
  if (subtracted != NULL) {
    printf("[Failed] vector_scalar_sub(4.5, unfilled_vector) returned a vector instead of NULL.\n");
    vector_destroy(subtracted);
    vector_destroy(unfilled_vector);
    return EXIT_FAILURE;
  }
  printf("[Passed] vector_scalar_sub(4.5, unfilled_vector) is NULL on an unfilled vector.\n");
  // Clear the used memory.
  vector_destroy(unfilled_vector);
  // Return the exit status.
  return exit_status;
}

/**
 * Check the random vectors: three vectors of random values in [RANDOM_MIN, RANDOM_MAX].
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int vector_tests_create_random(void) {
  printf("------------ Vector Create Random. ------------\n");
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  // The three vectors hold five items each.
  int capacity = 5;
  // Seed the random number generator with the current time.
  time_t current_time = time(NULL);
  srand((unsigned int)current_time);
  // Create the three random vectors.
  struct vector *vector_p = vector_create_random(capacity, RANDOM_MIN, RANDOM_MAX);
  int create_status = unit_test_check_not_null(vector_p, "vector_create_random(5, 0.1, 1.0)");
  exit_status = unit_test_keep_status(exit_status, create_status);
  struct vector *vector_q = vector_create_random(capacity, RANDOM_MIN, RANDOM_MAX);
  create_status = unit_test_check_not_null(vector_q, "vector_create_random(5, 0.1, 1.0)");
  exit_status = unit_test_keep_status(exit_status, create_status);
  struct vector *vector_r = vector_create_random(capacity, RANDOM_MIN, RANDOM_MAX);
  create_status = unit_test_check_not_null(vector_r, "vector_create_random(5, 0.1, 1.0)");
  exit_status = unit_test_keep_status(exit_status, create_status);
  if (vector_p == NULL || vector_q == NULL || vector_r == NULL) {
    // Free the vectors that exist and stop.
    vector_destroy(vector_p);
    vector_destroy(vector_q);
    vector_destroy(vector_r);
    return exit_status;
  }
  vector_println(vector_p);
  vector_println(vector_q);
  vector_println(vector_r);
  // Every item must hold the range the vectors were created with.
  struct vector *random_vectors[] = {vector_p, vector_q, vector_r};
  for (int n = 0; n < 3; n++) {
    struct vector *random_vector = random_vectors[n];
    for (int i = 0; i < capacity; i++) {
      int item_status = unit_test_check_vector_item_in_range(random_vector, i, RANDOM_MIN, RANDOM_MAX, "vector_create_random(5, 0.1, 1.0)");
      exit_status = unit_test_keep_status(exit_status, item_status);
    }
  }
  // Clear the used memory.
  vector_destroy(vector_p);
  vector_destroy(vector_q);
  vector_destroy(vector_r);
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
  int create_status = unit_test_check_not_null(a, "vector_create(2)");
  exit_status = unit_test_keep_status(exit_status, create_status);
  // Fill in the vectors.
  vector_setl(a, 0, 4);
  vector_setl(a, 1, 3);
  struct vector *b = vector_create(capacity);
  create_status = unit_test_check_not_null(b, "vector_create(2)");
  exit_status = unit_test_keep_status(exit_status, create_status);
  vector_setl(b, 0, 1);
  vector_setl(b, 1, 2);
  if (a == NULL || b == NULL) {
    // Every operation section needs both vectors; free what exists and fail.
    vector_destroy(a);
    vector_destroy(b);
    return EXIT_FAILURE;
  }
  // Run the operation sections.
  section_status = vector_tests_addition(a, b);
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
  section_status = vector_tests_binary_operations_unfilled_operands();
  exit_status = unit_test_keep_status(exit_status, section_status);
  section_status = vector_tests_scalar_operations_unfilled_source();
  exit_status = unit_test_keep_status(exit_status, section_status);
  section_status = vector_tests_create_random();
  exit_status = unit_test_keep_status(exit_status, section_status);
  // Clear the used memory.
  vector_destroy(a);
  vector_destroy(b);
  // Return the exit status of every check.
  return exit_status;
}
