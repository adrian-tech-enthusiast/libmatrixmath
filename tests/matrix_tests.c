#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "../include/matrixmath.h"
#include "matrix_tests.h"
#include "unit_test_checks.h"

/**
 * The range the random matrices are created with.
 */
#define RANDOM_MIN 0.1L
#define RANDOM_MAX 1.0L

/**
 * Say whether any of the nested-operations objects is missing.
 *
 * @param struct vector *vector_a
 *   The vector of the nested section, NULL when it is missing.
 * @param struct matrix *matrix_i
 *   The first matrix of the nested section, NULL when it is missing.
 * @param struct matrix *matrix_j
 *   The second matrix of the nested section, NULL when it is missing.
 * @param struct matrix *matrix_k
 *   The third matrix of the nested section, NULL when it is missing.
 *
 * @return int
 *   Returns 1 when any object is missing, otherwise 0.
 */
static int matrix_tests_nested_objects_missing(struct vector *vector_a, struct matrix *matrix_i, struct matrix *matrix_j, struct matrix *matrix_k) {
  if (vector_a == NULL || matrix_i == NULL || matrix_j == NULL || matrix_k == NULL) {
    return 1;
  }
  return 0;
}

/**
 * Free the objects of the nested section; the destroy functions accept NULL.
 *
 * @param struct vector *vector_a
 *   The vector of the nested section.
 * @param struct matrix *matrix_i
 *   The first matrix of the nested section.
 * @param struct matrix *matrix_j
 *   The second matrix of the nested section.
 * @param struct matrix *matrix_k
 *   The third matrix of the nested section.
 * @param struct matrix *matrix_l
 *   The product matrix of the nested section.
 * @param struct matrix *matrix_m
 *   The sum matrix of the nested section.
 */
static void matrix_tests_nested_destroy(struct vector *vector_a, struct matrix *matrix_i, struct matrix *matrix_j, struct matrix *matrix_k, struct matrix *matrix_l, struct matrix *matrix_m) {
  vector_destroy(vector_a);
  matrix_destroy(matrix_i);
  matrix_destroy(matrix_j);
  matrix_destroy(matrix_k);
  matrix_destroy(matrix_l);
  matrix_destroy(matrix_m);
}

/**
 * Fill the nested-section vector with the values 1 to 6; the set function
 * ignores a missing vector.
 *
 * @param struct vector *vector
 *   The vector of the nested section.
 */
static void matrix_tests_nested_fill(struct vector *vector) {
  for (int i = 0; i < 6; i++) {
    vector_setl(vector, i, (i + 1));
  }
}

/**
 * Print the nested-section objects and check the product and the sum against
 * the known answers: matrix_l holds matrix_i times matrix_j and matrix_m
 * holds matrix_l plus matrix_k.
 *
 * @param struct matrix *matrix_i
 *   The first factor matrix.
 * @param struct matrix *matrix_j
 *   The second factor matrix.
 * @param struct matrix *matrix_k
 *   The addend matrix.
 * @param struct matrix *matrix_l
 *   The product matrix to check.
 * @param struct matrix *matrix_m
 *   The sum matrix to check.
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int matrix_tests_nested_check(struct matrix *matrix_i, struct matrix *matrix_j, struct matrix *matrix_k, struct matrix *matrix_l, struct matrix *matrix_m) {
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  matrix_print(matrix_i);
  matrix_print(matrix_j);
  matrix_print(matrix_k);
  matrix_print(matrix_l);
  matrix_print(matrix_m);
  // matrix_l is matrix_i times matrix_j, a column vector: row 0 is
  // 0 * 1 + 0 * 2 + 0 * 3 + 0 * 4 + 0 * 5 + (-1) * 6 = -6, row 1 is
  // 5 * 1 + 6 * 2 + 7 * 3 + 8 * 4 + 9 * 5 + 10 * 6 = 175 and row 2 is
  // 3 * 1 + 4 * 2 + 5 * 3 + 6 * 4 + 7 * 5 + 8 * 6 = 133.
  long double expected_products[] = {-6.0L, 175.0L, 133.0L};
  // matrix_m is matrix_l plus matrix_k: [-6 + 1, 175 + 2, 133 + 3].
  long double expected_sums[] = {-5.0L, 177.0L, 136.0L};
  for (int j = 0; j < 3; j++) {
    int product_status_item = unit_test_check_matrix_item(matrix_l, j, 0, expected_products[j], "matrix_mul(matrix_i, matrix_j)");
    exit_status = unit_test_keep_status(exit_status, product_status_item);
    int sum_status_item = unit_test_check_matrix_item(matrix_m, j, 0, expected_sums[j], "matrix_add(matrix_l, matrix_k)");
    exit_status = unit_test_keep_status(exit_status, sum_status_item);
  }
  // Return the exit status.
  return exit_status;
}

/**
 * Check the matrix setters and getters: two matrices built from arrays.
 *
 * @param struct matrix *matrix_a
 *   The first matrix, built from array_a.
 * @param struct matrix *matrix_b
 *   The second matrix, built from array_b.
 * @param long double *array_a
 *   The source array of the first matrix, row on row.
 * @param long double *array_b
 *   The source array of the second matrix, row on row.
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int matrix_tests_setters_and_getters(struct matrix *matrix_a, struct matrix *matrix_b, long double *array_a, long double *array_b) {
  printf("------------ Matrix setters and getters. ------------\n");
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  // Print the Matrix.
  matrix_print(matrix_a);
  matrix_print(matrix_b);
  // Every item must hold the value of its place in the source array; the
  // rows hold three columns each.
  for (int j = 0; j < 3; j++) {
    for (int k = 0; k < 3; k++) {
      long double expected_value = array_a[(j * 3) + k];
      int item_status = unit_test_check_matrix_item(matrix_a, j, k, expected_value, "matrix_from_array(array_a, 3, 3)");
      exit_status = unit_test_keep_status(exit_status, item_status);
    }
  }
  for (int j = 0; j < 3; j++) {
    for (int k = 0; k < 3; k++) {
      long double expected_value = array_b[(j * 3) + k];
      int item_status = unit_test_check_matrix_item(matrix_b, j, k, expected_value, "matrix_from_array(array_b, 3, 3)");
      exit_status = unit_test_keep_status(exit_status, item_status);
    }
  }
  // Return the exit status.
  return exit_status;
}

/**
 * Check the multiplication of matrix_a by the scalar 4.5: matrix_scalar_mul
 * returns the scaled matrix and matrix_scalar_mul_dest scales matrix_a in
 * place.
 *
 * @param struct matrix *matrix_a
 *   The matrix to multiply.
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int matrix_tests_scalar_multiplication(struct matrix *matrix_a) {
  printf("------------ Matrix multiplication by a scalar[4.5]. ------------\n");
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  // matrix_a scaled by 4.5: each item of the source array times 4.5, e.g.
  // 4.5 * 1 = 4.5, 4.5 * 7 = 31.5 and 4.5 * 11 = 49.5.
  long double expected_values[] = {4.5L, 9.0L, 13.5L, 22.5L, 27.0L, 31.5L, 40.5L, 45.0L, 49.5L};
  int expected_count = sizeof(expected_values) / sizeof(expected_values[0]);
  // The variant that returns the scaled matrix; it leaves matrix_a alone.
  struct matrix *scaled_matrix = matrix_scalar_mul(4.5, matrix_a);
  int result_status = unit_test_check_not_null(scaled_matrix, "matrix_scalar_mul(4.5, matrix_a)");
  exit_status = unit_test_keep_status(exit_status, result_status);
  if (scaled_matrix == NULL) {
    // Nothing to print or to free.
    return EXIT_FAILURE;
  }
  matrix_print(scaled_matrix);
  // Every item of the result must hold the scaled value; the rows hold three
  // columns each.
  for (int i = 0; i < expected_count; i++) {
    int row = i / 3;
    int column = i % 3;
    int item_status = unit_test_check_matrix_item(scaled_matrix, row, column, expected_values[i], "matrix_scalar_mul(4.5, matrix_a)");
    exit_status = unit_test_keep_status(exit_status, item_status);
  }
  // Clear the used memory: the test owns the returned matrix.
  matrix_destroy(scaled_matrix);
  // The variant that scales the matrix in place; it returns 0 when it
  // succeeded.
  int scale_status = matrix_scalar_mul_dest(4.5, matrix_a, matrix_a);
  int status_check = unit_test_check_int(scale_status, 0, "matrix_scalar_mul_dest(4.5, matrix_a, matrix_a) return value");
  exit_status = unit_test_keep_status(exit_status, status_check);
  matrix_print(matrix_a);
  // Every item of the scaled matrix must hold the same value as the returned
  // one; the rows hold three columns each.
  for (int i = 0; i < expected_count; i++) {
    int row = i / 3;
    int column = i % 3;
    int item_status = unit_test_check_matrix_item(matrix_a, row, column, expected_values[i], "matrix_scalar_mul_dest(4.5, matrix_a, matrix_a)");
    exit_status = unit_test_keep_status(exit_status, item_status);
  }
  // Return the exit status.
  return exit_status;
}

/**
 * Check that matrix_scalar_mul returns NULL on a source matrix whose values
 * were never set: a matrix built with matrix_create holds its rows but no
 * values, so the first read of the source fails. This runs the function's
 * failure path, so the leak checks verify that the result the function built
 * is released there (#13).
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int matrix_tests_scalar_multiplication_unfilled_source(void) {
  printf("------------ Matrix multiplication by a scalar on an unfilled matrix. ------------\n");
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  // A created matrix holds its rows but no values, so the scalar multiply
  // fails on its first read and must release the result it built.
  struct matrix *unfilled_matrix = matrix_create(3, 3);
  int create_status = unit_test_check_not_null(unfilled_matrix, "matrix_create(3, 3)");
  exit_status = unit_test_keep_status(exit_status, create_status);
  if (unfilled_matrix == NULL) {
    // Nothing to multiply or to free.
    return exit_status;
  }
  // The multiply must fail on the first unread value and return NULL.
  struct matrix *scaled_matrix = matrix_scalar_mul(4.5, unfilled_matrix);
  if (scaled_matrix != NULL) {
    printf("[Failed] matrix_scalar_mul(4.5, unfilled_matrix) returned a matrix instead of NULL.\n");
    matrix_destroy(scaled_matrix);
    return EXIT_FAILURE;
  }
  printf("[Passed] matrix_scalar_mul(4.5, unfilled_matrix) is NULL on an unfilled source matrix.\n");
  // Clear the used memory.
  matrix_destroy(unfilled_matrix);
  // Return the exit status.
  return exit_status;
}

/**
 * Check the matrix addition and the subtraction that follows it: matrix_c
 * is matrix_a plus matrix_b, and matrix_d is matrix_c minus matrix_b, so
 * matrix_d holds the scaled matrix_a again.
 *
 * @param struct matrix *matrix_a
 *   The first matrix of the addition, the one scaled by 4.5.
 * @param struct matrix *matrix_b
 *   The second matrix of the addition.
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int matrix_tests_addition_and_subtraction(struct matrix *matrix_a, struct matrix *matrix_b) {
  printf("------------ Matrix addition. ------------\n");
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  // Test Matrix addition.
  struct matrix *matrix_c = matrix_add(matrix_a, matrix_b);
  int result_status = unit_test_check_not_null(matrix_c, "matrix_add(matrix_a, matrix_b)");
  exit_status = unit_test_keep_status(exit_status, result_status);
  if (matrix_c == NULL) {
    // Nothing to print or to free.
    return EXIT_FAILURE;
  }
  matrix_print(matrix_c);
  // Every item must hold the sum of the two operands; the rows hold three
  // columns each.
  for (int j = 0; j < 3; j++) {
    for (int k = 0; k < 3; k++) {
      long double *value_a = matrix_getl(matrix_a, j, k);
      long double *value_b = matrix_getl(matrix_b, j, k);
      long double expected_sum = *value_a + *value_b;
      int item_status = unit_test_check_matrix_item(matrix_c, j, k, expected_sum, "matrix_add(matrix_a, matrix_b)");
      exit_status = unit_test_keep_status(exit_status, item_status);
    }
  }
  printf("------------ Matrix subtraction. ------------\n");
  // Test Matrix subtraction.
  struct matrix *matrix_d = matrix_sub(matrix_c, matrix_b);
  result_status = unit_test_check_not_null(matrix_d, "matrix_sub(matrix_c, matrix_b)");
  exit_status = unit_test_keep_status(exit_status, result_status);
  if (matrix_d == NULL) {
    // Free the sum and stop.
    matrix_destroy(matrix_c);
    return EXIT_FAILURE;
  }
  matrix_print(matrix_d);
  // Every item must hold the difference of the two operands.
  for (int j = 0; j < 3; j++) {
    for (int k = 0; k < 3; k++) {
      long double *value_c = matrix_getl(matrix_c, j, k);
      long double *value_b = matrix_getl(matrix_b, j, k);
      long double expected_difference = *value_c - *value_b;
      int item_status = unit_test_check_matrix_item(matrix_d, j, k, expected_difference, "matrix_sub(matrix_c, matrix_b)");
      exit_status = unit_test_keep_status(exit_status, item_status);
    }
  }
  // Clear the used memory.
  matrix_destroy(matrix_c);
  matrix_destroy(matrix_d);
  // Return the exit status.
  return exit_status;
}

/**
 * Check that matrix_add() and matrix_sub() return NULL on source matrices
 * whose values were never set: a matrix built with matrix_create holds its
 * rows but no values, so the first read of a source fails. This runs the two
 * functions' failure paths, so the leak checks verify that the results the
 * functions built are released there (#14).
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int matrix_tests_addition_and_subtraction_unfilled_operands(void) {
  printf("------------ Matrix addition and subtraction on unfilled matrices. ------------\n");
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  // Created matrices hold their rows but no values, so the operations fail on
  // their first read and must release the results they built.
  int rows = 3;
  int columns = 3;
  struct matrix *unfilled_matrix_a = matrix_create(rows, columns);
  int create_status = unit_test_check_not_null(unfilled_matrix_a, "matrix_create(3, 3)");
  exit_status = unit_test_keep_status(exit_status, create_status);
  struct matrix *unfilled_matrix_b = matrix_create(rows, columns);
  create_status = unit_test_check_not_null(unfilled_matrix_b, "matrix_create(3, 3)");
  exit_status = unit_test_keep_status(exit_status, create_status);
  if (unfilled_matrix_a == NULL || unfilled_matrix_b == NULL) {
    // A creation failed; free what exists and fail the suite.
    matrix_destroy(unfilled_matrix_a);
    matrix_destroy(unfilled_matrix_b);
    return exit_status;
  }
  // The add must fail on the first unread value and return NULL.
  struct matrix *sum = matrix_add(unfilled_matrix_a, unfilled_matrix_b);
  if (sum != NULL) {
    printf("[Failed] matrix_add(unfilled_matrix_a, unfilled_matrix_b) returned a matrix instead of NULL.\n");
    matrix_destroy(sum);
    matrix_destroy(unfilled_matrix_a);
    matrix_destroy(unfilled_matrix_b);
    return EXIT_FAILURE;
  }
  printf("[Passed] matrix_add(unfilled_matrix_a, unfilled_matrix_b) is NULL on unfilled matrices.\n");
  // The subtraction must fail on the first unread value and return NULL.
  struct matrix *difference = matrix_sub(unfilled_matrix_a, unfilled_matrix_b);
  if (difference != NULL) {
    printf("[Failed] matrix_sub(unfilled_matrix_a, unfilled_matrix_b) returned a matrix instead of NULL.\n");
    matrix_destroy(difference);
    matrix_destroy(unfilled_matrix_a);
    matrix_destroy(unfilled_matrix_b);
    return EXIT_FAILURE;
  }
  printf("[Passed] matrix_sub(unfilled_matrix_a, unfilled_matrix_b) is NULL on unfilled matrices.\n");
  // Clear the used memory.
  matrix_destroy(unfilled_matrix_a);
  matrix_destroy(unfilled_matrix_b);
  // Return the exit status.
  return exit_status;
}

/**
 * Check the matrix multiplication of a 2x2 by a 2x3 matrix.
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int matrix_tests_multiplication(void) {
  printf("------------ Matrix multiplication. ------------\n");
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  // Test Matrix multiplication.
  long double array_e[2][2] = {
      {1, 1},
      {2, 2}};
  long double array_f[2][3] = {
      {1, 1, 1},
      {2, 2, 2}};
  struct matrix *matrix_e = matrix_from_array(&array_e[0][0], 2, 2);
  int create_status = unit_test_check_not_null(matrix_e, "matrix_from_array(array_e, 2, 2)");
  exit_status = unit_test_keep_status(exit_status, create_status);
  struct matrix *matrix_f = matrix_from_array(&array_f[0][0], 2, 3);
  create_status = unit_test_check_not_null(matrix_f, "matrix_from_array(array_f, 2, 3)");
  exit_status = unit_test_keep_status(exit_status, create_status);
  if (matrix_e == NULL || matrix_f == NULL) {
    // Free the matrices that exist and stop.
    matrix_destroy(matrix_e);
    matrix_destroy(matrix_f);
    return exit_status;
  }
  matrix_print(matrix_e);
  matrix_print(matrix_f);
  struct matrix *matrix_g = matrix_mul(matrix_e, matrix_f);
  create_status = unit_test_check_not_null(matrix_g, "matrix_mul(matrix_e, matrix_f)");
  exit_status = unit_test_keep_status(exit_status, create_status);
  if (matrix_g == NULL) {
    // Free the operands and stop.
    matrix_destroy(matrix_e);
    matrix_destroy(matrix_f);
    return exit_status;
  }
  matrix_print(matrix_g);
  // e times f: row 0 of the product is 1 * 1 + 1 * 2 = 3 in every column
  // and row 1 is 2 * 1 + 2 * 2 = 6; the product has three columns.
  long double expected_values[] = {3.0L, 3.0L, 3.0L, 6.0L, 6.0L, 6.0L};
  int expected_count = sizeof(expected_values) / sizeof(expected_values[0]);
  for (int i = 0; i < expected_count; i++) {
    int row = i / 3;
    int column = i % 3;
    int item_status = unit_test_check_matrix_item(matrix_g, row, column, expected_values[i], "matrix_mul(matrix_e, matrix_f)");
    exit_status = unit_test_keep_status(exit_status, item_status);
  }
  // Clear the used memory.
  matrix_destroy(matrix_e);
  matrix_destroy(matrix_f);
  matrix_destroy(matrix_g);
  // Return the exit status.
  return exit_status;
}

/**
 * Check the multiplication of the scaled matrix_a by matrix_b, both 3x3.
 *
 * @param struct matrix *matrix_a
 *   The first matrix, the one scaled by 4.5.
 * @param struct matrix *matrix_b
 *   The second matrix.
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int matrix_tests_square_multiplication(struct matrix *matrix_a, struct matrix *matrix_b) {
  printf("-------------------------------------------\n");
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  matrix_print(matrix_a);
  matrix_print(matrix_b);
  struct matrix *matrix_h = matrix_mul(matrix_a, matrix_b);
  int result_status = unit_test_check_not_null(matrix_h, "matrix_mul(matrix_a, matrix_b)");
  exit_status = unit_test_keep_status(exit_status, result_status);
  if (matrix_h == NULL) {
    // Nothing to print or to free.
    return EXIT_FAILURE;
  }
  matrix_print(matrix_h);
  // matrix_a times matrix_b: item (0, 0) is 4.5 * 12 + 9 * 45 + 13.5 * 9 =
  // 580.5 and item (2, 2) is 40.5 * 3 + 45 * 9 + 49.5 * 11 = 1071; the
  // table follows the rows of the product.
  long double expected_values[] = {580.5L, 211.5L, 243.0L, 1768.5L, 769.5L, 657.0L, 2956.5L, 1327.5L, 1071.0L};
  int expected_count = sizeof(expected_values) / sizeof(expected_values[0]);
  for (int i = 0; i < expected_count; i++) {
    int row = i / 3;
    int column = i % 3;
    int item_status = unit_test_check_matrix_item(matrix_h, row, column, expected_values[i], "matrix_mul(matrix_a, matrix_b)");
    exit_status = unit_test_keep_status(exit_status, item_status);
  }
  // Clear the used memory.
  matrix_destroy(matrix_h);
  // Return the exit status.
  return exit_status;
}

/**
 * Check the multiplication of a matrix by a vector.
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int matrix_tests_matrix_by_vector(void) {
  printf("------------ Matrix by vector multiplication. ------------\n");
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  // Test Matrix by vector multiplication.
  long double array_n[3][6] = {
      {1, 1, 1, 1, 1, 1},
      {2, 2, 2, 2, 2, 2},
      {3, 3, 3, 3, 3, 3}};
  struct matrix *matrix_n = matrix_from_array(&array_n[0][0], 3, 6);
  int create_status = unit_test_check_not_null(matrix_n, "matrix_from_array(array_n, 3, 6)");
  exit_status = unit_test_keep_status(exit_status, create_status);
  if (matrix_n == NULL) {
    // Nothing to create or to free.
    return exit_status;
  }
  struct vector *vector_n = vector_create(6);
  create_status = unit_test_check_not_null(vector_n, "vector_create(6)");
  exit_status = unit_test_keep_status(exit_status, create_status);
  if (vector_n == NULL) {
    // Free the matrix and stop.
    matrix_destroy(matrix_n);
    return exit_status;
  }
  for (int i = 0; i < 6; i++) {
    vector_setl(vector_n, i, (i + 1));
  }
  matrix_print(matrix_n);
  vector_println(vector_n);
  struct vector *vector_o = matrix_mul_vector(matrix_n, vector_n);
  create_status = unit_test_check_not_null(vector_o, "matrix_mul_vector(matrix_n, vector_n)");
  exit_status = unit_test_keep_status(exit_status, create_status);
  if (vector_o == NULL) {
    // Free the operands and stop.
    matrix_destroy(matrix_n);
    vector_destroy(vector_n);
    return exit_status;
  }
  vector_println(vector_o);
  // Every row of matrix_n is constant, row j holding j + 1, and the items of
  // vector_n sum to 21, so row j of the product is (j + 1) * 21.
  long double expected_values[] = {21.0L, 42.0L, 63.0L};
  int expected_count = sizeof(expected_values) / sizeof(expected_values[0]);
  for (int i = 0; i < expected_count; i++) {
    int item_status = unit_test_check_vector_item(vector_o, i, expected_values[i], "matrix_mul_vector(matrix_n, vector_n)");
    exit_status = unit_test_keep_status(exit_status, item_status);
  }
  // Clear the used memory.
  matrix_destroy(matrix_n);
  vector_destroy(vector_n);
  vector_destroy(vector_o);
  // Return the exit status.
  return exit_status;
}

/**
 * Check the nested matrix and vector operations: the product of matrix_i and
 * matrix_j, plus matrix_k.
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int matrix_tests_nested_operations(void) {
  printf("------------ Matrix and Vector Nested Operations. ------------\n");
  // Keep the exit status of every check; every object starts missing.
  int exit_status = EXIT_SUCCESS;
  struct vector *vector_a = NULL;
  struct matrix *matrix_i = NULL;
  struct matrix *matrix_j = NULL;
  struct matrix *matrix_k = NULL;
  struct matrix *matrix_l = NULL;
  struct matrix *matrix_m = NULL;
  // Test Matix and Vector Nested Operations.
  vector_a = vector_create(6);
  int create_status = unit_test_check_not_null(vector_a, "vector_create(6)");
  exit_status = unit_test_keep_status(exit_status, create_status);
  matrix_tests_nested_fill(vector_a);
  long double array_i[3][6] = {
      {0, 0, 0, 0, 0, -1},
      {5, 6, 7, 8, 9, 10},
      {3, 4, 5, 6, 7, 8}};
  long double array_j[6] = {1, 2, 3, 4, 5, 6};
  long double array_k[3] = {1, 2, 3};
  matrix_i = matrix_from_array(&array_i[0][0], 3, 6);
  matrix_j = matrix_from_array(array_j, 6, 1);
  matrix_k = matrix_from_array(array_k, 3, 1);
  if (matrix_tests_nested_objects_missing(vector_a, matrix_i, matrix_j, matrix_k)) {
    // A creation failed; free the objects that exist and fail the suite.
    printf("[Failed] a nested-operations object is missing.\n");
    matrix_tests_nested_destroy(vector_a, matrix_i, matrix_j, matrix_k, NULL, NULL);
    return EXIT_FAILURE;
  }
  matrix_l = matrix_mul(matrix_i, matrix_j);
  int product_status = unit_test_check_not_null(matrix_l, "matrix_mul(matrix_i, matrix_j)");
  exit_status = unit_test_keep_status(exit_status, product_status);
  if (matrix_l != NULL) {
    matrix_m = matrix_add(matrix_l, matrix_k);
    int sum_status = unit_test_check_not_null(matrix_m, "matrix_add(matrix_l, matrix_k)");
    exit_status = unit_test_keep_status(exit_status, sum_status);
  }
  if (matrix_l == NULL || matrix_m == NULL) {
    // Free the objects that exist and stop.
    matrix_tests_nested_destroy(vector_a, matrix_i, matrix_j, matrix_k, matrix_l, matrix_m);
    return exit_status;
  }
  // Check the results against the known answers.
  int check_status = matrix_tests_nested_check(matrix_i, matrix_j, matrix_k, matrix_l, matrix_m);
  exit_status = unit_test_keep_status(exit_status, check_status);
  // Clear the used memory.
  matrix_tests_nested_destroy(vector_a, matrix_i, matrix_j, matrix_k, matrix_l, matrix_m);
  // Return the exit status.
  return exit_status;
}

/**
 * Check the random matrices: three 3x3 matrices of random values in
 * [RANDOM_MIN, RANDOM_MAX].
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int matrix_tests_create_random(void) {
  printf("------------ Matrix Create Random. ------------\n");
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  // The three matrices hold three rows of three columns.
  int rows = 3;
  int columns = 3;
  // Seed the random number generator with the current time.
  time_t current_time = time(NULL);
  srand((unsigned int)current_time);
  // Create the three random matrices.
  struct matrix *matrix_p = matrix_create_random(rows, columns, RANDOM_MIN, RANDOM_MAX);
  int create_status = unit_test_check_not_null(matrix_p, "matrix_create_random(3, 3, 0.1, 1.0)");
  exit_status = unit_test_keep_status(exit_status, create_status);
  struct matrix *matrix_q = matrix_create_random(rows, columns, RANDOM_MIN, RANDOM_MAX);
  create_status = unit_test_check_not_null(matrix_q, "matrix_create_random(3, 3, 0.1, 1.0)");
  exit_status = unit_test_keep_status(exit_status, create_status);
  struct matrix *matrix_r = matrix_create_random(rows, columns, RANDOM_MIN, RANDOM_MAX);
  create_status = unit_test_check_not_null(matrix_r, "matrix_create_random(3, 3, 0.1, 1.0)");
  exit_status = unit_test_keep_status(exit_status, create_status);
  if (matrix_p == NULL || matrix_q == NULL || matrix_r == NULL) {
    // Free the matrices that exist and stop.
    matrix_destroy(matrix_p);
    matrix_destroy(matrix_q);
    matrix_destroy(matrix_r);
    return exit_status;
  }
  matrix_print(matrix_p);
  matrix_print(matrix_q);
  matrix_print(matrix_r);
  // Every item must hold the range the matrices were created with.
  struct matrix *random_matrices[] = {matrix_p, matrix_q, matrix_r};
  for (int n = 0; n < 3; n++) {
    struct matrix *random_matrix = random_matrices[n];
    for (int j = 0; j < rows; j++) {
      for (int k = 0; k < columns; k++) {
        int item_status = unit_test_check_matrix_item_in_range(random_matrix, j, k, RANDOM_MIN, RANDOM_MAX, "matrix_create_random(3, 3, 0.1, 1.0)");
        exit_status = unit_test_keep_status(exit_status, item_status);
      }
    }
  }
  // Clear the used memory.
  matrix_destroy(matrix_p);
  matrix_destroy(matrix_q);
  matrix_destroy(matrix_r);
  // Return the exit status.
  return exit_status;
}

/**
 * Main controller function.
 *
 * @return int
 *   The constant that represent the exit status.
 */
int matrix_tests(void) {
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  // Create two matrixes of 3 * 3 elements from arrays.
  int rows = 3;
  int columns = 3;

  long double array_a[3][3] = {
      {1, 2, 3},
      {5, 6, 7},
      {9, 10, 11}};
  struct matrix *matrix_a = matrix_from_array(&array_a[0][0], rows, columns);
  int create_status = unit_test_check_not_null(matrix_a, "matrix_from_array(array_a, 3, 3)");
  exit_status = unit_test_keep_status(exit_status, create_status);

  long double array_b[3][3] = {
      {12, 20, 3},
      {45, 6, 9},
      {9, 5, 11}};
  struct matrix *matrix_b = matrix_from_array(&array_b[0][0], rows, columns);
  create_status = unit_test_check_not_null(matrix_b, "matrix_from_array(array_b, 3, 3)");
  exit_status = unit_test_keep_status(exit_status, create_status);
  if (matrix_a == NULL || matrix_b == NULL) {
    // Every section needs both matrices; free what exists and fail.
    matrix_destroy(matrix_a);
    matrix_destroy(matrix_b);
    return EXIT_FAILURE;
  }

  // Run the sections.
  int section_status = matrix_tests_setters_and_getters(matrix_a, matrix_b, &array_a[0][0], &array_b[0][0]);
  exit_status = unit_test_keep_status(exit_status, section_status);
  section_status = matrix_tests_scalar_multiplication(matrix_a);
  exit_status = unit_test_keep_status(exit_status, section_status);
  section_status = matrix_tests_scalar_multiplication_unfilled_source();
  exit_status = unit_test_keep_status(exit_status, section_status);
  section_status = matrix_tests_addition_and_subtraction(matrix_a, matrix_b);
  exit_status = unit_test_keep_status(exit_status, section_status);
  section_status = matrix_tests_addition_and_subtraction_unfilled_operands();
  exit_status = unit_test_keep_status(exit_status, section_status);
  section_status = matrix_tests_multiplication();
  exit_status = unit_test_keep_status(exit_status, section_status);
  section_status = matrix_tests_square_multiplication(matrix_a, matrix_b);
  exit_status = unit_test_keep_status(exit_status, section_status);
  section_status = matrix_tests_matrix_by_vector();
  exit_status = unit_test_keep_status(exit_status, section_status);
  section_status = matrix_tests_nested_operations();
  exit_status = unit_test_keep_status(exit_status, section_status);
  section_status = matrix_tests_create_random();
  exit_status = unit_test_keep_status(exit_status, section_status);

  // Clear the used memory.
  matrix_destroy(matrix_a);
  matrix_destroy(matrix_b);

  // Return the exit status of every check.
  return exit_status;
}
