#include <float.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <test.h>
#include "../include/matrixmath.h"
#include "matrix_unit_tests.h"
#include "stub_generator.h"
#include "unit_test_checks.h"

/**
 * The range the random matrices are created with; with the stub generator the
 * random fills have the known answers the checks below expect.
 */
#define RANDOM_MIN 2.0
#define RANDOM_MAX 4.0

/**
 * The room for the name of a check of the limits of random values.
 */
#define LIMITS_LABEL_SIZE 160

/**
 * The size of the buffer that holds a boundary case's check label, built with
 * snprintf from the positions of the case; the longest label of the cases
 * below fits with room to spare.
 */
#define BOUNDARY_CASE_LABEL_SIZE 64

/**
 * The size of the buffer that holds a Cholesky case's check label, built with
 * snprintf from the case's value and position; the longest label of the
 * Cholesky cases below fits with room to spare.
 */
#define CHOLESKY_CASE_LABEL_SIZE 128

/**
 * Check that the matrix holds the expected values, row after row.
 *
 * @param struct matrix *object
 *   The matrix to read the items from.
 * @param int rows
 *   The number of rows of expected values.
 * @param int columns
 *   The number of columns of expected values, the row width.
 * @param const double *expected_values
 *   The expected value of each item, row after row.
 * @param const char *object_name
 *   The name of the checked matrix, for the report.
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int matrix_tests_check_items(struct matrix *object, int rows, int columns, const double *expected_values, const char *object_name) {
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  int item_count = rows * columns;
  for (int i = 0; i < item_count; i++) {
    int j = i / columns;
    int k = i % columns;
    int item_status = unit_test_check_matrix_item(object, j, k, expected_values[i], object_name);
    exit_status = unit_test_keep_status(exit_status, item_status);
  }
  // Return the exit status.
  return exit_status;
}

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
  double expected_products[] = {-6.0, 175.0, 133.0};
  // matrix_m is matrix_l plus matrix_k: [-6 + 1, 175 + 2, 133 + 3].
  double expected_sums[] = {-5.0, 177.0, 136.0};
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
 * @param double *array_a
 *   The source array of the first matrix, row on row.
 * @param double *array_b
 *   The source array of the second matrix, row on row.
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int matrix_tests_setters_and_getters(struct matrix *matrix_a, struct matrix *matrix_b, double *array_a, double *array_b) {
  printf("------------ Matrix setters and getters. ------------\n");
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  // Print the Matrix.
  matrix_print(matrix_a);
  matrix_print(matrix_b);
  // Every item must hold the value of its place in the source array; the
  // rows hold three columns each.
  int item_status = matrix_tests_check_items(matrix_a, 3, 3, array_a, "matrix_from_array(array_a, 3, 3)");
  exit_status = unit_test_keep_status(exit_status, item_status);
  item_status = matrix_tests_check_items(matrix_b, 3, 3, array_b, "matrix_from_array(array_b, 3, 3)");
  exit_status = unit_test_keep_status(exit_status, item_status);
  // A position outside the matrix gives no item.
  double *missing_item = matrix_get(matrix_a, 3, 0);
  int check_status = unit_test_report("matrix_get(matrix_a, 3, 0) past the rows", missing_item == NULL, "gives NULL");
  exit_status = unit_test_keep_status(exit_status, check_status);
  // Return the exit status.
  return exit_status;
}

/**
 * Check the multiplication of matrix_a by the scalar 4.5: matrix_scalar_mul
 * returns the scaled matrix and matrix_scalar_mul_dest scales matrix_a in
 * place, so the sections after this one see the scaled matrix_a.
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
  double expected_values[] = {4.5, 9.0, 13.5, 22.5, 27.0, 31.5, 40.5, 45.0, 49.5};
  // The variant that returns the scaled matrix; it leaves matrix_a alone.
  struct matrix *scaled_matrix = matrix_scalar_mul(4.5, matrix_a);
  int result_status = unit_test_report("matrix_scalar_mul(4.5, matrix_a)", scaled_matrix != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, result_status);
  if (scaled_matrix == NULL) {
    // Nothing to print or to free.
    return EXIT_FAILURE;
  }
  matrix_print(scaled_matrix);
  // Every item of the result must hold the scaled value; the rows hold three
  // columns each.
  int item_status = matrix_tests_check_items(scaled_matrix, 3, 3, expected_values, "matrix_scalar_mul(4.5, matrix_a)");
  exit_status = unit_test_keep_status(exit_status, item_status);
  // Clear the used memory: the test owns the returned matrix.
  matrix_destroy(scaled_matrix);
  // The variant that scales the matrix in place; it returns 0 when it
  // succeeded.
  int scale_status = matrix_scalar_mul_dest(4.5, matrix_a, matrix_a);
  int status_check = unit_test_value("matrix_scalar_mul_dest(4.5, matrix_a, matrix_a) return value", scale_status, 0, 0.0);
  exit_status = unit_test_keep_status(exit_status, status_check);
  matrix_print(matrix_a);
  // Every item of the scaled matrix must hold the same value as the returned
  // one; the rows hold three columns each.
  item_status = matrix_tests_check_items(matrix_a, 3, 3, expected_values, "matrix_scalar_mul_dest(4.5, matrix_a, matrix_a)");
  exit_status = unit_test_keep_status(exit_status, item_status);
  // Return the exit status.
  return exit_status;
}

/**
 * Check the multiplication of matrix_scalar_mul by 4.5 on a created but
 * unfilled matrix: matrix_create zeroes the values block (#16), so the scaled
 * matrix holds zeros, a known answer.
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int matrix_tests_scalar_multiplication_on_zero_matrix(void) {
  printf("------------ Matrix multiplication by a scalar on a zero matrix. ------------\n");
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  // The matrix was never filled; its storage reads as zeros.
  struct matrix *zero_matrix = matrix_create(3, 3);
  int create_status = unit_test_report("matrix_create(3, 3)", zero_matrix != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  if (zero_matrix == NULL) {
    // Nothing to multiply or to free.
    return exit_status;
  }
  // The zero matrix scaled by 4.5 holds zeros.
  struct matrix *scaled_matrix = matrix_scalar_mul(4.5, zero_matrix);
  create_status = unit_test_report("matrix_scalar_mul(4.5, zero_matrix)", scaled_matrix != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  if (scaled_matrix != NULL) {
    double expected_values[] = {0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0};
    int item_status = matrix_tests_check_items(scaled_matrix, 3, 3, expected_values, "matrix_scalar_mul(4.5, zero_matrix)");
    exit_status = unit_test_keep_status(exit_status, item_status);
    matrix_destroy(scaled_matrix);
  }
  // Clear the used memory.
  matrix_destroy(zero_matrix);
  // Return the exit status.
  return exit_status;
}
/**
 * Read one item of a matrix.
 *
 * @param struct matrix *object
 *   The matrix.
 * @param int j
 *   The row of the item.
 * @param int k
 *   The column of the item.
 *
 * @return double
 *   The item, or "not a number" when there is none: every check of a result that
 *   was computed from it fails then.
 */
static double matrix_tests_read_item(struct matrix *object, int j, int k) {
  double *item_value = matrix_get(object, j, k);
  if (item_value == NULL) {
    return NAN;
  }
  return *item_value;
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
  int result_status = unit_test_report("matrix_add(matrix_a, matrix_b)", matrix_c != NULL, "gives a result");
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
      double value_a = matrix_tests_read_item(matrix_a, j, k);
      double value_b = matrix_tests_read_item(matrix_b, j, k);
      double expected_sum = value_a + value_b;
      int item_status = unit_test_check_matrix_item(matrix_c, j, k, expected_sum, "matrix_add(matrix_a, matrix_b)");
      exit_status = unit_test_keep_status(exit_status, item_status);
    }
  }
  printf("------------ Matrix subtraction. ------------\n");
  // Test Matrix subtraction.
  struct matrix *matrix_d = matrix_sub(matrix_c, matrix_b);
  result_status = unit_test_report("matrix_sub(matrix_c, matrix_b)", matrix_d != NULL, "gives a result");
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
      double value_c = matrix_tests_read_item(matrix_c, j, k);
      double value_b = matrix_tests_read_item(matrix_b, j, k);
      double expected_difference = value_c - value_b;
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
 * Check that two created but unfilled matrices add and subtract to zeros:
 * matrix_create zeroes the values block (#16), so the two operations have the
 * known answers the issue gives for unfilled operands.
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int matrix_tests_addition_and_subtraction_on_zero_matrices(void) {
  printf("------------ Matrix addition and subtraction on zero matrices. ------------\n");
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  // The two matrices were never filled; their storage reads as zeros.
  int rows = 3;
  int columns = 3;
  struct matrix *zero_matrix_a = matrix_create(rows, columns);
  int create_status = unit_test_report("matrix_create(3, 3)", zero_matrix_a != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  struct matrix *zero_matrix_b = matrix_create(rows, columns);
  create_status = unit_test_report("matrix_create(3, 3)", zero_matrix_b != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  if (zero_matrix_a == NULL || zero_matrix_b == NULL) {
    // A creation failed; free what exists and fail the suite.
    matrix_destroy(zero_matrix_a);
    matrix_destroy(zero_matrix_b);
    return exit_status;
  }
  // Two zero matrices add up to zeros.
  struct matrix *sum = matrix_add(zero_matrix_a, zero_matrix_b);
  create_status = unit_test_report("matrix_add(zero_matrix_a, zero_matrix_b)", sum != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  if (sum != NULL) {
    double expected_values[] = {0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0};
    int item_status = matrix_tests_check_items(sum, rows, columns, expected_values, "matrix_add(zero_matrix_a, zero_matrix_b)");
    exit_status = unit_test_keep_status(exit_status, item_status);
    matrix_destroy(sum);
  }
  // Two zero matrices subtract to zeros.
  struct matrix *difference = matrix_sub(zero_matrix_a, zero_matrix_b);
  create_status = unit_test_report("matrix_sub(zero_matrix_a, zero_matrix_b)", difference != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  if (difference != NULL) {
    double expected_values[] = {0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0};
    int item_status = matrix_tests_check_items(difference, rows, columns, expected_values, "matrix_sub(zero_matrix_a, zero_matrix_b)");
    exit_status = unit_test_keep_status(exit_status, item_status);
    matrix_destroy(difference);
  }
  // Clear the used memory.
  matrix_destroy(zero_matrix_a);
  matrix_destroy(zero_matrix_b);
  // Return the exit status.
  return exit_status;
}

/**
 * Check that printing a matrix that was never filled is safe: matrix_create
 * zeroes the values block, so the print reads zeros. The sanitizer and the
 * Valgrind job check the reads (#16).
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int matrix_tests_print_never_filled(void) {
  printf("------------ Matrix print, never filled. ------------\n");
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  // Create the matrix that was never filled.
  int rows = 2;
  int columns = 2;
  struct matrix *fresh_matrix = matrix_create(rows, columns);
  int create_status = unit_test_report("matrix_create(2, 2)", fresh_matrix != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  if (fresh_matrix == NULL) {
    // Nothing to print or to free.
    return EXIT_FAILURE;
  }
  // Print the matrix; the block was never written, so the print reads the
  // zeros matrix_create left in it.
  matrix_print(fresh_matrix);
  // Clear the used memory.
  matrix_destroy(fresh_matrix);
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
  double array_e[2][2] = {
      {1, 1},
      {2, 2}};
  double array_f[2][3] = {
      {1, 1, 1},
      {2, 2, 2}};
  struct matrix *matrix_e = matrix_from_array(&array_e[0][0], 2, 2);
  int create_status = unit_test_report("matrix_from_array(array_e, 2, 2)", matrix_e != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  struct matrix *matrix_f = matrix_from_array(&array_f[0][0], 2, 3);
  create_status = unit_test_report("matrix_from_array(array_f, 2, 3)", matrix_f != NULL, "gives a result");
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
  create_status = unit_test_report("matrix_mul(matrix_e, matrix_f)", matrix_g != NULL, "gives a result");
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
  double expected_values[] = {3.0, 3.0, 3.0, 6.0, 6.0, 6.0};
  int item_status = matrix_tests_check_items(matrix_g, 2, 3, expected_values, "matrix_mul(matrix_e, matrix_f)");
  exit_status = unit_test_keep_status(exit_status, item_status);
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
  int result_status = unit_test_report("matrix_mul(matrix_a, matrix_b)", matrix_h != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, result_status);
  if (matrix_h == NULL) {
    // Nothing to print or to free.
    return EXIT_FAILURE;
  }
  matrix_print(matrix_h);
  // matrix_a times matrix_b: item (0, 0) is 4.5 * 12 + 9 * 45 + 13.5 * 9 =
  // 580.5 and item (2, 2) is 40.5 * 3 + 45 * 9 + 49.5 * 11 = 1071; the
  // table follows the rows of the product.
  double expected_values[] = {580.5, 211.5, 243.0, 1768.5, 769.5, 657.0, 2956.5, 1327.5, 1071.0};
  int item_status = matrix_tests_check_items(matrix_h, 3, 3, expected_values, "matrix_mul(matrix_a, matrix_b)");
  exit_status = unit_test_keep_status(exit_status, item_status);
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
  double array_n[3][6] = {
      {1, 1, 1, 1, 1, 1},
      {2, 2, 2, 2, 2, 2},
      {3, 3, 3, 3, 3, 3}};
  struct matrix *matrix_n = matrix_from_array(&array_n[0][0], 3, 6);
  int create_status = unit_test_report("matrix_from_array(array_n, 3, 6)", matrix_n != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  if (matrix_n == NULL) {
    // Nothing to create or to free.
    return exit_status;
  }
  struct vector *vector_n = vector_create(6);
  create_status = unit_test_report("vector_create(6)", vector_n != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  if (vector_n == NULL) {
    // Free the matrix and stop.
    matrix_destroy(matrix_n);
    return exit_status;
  }
  const double vector_values[] = {1.0, 2.0, 3.0, 4.0, 5.0, 6.0};
  const int set_status = unit_test_set_vector_items(vector_n, vector_values, 6);
  exit_status = unit_test_keep_status(exit_status, set_status);
  matrix_print(matrix_n);
  vector_println(vector_n);
  struct vector *vector_o = matrix_mul_vector(matrix_n, vector_n);
  create_status = unit_test_report("matrix_mul_vector(matrix_n, vector_n)", vector_o != NULL, "gives a result");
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
  double expected_values[] = {21.0, 42.0, 63.0};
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
  int create_status = unit_test_report("vector_create(6)", vector_a != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  const double vector_values[] = {1.0, 2.0, 3.0, 4.0, 5.0, 6.0};
  const int set_status = unit_test_set_vector_items(vector_a, vector_values, 6);
  exit_status = unit_test_keep_status(exit_status, set_status);
  double array_i[3][6] = {
      {0, 0, 0, 0, 0, -1},
      {5, 6, 7, 8, 9, 10},
      {3, 4, 5, 6, 7, 8}};
  double array_j[6] = {1, 2, 3, 4, 5, 6};
  double array_k[3] = {1, 2, 3};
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
  int product_status = unit_test_report("matrix_mul(matrix_i, matrix_j)", matrix_l != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, product_status);
  if (matrix_l != NULL) {
    matrix_m = matrix_add(matrix_l, matrix_k);
    int sum_status = unit_test_report("matrix_add(matrix_l, matrix_k)", matrix_m != NULL, "gives a result");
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
 * Check the matrix fills: matrix_fill and matrix_fill_from_array return 0 on
 * success and 1 on a missing object, a missing array, or dimensions that do
 * not match the matrix (#16).
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int matrix_tests_fills(void) {
  printf("------------ Matrix fills. ------------\n");
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  // A missing object fails the fill with the error value.
  int fill_status = matrix_fill(NULL, 4.5);
  int check_status = unit_test_value("matrix_fill(NULL, 4.5) return value", fill_status, 1, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  // Fill a created matrix with 4.5.
  struct matrix *filled = matrix_create(3, 3);
  int create_status = unit_test_report("matrix_create(3, 3)", filled != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  if (filled == NULL) {
    // Nothing to fill or to free.
    return exit_status;
  }
  fill_status = matrix_fill(filled, 4.5);
  check_status = unit_test_value("matrix_fill(filled, 4.5) return value", fill_status, 0, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  double filled_values[] = {4.5, 4.5, 4.5, 4.5, 4.5, 4.5, 4.5, 4.5, 4.5};
  int item_status = matrix_tests_check_items(filled, 3, 3, filled_values, "matrix_fill(filled, 4.5)");
  exit_status = unit_test_keep_status(exit_status, item_status);
  // The array-fill failure paths: a missing array, a missing object, and
  // dimensions that do not match the matrix.
  double array_values[] = {1.0, 2.0, 3.0, 5.0, 6.0, 7.0, 9.0, 10.0, 11.0};
  fill_status = matrix_fill_from_array(filled, NULL, 3, 3);
  check_status = unit_test_value("matrix_fill_from_array(filled, NULL, 3, 3) return value", fill_status, 1, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  fill_status = matrix_fill_from_array(NULL, array_values, 3, 3);
  check_status = unit_test_value("matrix_fill_from_array(NULL, array_values, 3, 3) return value", fill_status, 1, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  fill_status = matrix_fill_from_array(filled, array_values, 2, 2);
  check_status = unit_test_value("matrix_fill_from_array(filled, array_values, 2, 2) return value", fill_status, 1, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  // The array fill succeeds and lands in the matrix.
  fill_status = matrix_fill_from_array(filled, array_values, 3, 3);
  check_status = unit_test_value("matrix_fill_from_array(filled, array_values, 3, 3) return value", fill_status, 0, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  item_status = matrix_tests_check_items(filled, 3, 3, array_values, "matrix_fill_from_array(filled, array_values, 3, 3)");
  exit_status = unit_test_keep_status(exit_status, item_status);
  // Clear the used memory.
  matrix_destroy(filled);
  // Return the exit status.
  return exit_status;
}

/**
 * Check the matrix copy: it returns 0 on success and 1 on a missing matrix or
 * dimensions that do not match, and the copy lands in the destination.
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int matrix_tests_copy(void) {
  printf("------------ Matrix copy. ------------\n");
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  // A missing source or destination fails the copy with the error value.
  struct matrix *source = matrix_create(3, 3);
  int create_status = unit_test_report("matrix_create(3, 3)", source != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  if (source == NULL) {
    // Nothing to copy or to free.
    return exit_status;
  }
  double source_values[] = {1.0, 2.0, 3.0, 5.0, 6.0, 7.0, 9.0, 10.0, 11.0};
  matrix_fill_from_array(source, source_values, 3, 3);
  int copy_status = matrix_copy(NULL, source);
  int check_status = unit_test_value("matrix_copy(NULL, source) return value", copy_status, 1, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  copy_status = matrix_copy(source, NULL);
  check_status = unit_test_value("matrix_copy(source, NULL) return value", copy_status, 1, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  // A destination of other dimensions fails the copy.
  struct matrix *small_dest = matrix_create(2, 2);
  create_status = unit_test_report("matrix_create(2, 2)", small_dest != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  if (small_dest != NULL) {
    copy_status = matrix_copy(source, small_dest);
    check_status = unit_test_value("matrix_copy(source, small_dest) return value", copy_status, 1, 0.0);
    exit_status = unit_test_keep_status(exit_status, check_status);
    matrix_destroy(small_dest);
  }
  // The copy succeeds and lands in the destination.
  struct matrix *copy_dest = matrix_create(3, 3);
  create_status = unit_test_report("matrix_create(3, 3)", copy_dest != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  if (copy_dest != NULL) {
    copy_status = matrix_copy(source, copy_dest);
    check_status = unit_test_value("matrix_copy(source, copy_dest) return value", copy_status, 0, 0.0);
    exit_status = unit_test_keep_status(exit_status, check_status);
    int item_status = matrix_tests_check_items(copy_dest, 3, 3, source_values, "matrix_copy(source, copy_dest)");
    exit_status = unit_test_keep_status(exit_status, item_status);
    matrix_destroy(copy_dest);
  }
  // Clear the used memory.
  matrix_destroy(source);
  // Return the exit status.
  return exit_status;
}

/**
 * Check that a missing object fails the casts with NULL (#16).
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int matrix_tests_cast_missing_objects(void) {
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  // A missing object fails the cast with NULL.
  struct vector *null_vector = matrix_to_vector(NULL);
  int check_status = unit_test_report("matrix_to_vector(NULL)", null_vector == NULL, "gives NULL");
  exit_status = unit_test_keep_status(exit_status, check_status);
  struct matrix *null_matrix = vector_to_matrix(NULL);
  check_status = unit_test_report("vector_to_matrix(NULL)", null_matrix == NULL, "gives NULL");
  exit_status = unit_test_keep_status(exit_status, check_status);
  // Return the exit status.
  return exit_status;
}

/**
 * Check that a matrix with more than one row and more than one column has no
 * single vector that holds it, so the cast fails with NULL (#16).
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int matrix_tests_cast_wide_matrix(void) {
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  double array_square[] = {1.0, 2.0, 3.0, 4.0};
  struct matrix *square = matrix_from_array(array_square, 2, 2);
  int create_status = unit_test_report("matrix_from_array(array_square, 2, 2)", square != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  if (square != NULL) {
    struct vector *wide_vector = matrix_to_vector(square);
    int check_status = unit_test_report("matrix_to_vector(2x2 matrix)", wide_vector == NULL, "gives NULL");
    exit_status = unit_test_keep_status(exit_status, check_status);
  }
  // Clear the used memory.
  matrix_destroy(square);
  // Return the exit status.
  return exit_status;
}

/**
 * Check that a one-row matrix gives its values through matrix_to_vector: the
 * 1x3 matrix [12, 20, 3] casts to the vector holding 12, 20 and 3 (#16).
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int matrix_tests_cast_row_matrix(void) {
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  // A one-row matrix gives its values: [12, 20, 3].
  double array_row[] = {12.0, 20.0, 3.0};
  struct matrix *row = matrix_from_array(array_row, 1, 3);
  int create_status = unit_test_report("matrix_from_array(array_row, 1, 3)", row != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  if (row != NULL) {
    struct vector *row_vector = matrix_to_vector(row);
    int check_status = unit_test_report("matrix_to_vector(1x3 matrix)", row_vector != NULL, "gives a result");
    exit_status = unit_test_keep_status(exit_status, check_status);
    if (row_vector != NULL) {
      double expected_values[] = {12.0, 20.0, 3.0};
      int expected_count = sizeof(expected_values) / sizeof(expected_values[0]);
      for (int i = 0; i < expected_count; i++) {
        int item_status = unit_test_check_vector_item(row_vector, i, expected_values[i], "matrix_to_vector(1x3 matrix)");
        exit_status = unit_test_keep_status(exit_status, item_status);
      }
      vector_destroy(row_vector);
    }
    matrix_destroy(row);
  }
  // Return the exit status.
  return exit_status;
}

/**
 * Check that a one-column matrix gives its values through matrix_to_vector:
 * the 3x1 matrix [9, 5, 11] casts to the vector holding 9, 5 and 11 (#16).
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int matrix_tests_cast_column_matrix(void) {
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  // A one-column matrix gives its values: [9, 5, 11].
  double array_column[] = {9.0, 5.0, 11.0};
  struct matrix *column = matrix_from_array(array_column, 3, 1);
  int create_status = unit_test_report("matrix_from_array(array_column, 3, 1)", column != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  if (column != NULL) {
    struct vector *column_vector = matrix_to_vector(column);
    int check_status = unit_test_report("matrix_to_vector(3x1 matrix)", column_vector != NULL, "gives a result");
    exit_status = unit_test_keep_status(exit_status, check_status);
    if (column_vector != NULL) {
      double expected_values[] = {9.0, 5.0, 11.0};
      int expected_count = sizeof(expected_values) / sizeof(expected_values[0]);
      for (int i = 0; i < expected_count; i++) {
        int item_status = unit_test_check_vector_item(column_vector, i, expected_values[i], "matrix_to_vector(3x1 matrix)");
        exit_status = unit_test_keep_status(exit_status, item_status);
      }
      vector_destroy(column_vector);
    }
    matrix_destroy(column);
  }
  // Return the exit status.
  return exit_status;
}

/**
 * Check that a vector casts to a one-column matrix: the vector [4, 3] gives a
 * matrix holding 4 and 3 in its only column (#16).
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int matrix_tests_cast_vector(void) {
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  // The vector [4, 3] casts to a one-column matrix holding 4 and 3.
  struct vector *pair = vector_create(2);
  int create_status = unit_test_report("vector_create(2)", pair != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  if (pair != NULL) {
    const double pair_values[] = {4.0, 3.0};
    const int set_status = unit_test_set_vector_items(pair, pair_values, 2);
    exit_status = unit_test_keep_status(exit_status, set_status);
    struct matrix *pair_matrix = vector_to_matrix(pair);
    int check_status = unit_test_report("vector_to_matrix(pair)", pair_matrix != NULL, "gives a result");
    exit_status = unit_test_keep_status(exit_status, check_status);
    if (pair_matrix != NULL) {
      int item_status = unit_test_check_matrix_item(pair_matrix, 0, 0, 4.0, "vector_to_matrix(pair)");
      exit_status = unit_test_keep_status(exit_status, item_status);
      item_status = unit_test_check_matrix_item(pair_matrix, 1, 0, 3.0, "vector_to_matrix(pair)");
      exit_status = unit_test_keep_status(exit_status, item_status);
      // The one-column matrix has no second column.
      double *missing_item = matrix_get(pair_matrix, 0, 1);
      check_status = unit_test_report("matrix_get(pair_matrix, 0, 1) past the columns", missing_item == NULL, "gives NULL");
      exit_status = unit_test_keep_status(exit_status, check_status);
      matrix_destroy(pair_matrix);
    }
    vector_destroy(pair);
  }
  // Return the exit status.
  return exit_status;
}

/**
 * Check the casting between matrices and vectors: matrix_to_vector gives the
 * values of a one-row or one-column matrix and fails with NULL on a missing
 * matrix or one with more than one row and more than one column;
 * vector_to_matrix gives a one-column matrix and fails with NULL on a missing
 * vector (#16).
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int matrix_tests_casting(void) {
  printf("------------ Matrix and vector casting. ------------\n");
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  // Check the casts with missing objects.
  int section_status = matrix_tests_cast_missing_objects();
  exit_status = unit_test_keep_status(exit_status, section_status);
  // Check that a wide matrix fails the cast.
  section_status = matrix_tests_cast_wide_matrix();
  exit_status = unit_test_keep_status(exit_status, section_status);
  // Check the one-row and one-column matrices.
  section_status = matrix_tests_cast_row_matrix();
  exit_status = unit_test_keep_status(exit_status, section_status);
  section_status = matrix_tests_cast_column_matrix();
  exit_status = unit_test_keep_status(exit_status, section_status);
  // Check the vector to matrix cast.
  section_status = matrix_tests_cast_vector();
  exit_status = unit_test_keep_status(exit_status, section_status);
  // Return the exit status.
  return exit_status;
}

/**
 * Check the random matrix creation: the caller's fixed-sequence stub generator
 * gives the fill known answers. With min 2.0 and max 4.0 the library scales
 * each stub value u into 2 + u * 2, and the stub returns 0.0, 0.25, 0.5 and
 * 0.75 cycling, so a 3x3 matrix holds
 * [2, 2.5, 3, 3.5, 2, 2.5, 3, 3.5, 2]. A missing generator fails the creation
 * with NULL.
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int matrix_tests_create_random(void) {
  printf("------------ Matrix Create Random. ------------\n");
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  // The stub generator state starts at the first value of the fixed sequence.
  struct stub_generator_state generator_state;
  generator_state.index = 0;
  // Create the random matrix with the stub generator.
  int rows = 3;
  int columns = 3;
  struct matrix *matrix_p = matrix_create_random(rows, columns, RANDOM_MIN, RANDOM_MAX, stub_uniform, &generator_state);
  int create_status = unit_test_report("matrix_create_random(3, 3, 2.0, 4.0, stub_uniform, &generator_state)", matrix_p != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  if (matrix_p == NULL) {
    // Nothing to print or to free.
    return exit_status;
  }
  matrix_print(matrix_p);
  // The nine items are the scaled stub values, row after row.
  double expected_values[] = {2.0, 2.5, 3.0, 3.5, 2.0, 2.5, 3.0, 3.5, 2.0};
  int item_status = matrix_tests_check_items(matrix_p, rows, columns, expected_values, "matrix_create_random(3, 3, 2.0, 4.0, stub_uniform, &generator_state)");
  exit_status = unit_test_keep_status(exit_status, item_status);
  // A missing generator fails the creation with NULL.
  struct matrix *matrix_q = matrix_create_random(rows, columns, RANDOM_MIN, RANDOM_MAX, NULL, NULL);
  int check_status = unit_test_report("matrix_create_random(3, 3, 2.0, 4.0, NULL, NULL)", matrix_q == NULL, "gives NULL");
  exit_status = unit_test_keep_status(exit_status, check_status);
  // Clear the used memory.
  matrix_destroy(matrix_p);
  // Return the exit status.
  return exit_status;
}

/**
 * Check the random matrix fill: the caller's fixed-sequence stub generator
 * gives the fill known answers. With min 2.0 and max 4.0 the library scales
 * each stub value u into 2 + u * 2, so a 3x3 matrix holds
 * [2, 2.5, 3, 3.5, 2, 2.5, 3, 3.5, 2]. A missing object or a missing
 * generator fails the fill with the error value.
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int matrix_tests_fill_random(void) {
  printf("------------ Matrix Fill Random. ------------\n");
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  // The stub generator state starts at the first value of the fixed sequence.
  struct stub_generator_state generator_state;
  generator_state.index = 0;
  // Create the matrix to fill.
  int rows = 3;
  int columns = 3;
  struct matrix *matrix_to_fill = matrix_create(rows, columns);
  int create_status = unit_test_report("matrix_create(3, 3)", matrix_to_fill != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  if (matrix_to_fill == NULL) {
    // Nothing to fill or to free.
    return exit_status;
  }
  // Fill the matrix with the scaled stub values.
  int fill_status = matrix_fill_random(matrix_to_fill, RANDOM_MIN, RANDOM_MAX, stub_uniform, &generator_state);
  int check_status = unit_test_value("matrix_fill_random(matrix_to_fill, 2.0, 4.0, stub_uniform, &generator_state) return value", fill_status, 0, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  matrix_print(matrix_to_fill);
  // The nine items are the scaled stub values, row after row.
  double expected_values[] = {2.0, 2.5, 3.0, 3.5, 2.0, 2.5, 3.0, 3.5, 2.0};
  int item_status = matrix_tests_check_items(matrix_to_fill, rows, columns, expected_values, "matrix_fill_random(matrix_to_fill, 2.0, 4.0, stub_uniform, &generator_state)");
  exit_status = unit_test_keep_status(exit_status, item_status);
  // A missing object fails the fill with the error value.
  fill_status = matrix_fill_random(NULL, RANDOM_MIN, RANDOM_MAX, stub_uniform, &generator_state);
  check_status = unit_test_value("matrix_fill_random(NULL, 2.0, 4.0, stub_uniform, &generator_state) return value", fill_status, 1, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  // A missing generator fails the fill with the error value.
  fill_status = matrix_fill_random(matrix_to_fill, RANDOM_MIN, RANDOM_MAX, NULL, NULL);
  check_status = unit_test_value("matrix_fill_random(matrix_to_fill, 2.0, 4.0, NULL, NULL) return value", fill_status, 1, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  // Clear the used memory.
  matrix_destroy(matrix_to_fill);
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
static int matrix_tests_refused_limits(const double min, const double max) {
  int exit_status = EXIT_SUCCESS;
  struct stub_generator_state generator_state = {.index = 0};
  struct matrix *object = matrix_create(1, 2);
  int fill_status = matrix_fill_random(object, 7.0, 7.0, stub_uniform, &generator_state);
  int check_status = unit_test_value("matrix_fill_random(object, 7.0, 7.0, stub_uniform, &generator_state) return value", fill_status, 0, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  // The wrong limits: neither the values nor the generator may move.
  generator_state.index = 0;
  char check_name[LIMITS_LABEL_SIZE];
  snprintf(check_name, sizeof(check_name), "matrix_fill_random(object, %g, %g, stub_uniform, &generator_state) return value", min, max);
  fill_status = matrix_fill_random(object, min, max, stub_uniform, &generator_state);
  check_status = unit_test_value(check_name, fill_status, 1, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  check_status = unit_test_check_matrix_item(object, 0, 0, 7.0, "the untouched matrix");
  exit_status = unit_test_keep_status(exit_status, check_status);
  check_status = unit_test_check_matrix_item(object, 0, 1, 7.0, "the untouched matrix");
  exit_status = unit_test_keep_status(exit_status, check_status);
  check_status = unit_test_value("the number of calls to the generator", generator_state.index, 0, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  matrix_destroy(object);
  // The creation fails with the fill.
  struct matrix *created = matrix_create_random(1, 2, min, max, stub_uniform, &generator_state);
  check_status = unit_test_report("matrix_create_random() with these limits", created == NULL, "gives NULL");
  exit_status = unit_test_keep_status(exit_status, check_status);
  matrix_destroy(created);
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
static int matrix_tests_random_limits(void) {
  printf("------------ Matrix Random Limits. ------------\n");
  const double lower_limits[] = {NAN, 0.0, NAN, -INFINITY, 0.0, INFINITY, 1.0, -DBL_MAX};
  const double upper_limits[] = {1.0, NAN, NAN, 0.0, INFINITY, INFINITY, 0.5, DBL_MAX};
  const size_t pair_count = sizeof(lower_limits) / sizeof(lower_limits[0]);
  int exit_status = EXIT_SUCCESS;
  for (size_t i = 0; i < pair_count; i++) {
    int pair_status = matrix_tests_refused_limits(lower_limits[i], upper_limits[i]);
    exit_status = unit_test_keep_status(exit_status, pair_status);
  }
  return exit_status;
}

/**
 * Check the matrix creator: matrix_create gives a zeroed matrix, every item
 * reading as 0.0, and a dimension of zero or less fails with NULL.
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int matrix_tests_create(void) {
  printf("------------ Matrix create. ------------\n");
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  // The created matrix reads as zeros: every item is 0.0.
  struct matrix *created = matrix_create(3, 3);
  int create_status = unit_test_report("matrix_create(3, 3)", created != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  if (created == NULL) {
    // Nothing to check or to free.
    return EXIT_FAILURE;
  }
  double zero_values[] = {0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0};
  int item_status = matrix_tests_check_items(created, 3, 3, zero_values, "matrix_create(3, 3)");
  exit_status = unit_test_keep_status(exit_status, item_status);
  // Clear the used memory.
  matrix_destroy(created);
  // A dimension of zero or less fails the creator with NULL.
  struct matrix *missing_matrix = matrix_create(0, 3);
  create_status = unit_test_report("matrix_create(0, 3)", missing_matrix == NULL, "gives NULL");
  exit_status = unit_test_keep_status(exit_status, create_status);
  missing_matrix = matrix_create(3, 0);
  create_status = unit_test_report("matrix_create(3, 0)", missing_matrix == NULL, "gives NULL");
  exit_status = unit_test_keep_status(exit_status, create_status);
  missing_matrix = matrix_create(-1, -1);
  create_status = unit_test_report("matrix_create(-1, -1)", missing_matrix == NULL, "gives NULL");
  exit_status = unit_test_keep_status(exit_status, create_status);
  // Return the exit status.
  return exit_status;
}

/**
 * Check the matrix setter: matrix_set stores the value at the given position
 * and returns the pointer to the stored value; a position outside the matrix,
 * or a missing matrix, fails the set with NULL.
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int matrix_tests_set(void) {
  printf("------------ Matrix set. ------------\n");
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  // Create the matrix to set: two rows and three columns.
  struct matrix *object = matrix_create(2, 3);
  int create_status = unit_test_report("matrix_create(2, 3)", object != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  if (object == NULL) {
    // Nothing to set or to free.
    return EXIT_FAILURE;
  }
  // Store the value at row 1, column 2; the set returns the stored pointer.
  double *stored_value = matrix_set(object, 1, 2, 7.5);
  int status = unit_test_report("matrix_set(object, 1, 2, 7.5)", stored_value != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, status);
  if (stored_value != NULL) {
    int value_status = unit_test_value("matrix_set(object, 1, 2, 7.5) stored value", *stored_value, 7.5, UNIT_TEST_VALUE_TOLERANCE);
    exit_status = unit_test_keep_status(exit_status, value_status);
  }
  // The getter reads the stored value back at the same position.
  int item_status = unit_test_check_matrix_item(object, 1, 2, 7.5, "matrix_get(object, 1, 2) after matrix_set");
  exit_status = unit_test_keep_status(exit_status, item_status);
  // The rest of the matrix keeps the zeros the creator gave it.
  item_status = unit_test_check_matrix_item(object, 0, 0, 0.0, "matrix_get(object, 0, 0) after matrix_set");
  exit_status = unit_test_keep_status(exit_status, item_status);
  // A position outside the matrix fails the set with NULL.
  double *missing_value = matrix_set(object, 2, 0, 1.0);
  status = unit_test_report("matrix_set(object, 2, 0, 1.0) past the rows", missing_value == NULL, "gives NULL");
  exit_status = unit_test_keep_status(exit_status, status);
  missing_value = matrix_set(object, 0, 3, 1.0);
  status = unit_test_report("matrix_set(object, 0, 3, 1.0) past the columns", missing_value == NULL, "gives NULL");
  exit_status = unit_test_keep_status(exit_status, status);
  missing_value = matrix_set(object, -1, 0, 1.0);
  status = unit_test_report("matrix_set(object, -1, 0, 1.0) below the rows", missing_value == NULL, "gives NULL");
  exit_status = unit_test_keep_status(exit_status, status);
  missing_value = matrix_set(NULL, 0, 0, 1.0);
  status = unit_test_report("matrix_set(NULL, 0, 0, 1.0)", missing_value == NULL, "gives NULL");
  exit_status = unit_test_keep_status(exit_status, status);
  // Clear the used memory.
  matrix_destroy(object);
  // Return the exit status.
  return exit_status;
}

/**
 * Check the boundary check: matrix_check_boundaries answers 1 for a position
 * inside the matrix and 0 for a position outside it, or a missing matrix.
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int matrix_tests_check_boundaries(void) {
  printf("------------ Matrix check boundaries. ------------\n");
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  // The matrix of the position checks: two rows and three columns.
  struct matrix *object = matrix_create(2, 3);
  int create_status = unit_test_report("matrix_create(2, 3)", object != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  if (object == NULL) {
    // Nothing to check or to free.
    return EXIT_FAILURE;
  }
  // Each row is the row position, the column position and the answer the check
  // expects: 1 inside the matrix, 0 outside it.
  int boundary_cases[][3] = {
      {0, 0, 1},
      {1, 2, 1},
      {2, 0, 0},
      {0, 3, 0},
      {-1, 0, 0},
      {0, -1, 0}};
  int case_count = sizeof(boundary_cases) / sizeof(boundary_cases[0]);
  for (int i = 0; i < case_count; i++) {
    int row_position = boundary_cases[i][0];
    int column_position = boundary_cases[i][1];
    int expected_answer = boundary_cases[i][2];
    // The label names the positions of the case, so a failure says which
    // position failed.
    char case_label[BOUNDARY_CASE_LABEL_SIZE];
    snprintf(case_label, sizeof(case_label), "matrix_check_boundaries(object, %d, %d)", row_position, column_position);
    int actual_answer = matrix_check_boundaries(object, row_position, column_position);
    int check_status = unit_test_value(case_label, actual_answer, expected_answer, 0.0);
    exit_status = unit_test_keep_status(exit_status, check_status);
  }
  // A missing matrix fails the check with 0.
  int actual_answer = matrix_check_boundaries(NULL, 0, 0);
  int check_status = unit_test_value("matrix_check_boundaries(NULL, 0, 0)", actual_answer, 0, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  // Clear the used memory.
  matrix_destroy(object);
  // Return the exit status.
  return exit_status;
}

/**
 * Say whether any of the dest-operations objects is missing.
 *
 * @param struct matrix *matrix_a
 *   The first operand of the dest section, NULL when it is missing.
 * @param struct matrix *matrix_b
 *   The second operand of the dest section, NULL when it is missing.
 * @param struct matrix *dest
 *   The destination of the dest section, NULL when it is missing.
 *
 * @return int
 *   Returns 1 when any object is missing, otherwise 0.
 */
static int matrix_tests_dest_objects_missing(struct matrix *matrix_a, struct matrix *matrix_b, struct matrix *dest) {
  if (matrix_a == NULL || matrix_b == NULL || dest == NULL) {
    return 1;
  }
  return 0;
}

/**
 * Check the sums and differences the dest operations write into the
 * destination, against the known answers.
 *
 * @param struct matrix *matrix_a
 *   The first operand, [[1, 2], [3, 4]].
 * @param struct matrix *matrix_b
 *   The second operand, [[10, 20], [30, 40]].
 * @param struct matrix *dest
 *   The destination the two operations write into.
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int matrix_tests_dest_check_results(struct matrix *matrix_a, struct matrix *matrix_b, struct matrix *dest) {
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  // The sum lands in the destination: [[11, 22], [33, 44]].
  int add_status = matrix_add_dest(matrix_a, matrix_b, dest);
  int check_status = unit_test_value("matrix_add_dest(matrix_a, matrix_b, dest) return value", add_status, 0, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  double sum_values[] = {11.0, 22.0, 33.0, 44.0};
  int item_status = matrix_tests_check_items(dest, 2, 2, sum_values, "matrix_add_dest(matrix_a, matrix_b, dest)");
  exit_status = unit_test_keep_status(exit_status, item_status);
  // The difference lands in the destination: [[-9, -18], [-27, -36]].
  int sub_status = matrix_sub_dest(matrix_a, matrix_b, dest);
  check_status = unit_test_value("matrix_sub_dest(matrix_a, matrix_b, dest) return value", sub_status, 0, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  double difference_values[] = {-9.0, -18.0, -27.0, -36.0};
  item_status = matrix_tests_check_items(dest, 2, 2, difference_values, "matrix_sub_dest(matrix_a, matrix_b, dest)");
  exit_status = unit_test_keep_status(exit_status, item_status);
  // Return the exit status.
  return exit_status;
}

/**
 * Check the matrix operations with destination on fresh operands: the
 * destination starts filled with 99.0, a value no expected result holds, so a
 * write the operation misses fails the item checks; a destination of other
 * dimensions fails both operations with the error value.
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int matrix_tests_dest_operations(void) {
  printf("------------ Matrix operations with destination. ------------\n");
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  // The two operands: a = [[1, 2], [3, 4]] and b = [[10, 20], [30, 40]].
  double array_a[] = {1.0, 2.0, 3.0, 4.0};
  struct matrix *matrix_a = matrix_from_array(array_a, 2, 2);
  int create_status = unit_test_report("matrix_from_array(array_a, 2, 2)", matrix_a != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  double array_b[] = {10.0, 20.0, 30.0, 40.0};
  struct matrix *matrix_b = matrix_from_array(array_b, 2, 2);
  create_status = unit_test_report("matrix_from_array(array_b, 2, 2)", matrix_b != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  // The destination starts filled with 99.0, a value no expected result holds.
  struct matrix *dest = matrix_create(2, 2);
  create_status = unit_test_report("matrix_create(2, 2)", dest != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  if (matrix_tests_dest_objects_missing(matrix_a, matrix_b, dest)) {
    // A creation failed; free what exists and fail the suite.
    matrix_destroy(matrix_a);
    matrix_destroy(matrix_b);
    matrix_destroy(dest);
    return EXIT_FAILURE;
  }
  // The fill writes the sentinel; it fails only on a missing object.
  int fill_status = matrix_fill(dest, 99.0);
  int check_status = unit_test_value("matrix_fill(dest, 99.0) return value", fill_status, 0, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  // The sums and differences land in the destination.
  int result_status = matrix_tests_dest_check_results(matrix_a, matrix_b, dest);
  exit_status = unit_test_keep_status(exit_status, result_status);
  // A destination of other dimensions fails both operations.
  struct matrix *small_dest = matrix_create(1, 1);
  create_status = unit_test_report("matrix_create(1, 1)", small_dest != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  if (small_dest != NULL) {
    int add_status = matrix_add_dest(matrix_a, matrix_b, small_dest);
    check_status = unit_test_value("matrix_add_dest(matrix_a, matrix_b, small_dest) return value", add_status, 1, 0.0);
    exit_status = unit_test_keep_status(exit_status, check_status);
    int sub_status = matrix_sub_dest(matrix_a, matrix_b, small_dest);
    check_status = unit_test_value("matrix_sub_dest(matrix_a, matrix_b, small_dest) return value", sub_status, 1, 0.0);
    exit_status = unit_test_keep_status(exit_status, check_status);
    matrix_destroy(small_dest);
  }
  // Clear the used memory.
  matrix_destroy(matrix_a);
  matrix_destroy(matrix_b);
  matrix_destroy(dest);
  // Return the exit status.
  return exit_status;
}

/**
 * Check the transpose: matrix_transpose gives the matrix with its rows and
 * columns exchanged; a missing matrix fails the transpose with NULL.
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int matrix_tests_transpose(void) {
  printf("------------ Matrix transpose. ------------\n");
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  // The matrix to transpose: two rows and three columns.
  double array_values[] = {1.0, 2.0, 3.0, 4.0, 5.0, 6.0};
  struct matrix *object = matrix_from_array(array_values, 2, 3);
  int create_status = unit_test_report("matrix_from_array(array_values, 2, 3)", object != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  if (object == NULL) {
    // Nothing to transpose or to free.
    return EXIT_FAILURE;
  }
  matrix_print(object);
  // The transpose has three rows and two columns: row j of the source is
  // column j of the result, so the result is [[1, 4], [2, 5], [3, 6]].
  struct matrix *transposed = matrix_transpose(object);
  create_status = unit_test_report("matrix_transpose(object)", transposed != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  if (transposed != NULL) {
    matrix_print(transposed);
    double expected_values[] = {1.0, 4.0, 2.0, 5.0, 3.0, 6.0};
    int item_status = matrix_tests_check_items(transposed, 3, 2, expected_values, "matrix_transpose(object)");
    exit_status = unit_test_keep_status(exit_status, item_status);
    matrix_destroy(transposed);
  }
  // A missing matrix fails the transpose with NULL.
  struct matrix *missing_transpose = matrix_transpose(NULL);
  create_status = unit_test_report("matrix_transpose(NULL)", missing_transpose == NULL, "gives NULL");
  exit_status = unit_test_keep_status(exit_status, create_status);
  // Clear the used memory.
  matrix_destroy(object);
  // Return the exit status.
  return exit_status;
}

/**
 * Check that the pointer-returning matrix operations return NULL when an
 * operand is missing, instead of dereferencing it (#16).
 *
 * @param struct matrix *matrix_a
 *   The first matrix, the one scaled by 4.5.
 * @param struct matrix *matrix_b
 *   The second matrix.
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int matrix_tests_missing_operand_results(struct matrix *matrix_a, struct matrix *matrix_b) {
  printf("------------ Matrix operations with a missing operand. ------------\n");
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  // Each missing-operand case below must return NULL.
  struct matrix *missing_add = matrix_add(NULL, matrix_b);
  int check_status = unit_test_report("matrix_add(NULL, matrix_b)", missing_add == NULL, "gives NULL");
  exit_status = unit_test_keep_status(exit_status, check_status);
  missing_add = matrix_add(matrix_a, NULL);
  check_status = unit_test_report("matrix_add(matrix_a, NULL)", missing_add == NULL, "gives NULL");
  exit_status = unit_test_keep_status(exit_status, check_status);
  struct matrix *missing_sub = matrix_sub(NULL, matrix_b);
  check_status = unit_test_report("matrix_sub(NULL, matrix_b)", missing_sub == NULL, "gives NULL");
  exit_status = unit_test_keep_status(exit_status, check_status);
  missing_sub = matrix_sub(matrix_a, NULL);
  check_status = unit_test_report("matrix_sub(matrix_a, NULL)", missing_sub == NULL, "gives NULL");
  exit_status = unit_test_keep_status(exit_status, check_status);
  struct matrix *missing_mul = matrix_mul(NULL, matrix_b);
  check_status = unit_test_report("matrix_mul(NULL, matrix_b)", missing_mul == NULL, "gives NULL");
  exit_status = unit_test_keep_status(exit_status, check_status);
  missing_mul = matrix_mul(matrix_a, NULL);
  check_status = unit_test_report("matrix_mul(matrix_a, NULL)", missing_mul == NULL, "gives NULL");
  exit_status = unit_test_keep_status(exit_status, check_status);
  struct matrix *missing_scaled = matrix_scalar_mul(4.5, NULL);
  check_status = unit_test_report("matrix_scalar_mul(4.5, NULL)", missing_scaled == NULL, "gives NULL");
  exit_status = unit_test_keep_status(exit_status, check_status);
  struct vector *operand_vector = vector_create(3);
  int create_status = unit_test_report("vector_create(3)", operand_vector != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  if (operand_vector != NULL) {
    struct vector *missing_product = matrix_mul_vector(NULL, operand_vector);
    check_status = unit_test_report("matrix_mul_vector(NULL, operand_vector)", missing_product == NULL, "gives NULL");
    exit_status = unit_test_keep_status(exit_status, check_status);
    missing_product = matrix_mul_vector(matrix_a, NULL);
    check_status = unit_test_report("matrix_mul_vector(matrix_a, NULL)", missing_product == NULL, "gives NULL");
    exit_status = unit_test_keep_status(exit_status, check_status);
    vector_destroy(operand_vector);
  }
  // Return the exit status.
  return exit_status;
}

/**
 * Check that the status-returning matrix operations return their error value
 * when an operand is missing, instead of dereferencing it (#16).
 *
 * @param struct matrix *matrix_a
 *   The first matrix, the one scaled by 4.5.
 * @param struct matrix *matrix_b
 *   The second matrix.
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int matrix_tests_missing_operand_status(struct matrix *matrix_a, struct matrix *matrix_b) {
  printf("------------ Matrix operations with a missing operand: statuses. ------------\n");
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  // The destination for the checks below; it must not be written, so it keeps
  // a value no expected result holds.
  struct matrix *dest = matrix_create(3, 3);
  int create_status = unit_test_report("matrix_create(3, 3)", dest != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  if (dest == NULL) {
    // Nothing to operate on or to free.
    return exit_status;
  }
  matrix_fill(dest, 99.0);
  // Each missing-operand case below must return the error value, 1.
  int add_status = matrix_add_dest(NULL, matrix_b, dest);
  int check_status = unit_test_value("matrix_add_dest(NULL, matrix_b, dest) return value", add_status, 1, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  add_status = matrix_add_dest(matrix_a, NULL, dest);
  check_status = unit_test_value("matrix_add_dest(matrix_a, NULL, dest) return value", add_status, 1, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  add_status = matrix_add_dest(matrix_a, matrix_b, NULL);
  check_status = unit_test_value("matrix_add_dest(matrix_a, matrix_b, NULL) return value", add_status, 1, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  int sub_status = matrix_sub_dest(NULL, matrix_b, dest);
  check_status = unit_test_value("matrix_sub_dest(NULL, matrix_b, dest) return value", sub_status, 1, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  sub_status = matrix_sub_dest(matrix_a, NULL, dest);
  check_status = unit_test_value("matrix_sub_dest(matrix_a, NULL, dest) return value", sub_status, 1, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  sub_status = matrix_sub_dest(matrix_a, matrix_b, NULL);
  check_status = unit_test_value("matrix_sub_dest(matrix_a, matrix_b, NULL) return value", sub_status, 1, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  int scale_status = matrix_scalar_mul_dest(4.5, NULL, dest);
  check_status = unit_test_value("matrix_scalar_mul_dest(4.5, NULL, dest) return value", scale_status, 1, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  scale_status = matrix_scalar_mul_dest(4.5, matrix_a, NULL);
  check_status = unit_test_value("matrix_scalar_mul_dest(4.5, matrix_a, NULL) return value", scale_status, 1, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  // Clear the used memory.
  matrix_destroy(dest);
  // Return the exit status.
  return exit_status;
}

/**
 * Say whether any of the four matrices of a Cholesky test section is missing.
 *
 * @param struct matrix *matrix_a
 *   The first matrix of the section, NULL when it is missing.
 * @param struct matrix *matrix_b
 *   The second matrix of the section, NULL when it is missing.
 * @param struct matrix *matrix_c
 *   The third matrix of the section, NULL when it is missing.
 * @param struct matrix *matrix_d
 *   The fourth matrix of the section, NULL when it is missing.
 *
 * @return int
 *   Returns 1 when any matrix is missing, otherwise 0.
 */
static int matrix_tests_cholesky_matrices_missing(struct matrix *matrix_a, struct matrix *matrix_b, struct matrix *matrix_c, struct matrix *matrix_d) {
  if (matrix_a == NULL || matrix_b == NULL || matrix_c == NULL || matrix_d == NULL) {
    return 1;
  }
  return 0;
}

/**
 * Say whether any of the two matrices and two vectors of a Cholesky test
 * section is missing.
 *
 * @param struct matrix *matrix_a
 *   The first matrix of the section, NULL when it is missing.
 * @param struct matrix *matrix_b
 *   The second matrix of the section, NULL when it is missing.
 * @param struct vector *vector_a
 *   The first vector of the section, NULL when it is missing.
 * @param struct vector *vector_b
 *   The second vector of the section, NULL when it is missing.
 *
 * @return int
 *   Returns 1 when any object is missing, otherwise 0.
 */
static int matrix_tests_cholesky_mixed_objects_missing(struct matrix *matrix_a, struct matrix *matrix_b, struct vector *vector_a, struct vector *vector_b) {
  if (matrix_a == NULL || matrix_b == NULL || vector_a == NULL || vector_b == NULL) {
    return 1;
  }
  return 0;
}

/**
 * Say whether any of a Cholesky test section's objects is missing: the
 * section's matrix and the vectors of the array.
 *
 * @param struct matrix *matrix
 *   The section's matrix, NULL when it is missing.
 * @param struct vector **objects
 *   The array of the section's vectors.
 * @param int count
 *   The number of vectors in the array.
 *
 * @return int
 *   Returns 1 when any object is missing, otherwise 0.
 */
static int matrix_tests_cholesky_objects_missing(struct matrix *matrix, struct vector **objects, int count) {
  if (matrix == NULL) {
    return 1;
  }
  // Check each vector of the array.
  for (int i = 0; i < count; i++) {
    if (objects[i] == NULL) {
      return 1;
    }
  }
  // No object is missing.
  return 0;
}

/**
 * Check that the solution vector holds the known solution of the Cholesky test
 * system: x = [1, 2, 3].
 *
 * @param struct vector *solution
 *   The vector the solve wrote the solution into.
 * @param const char *object_name
 *   The name of the checked operation, for the report.
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int matrix_tests_cholesky_check_solution(struct vector *solution, const char *object_name) {
  // The known solution of the system: x = [1, 2, 3].
  double expected_solution[] = {1.0, 2.0, 3.0};
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  for (int i = 0; i < 3; i++) {
    int item_status = unit_test_check_vector_item(solution, i, expected_solution[i], object_name);
    exit_status = unit_test_keep_status(exit_status, item_status);
  }
  // Return the exit status.
  return exit_status;
}

/**
 * Check that the matrix still holds the sentinel value 99.0 in every item, the
 * check that a failing call found before writing left its destination as it
 * was.
 *
 * @param struct matrix *matrix
 *   The matrix the failing call was given as its destination.
 * @param int rows
 *   The rows of the matrix.
 * @param int columns
 *   The columns of the matrix.
 * @param const char *object_name
 *   The name of the checked operation, for the report.
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int matrix_tests_cholesky_check_untouched_matrix(struct matrix *matrix, int rows, int columns, const char *object_name) {
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  for (int j = 0; j < rows; j++) {
    for (int k = 0; k < columns; k++) {
      int item_status = unit_test_check_matrix_item(matrix, j, k, 99.0, object_name);
      exit_status = unit_test_keep_status(exit_status, item_status);
    }
  }
  // Return the exit status.
  return exit_status;
}

/**
 * Check that the vector still holds the sentinel value 99.0 in every item, the
 * check that a failing call found before writing left its destination as it
 * was.
 *
 * @param struct vector *vector
 *   The vector the failing call was given as its destination.
 * @param int capacity
 *   The capacity of the vector.
 * @param const char *object_name
 *   The name of the checked operation, for the report.
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int matrix_tests_cholesky_check_untouched_vector(struct vector *vector, int capacity, const char *object_name) {
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  for (int i = 0; i < capacity; i++) {
    int item_status = unit_test_check_vector_item(vector, i, 99.0, object_name);
    exit_status = unit_test_keep_status(exit_status, item_status);
  }
  // Return the exit status.
  return exit_status;
}

/**
 * Check the Cholesky factorization against the known answer of the 3x3 matrix
 * A = [[4, 12, -16], [12, 37, -43], [-16, -43, 98]], the example of the
 * Wikipedia article on the Cholesky decomposition: the factor is the
 * lower-triangular L = [[2, 0, 0], [6, 1, 0], [-8, 5, 3]], and the strictly
 * upper triangle of the factor is zero.
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int matrix_tests_cholesky_factorization(void) {
  printf("------------ Matrix Cholesky factorization. ------------\n");
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  // The symmetric positive-definite matrix to factorize.
  double array_a[3][3] = {
      {4.0, 12.0, -16.0},
      {12.0, 37.0, -43.0},
      {-16.0, -43.0, 98.0}};
  struct matrix *matrix_a = matrix_from_array(&array_a[0][0], 3, 3);
  int create_status = unit_test_report("matrix_from_array(array_a, 3, 3)", matrix_a != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  if (matrix_a == NULL) {
    // Nothing to factorize or to free.
    return EXIT_FAILURE;
  }
  // The known factor: L = [[2, 0, 0], [6, 1, 0], [-8, 5, 3]]. The diagonal
  // L(0, 0) is sqrt(4) = 2; L(1, 1) is sqrt(37 - 6 * 6) = sqrt(1) = 1;
  // L(2, 2) is sqrt(98 - (-8) * (-8) - 5 * 5) = sqrt(9) = 3. The first column
  // L(1, 0) and L(2, 0) are 12 / 2 = 6 and -16 / 2 = -8; L(2, 1) is
  // (-43 - (-8) * 6) / 1 = 5.
  double expected_factor[] = {2.0, 0.0, 0.0, 6.0, 1.0, 0.0, -8.0, 5.0, 3.0};
  // The destination holds the factor; it starts filled with 99.0, a value no
  // expected factor item holds, so a write the factorization misses fails the
  // item checks below.
  struct matrix *factor = matrix_create(3, 3);
  create_status = unit_test_report("matrix_create(3, 3)", factor != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  if (factor == NULL) {
    // Free what exists and fail the suite.
    matrix_destroy(matrix_a);
    return EXIT_FAILURE;
  }
  int fill_status = matrix_fill(factor, 99.0);
  int check_status = unit_test_value("matrix_fill(factor, 99.0) return value", fill_status, 0, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  // The factorization writes the factor into the destination.
  int factor_status = matrix_cholesky_dest(matrix_a, factor);
  check_status = unit_test_value("matrix_cholesky_dest(matrix_a, factor) return value", factor_status, 0, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  matrix_print(factor);
  // Every item of the factor must hold the known value, the zeros above the
  // diagonal included.
  int item_status = matrix_tests_check_items(factor, 3, 3, expected_factor, "matrix_cholesky_dest(matrix_a, factor)");
  exit_status = unit_test_keep_status(exit_status, item_status);
  // Clear the used memory.
  matrix_destroy(matrix_a);
  matrix_destroy(factor);
  // Return the exit status.
  return exit_status;
}

/**
 * Check the Cholesky factorization on the one-by-one boundary case: the matrix
 * [[4]] factors into [[2]], the smallest matrix the factorization accepts.
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int matrix_tests_cholesky_factorization_on_a_one_by_one(void) {
  printf("------------ Matrix Cholesky factorization on a one-by-one matrix. ------------\n");
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  // The one-by-one matrix [[4]]: its factor is [[sqrt(4)]] = [[2]].
  double array_a[] = {4.0};
  struct matrix *matrix_a = matrix_from_array(array_a, 1, 1);
  int create_status = unit_test_report("matrix_from_array(array_a, 1, 1)", matrix_a != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  if (matrix_a == NULL) {
    // Nothing to factorize or to free.
    return EXIT_FAILURE;
  }
  double expected_factor[] = {2.0};
  // The destination starts filled with 99.0, a value no expected factor item
  // holds, so a write the factorization misses fails the item check below.
  struct matrix *factor = matrix_create(1, 1);
  create_status = unit_test_report("matrix_create(1, 1)", factor != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  if (factor == NULL) {
    // Free what exists and fail the suite.
    matrix_destroy(matrix_a);
    return EXIT_FAILURE;
  }
  int fill_status = matrix_fill(factor, 99.0);
  int check_status = unit_test_value("matrix_fill(factor, 99.0) return value", fill_status, 0, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  int factor_status = matrix_cholesky_dest(matrix_a, factor);
  check_status = unit_test_value("matrix_cholesky_dest(matrix_a, factor) return value", factor_status, 0, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  int item_status = matrix_tests_check_items(factor, 1, 1, expected_factor, "matrix_cholesky_dest(matrix_a, factor)");
  exit_status = unit_test_keep_status(exit_status, item_status);
  // Clear the used memory.
  matrix_destroy(matrix_a);
  matrix_destroy(factor);
  // Return the exit status.
  return exit_status;
}

/**
 * Check the Cholesky factorization with a missing operand: a NULL matrix or a
 * NULL destination each return the error value 1, and the failure found before
 * anything is written leaves the destination as it was.
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int matrix_tests_cholesky_factorization_missing_operands(void) {
  printf("------------ Matrix Cholesky factorization with a missing operand. ------------\n");
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  // The positive-definite matrix [[4, 12], [12, 37]]: its factor exists.
  double array_a[] = {4.0, 12.0, 12.0, 37.0};
  struct matrix *matrix_a = matrix_from_array(array_a, 2, 2);
  int create_status = unit_test_report("matrix_from_array(array_a, 2, 2)", matrix_a != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  // The destination starts filled with 99.0, a value no expected factor item
  // holds, so a write the factorization misses fails the checks below.
  struct matrix *dest = matrix_create(2, 2);
  create_status = unit_test_report("matrix_create(2, 2)", dest != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  if (matrix_a == NULL || dest == NULL) {
    // A creation failed; free what exists and fail the suite.
    matrix_destroy(matrix_a);
    matrix_destroy(dest);
    return EXIT_FAILURE;
  }
  int fill_status = matrix_fill(dest, 99.0);
  int check_status = unit_test_value("matrix_fill(dest, 99.0) return value", fill_status, 0, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  // A missing matrix fails the factorization, before anything is written.
  int factor_status = matrix_cholesky_dest(NULL, dest);
  check_status = unit_test_value("matrix_cholesky_dest(NULL, dest) return value", factor_status, 1, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  // The failure is found before writing, so the destination keeps its fill.
  int untouched_status = matrix_tests_cholesky_check_untouched_matrix(dest, 2, 2, "matrix_cholesky_dest(NULL, dest)");
  exit_status = unit_test_keep_status(exit_status, untouched_status);
  // A missing destination fails the factorization.
  factor_status = matrix_cholesky_dest(matrix_a, NULL);
  check_status = unit_test_value("matrix_cholesky_dest(matrix_a, NULL) return value", factor_status, 1, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  // Clear the used memory.
  matrix_destroy(matrix_a);
  matrix_destroy(dest);
  // Return the exit status.
  return exit_status;
}

/**
 * Check the Cholesky factorization with a non-square matrix: a 2-by-3 matrix
 * with a 2-by-3 destination, the pair the square check alone refuses, returns
 * the error value 1 and leaves the destination as it was.
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int matrix_tests_cholesky_factorization_non_square_matrix(void) {
  printf("------------ Matrix Cholesky factorization of a non-square matrix. ------------\n");
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  // A 2-by-3 matrix is not square.
  double array_rectangular[] = {4.0, 12.0, 12.0, 37.0, 2.0, 5.0};
  struct matrix *rectangular = matrix_from_array(array_rectangular, 2, 3);
  int create_status = unit_test_report("matrix_from_array(array_rectangular, 2, 3)", rectangular != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  // The destination has the same dimensions as the matrix, so only the square
  // check can refuse this pair.
  struct matrix *dest = matrix_create(2, 3);
  create_status = unit_test_report("matrix_create(2, 3)", dest != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  if (rectangular == NULL || dest == NULL) {
    // A creation failed; free what exists and fail the suite.
    matrix_destroy(rectangular);
    matrix_destroy(dest);
    return EXIT_FAILURE;
  }
  int fill_status = matrix_fill(dest, 99.0);
  int check_status = unit_test_value("matrix_fill(dest, 99.0) return value", fill_status, 0, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  // A non-square matrix has no factorization, whatever the destination.
  int factor_status = matrix_cholesky_dest(rectangular, dest);
  check_status = unit_test_value("matrix_cholesky_dest(rectangular, dest) return value", factor_status, 1, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  // The failure is found before writing, so the destination keeps its fill.
  int untouched_status = matrix_tests_cholesky_check_untouched_matrix(dest, 2, 3, "matrix_cholesky_dest(rectangular, dest)");
  exit_status = unit_test_keep_status(exit_status, untouched_status);
  // Clear the used memory.
  matrix_destroy(rectangular);
  matrix_destroy(dest);
  // Return the exit status.
  return exit_status;
}

/**
 * Check the Cholesky factorization with a destination of other dimensions: a
 * 2-by-3 destination for a 2-by-2 matrix and a 3-by-2 destination for the same
 * matrix, the two cases each half of the dimension check alone refuses, each
 * return the error value 1 and leave the destination as it was.
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int matrix_tests_cholesky_factorization_mismatched_dimensions(void) {
  printf("------------ Matrix Cholesky factorization with a destination of other dimensions. ------------\n");
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  // The positive-definite matrix [[4, 12], [12, 37]]: its factor exists.
  double array_a[] = {4.0, 12.0, 12.0, 37.0};
  struct matrix *matrix_a = matrix_from_array(array_a, 2, 2);
  int create_status = unit_test_report("matrix_from_array(array_a, 2, 2)", matrix_a != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  // The 2-by-3 destination: the rows match, the columns do not.
  struct matrix *dest_2x3 = matrix_create(2, 3);
  create_status = unit_test_report("matrix_create(2, 3)", dest_2x3 != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  // The 3-by-2 destination: the columns match, the rows do not.
  struct matrix *dest_3x2 = matrix_create(3, 2);
  create_status = unit_test_report("matrix_create(3, 2)", dest_3x2 != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  if (matrix_a == NULL || dest_2x3 == NULL || dest_3x2 == NULL) {
    // A creation failed; free what exists and fail the suite.
    matrix_destroy(matrix_a);
    matrix_destroy(dest_2x3);
    matrix_destroy(dest_3x2);
    return EXIT_FAILURE;
  }
  int fill_status = matrix_fill(dest_2x3, 99.0);
  int check_status = unit_test_value("matrix_fill(dest_2x3, 99.0) return value", fill_status, 0, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  // A destination whose columns do not match fails the factorization.
  int factor_status = matrix_cholesky_dest(matrix_a, dest_2x3);
  check_status = unit_test_value("matrix_cholesky_dest(matrix_a, dest_2x3) return value", factor_status, 1, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  // The failure is found before writing, so the destination keeps its fill.
  int untouched_status = matrix_tests_cholesky_check_untouched_matrix(dest_2x3, 2, 3, "matrix_cholesky_dest(matrix_a, dest_2x3)");
  exit_status = unit_test_keep_status(exit_status, untouched_status);
  fill_status = matrix_fill(dest_3x2, 99.0);
  check_status = unit_test_value("matrix_fill(dest_3x2, 99.0) return value", fill_status, 0, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  // A destination whose rows do not match fails the factorization.
  factor_status = matrix_cholesky_dest(matrix_a, dest_3x2);
  check_status = unit_test_value("matrix_cholesky_dest(matrix_a, dest_3x2) return value", factor_status, 1, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  untouched_status = matrix_tests_cholesky_check_untouched_matrix(dest_3x2, 3, 2, "matrix_cholesky_dest(matrix_a, dest_3x2)");
  exit_status = unit_test_keep_status(exit_status, untouched_status);
  // Clear the used memory.
  matrix_destroy(matrix_a);
  matrix_destroy(dest_2x3);
  matrix_destroy(dest_3x2);
  // Return the exit status.
  return exit_status;
}

/**
 * Check that the Cholesky factorization refuses a matrix whose lower triangle
 * holds a value that is not a finite positive number: the 3-by-3 known-answer
 * matrix with a NaN and an infinity at the first, the middle and the last
 * diagonal entry, and a NaN below the diagonal; each returns the error value 1.
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int matrix_tests_cholesky_factorization_non_finite_pivot(void) {
  printf("------------ Matrix Cholesky factorization of a matrix with a non-finite pivot. ------------\n");
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  // The 3-by-3 known-answer matrix A = [[4, 12, -16], [12, 37, -43],
  // [-16, -43, 98]], row-major.
  double matrix_values[] = {4.0, 12.0, -16.0, 12.0, 37.0, -43.0, -16.0, -43.0, 98.0};
  // Each case stores one value that is not finite at one position of a copy
  // of A: the NaN and the infinity at the first, the middle and the last
  // diagonal entry, and the NaN below the diagonal at (1, 0).
  double bad_values[] = {NAN, INFINITY, NAN, INFINITY, NAN, INFINITY, NAN};
  int bad_rows[] = {0, 0, 1, 1, 2, 2, 1};
  int bad_columns[] = {0, 0, 1, 1, 2, 2, 0};
  const char *bad_names[] = {"NaN", "infinity", "NaN", "infinity", "NaN", "infinity", "NaN"};
  int case_count = sizeof(bad_values) / sizeof(bad_values[0]);
  // The destination; the factorization reads only the values it writes in the
  // same call, so one destination serves every case.
  struct matrix *factor = matrix_create(3, 3);
  int create_status = unit_test_report("matrix_create(3, 3)", factor != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  if (factor == NULL) {
    // Nothing to factorize or to free.
    return EXIT_FAILURE;
  }
  for (int i = 0; i < case_count; i++) {
    // The case matrix: a copy of A with the case's value at its position.
    double case_values[9];
    for (int v = 0; v < 9; v++) {
      case_values[v] = matrix_values[v];
    }
    int item_index = (bad_rows[i] * 3) + bad_columns[i];
    case_values[item_index] = bad_values[i];
    struct matrix *case_a = matrix_from_array(case_values, 3, 3);
    create_status = unit_test_report("matrix_from_array(case_values, 3, 3)", case_a != NULL, "gives a result");
    exit_status = unit_test_keep_status(exit_status, create_status);
    if (case_a == NULL) {
      // Free what exists and fail the suite.
      matrix_destroy(factor);
      return EXIT_FAILURE;
    }
    // The label names the case: the value and its position.
    char case_label[CHOLESKY_CASE_LABEL_SIZE];
    snprintf(case_label, sizeof(case_label), "matrix_cholesky_dest(a_with_%s_at_%d_%d, factor) return value", bad_names[i], bad_rows[i], bad_columns[i]);
    // The value that is not a finite positive number reaches the pivot of its
    // row, so the factorization fails on it.
    int factor_status = matrix_cholesky_dest(case_a, factor);
    int check_status = unit_test_value(case_label, factor_status, 1, 0.0);
    exit_status = unit_test_keep_status(exit_status, check_status);
    matrix_destroy(case_a);
  }
  // Clear the used memory.
  matrix_destroy(factor);
  // Return the exit status.
  return exit_status;
}

/**
 * Check that the Cholesky factorization reads only the lower triangle of a:
 * the 3-by-3 known-answer matrix with 99.0 above the diagonal factors into the
 * same known factor, as the header promises.
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int matrix_tests_cholesky_factorization_ignores_the_upper_triangle(void) {
  printf("------------ Matrix Cholesky factorization that reads only the lower triangle. ------------\n");
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  // A = [[4, 12, -16], [12, 37, -43], [-16, -43, 98]] with 99.0 above the
  // diagonal: the lower triangle is the known one, so the factor is the known
  // one, whatever the upper triangle holds.
  double array_a[] = {4.0, 99.0, 99.0, 12.0, 37.0, 99.0, -16.0, -43.0, 98.0};
  struct matrix *matrix_a = matrix_from_array(array_a, 3, 3);
  int create_status = unit_test_report("matrix_from_array(array_a, 3, 3)", matrix_a != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  if (matrix_a == NULL) {
    // Nothing to factorize or to free.
    return EXIT_FAILURE;
  }
  // The known factor: L = [[2, 0, 0], [6, 1, 0], [-8, 5, 3]].
  double expected_factor[] = {2.0, 0.0, 0.0, 6.0, 1.0, 0.0, -8.0, 5.0, 3.0};
  struct matrix *factor = matrix_create(3, 3);
  create_status = unit_test_report("matrix_create(3, 3)", factor != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  if (factor == NULL) {
    // Free what exists and fail the suite.
    matrix_destroy(matrix_a);
    return EXIT_FAILURE;
  }
  int factor_status = matrix_cholesky_dest(matrix_a, factor);
  int check_status = unit_test_value("matrix_cholesky_dest(matrix_a, factor) return value", factor_status, 0, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  int item_status = matrix_tests_check_items(factor, 3, 3, expected_factor, "matrix_cholesky_dest(matrix_a, factor)");
  exit_status = unit_test_keep_status(exit_status, item_status);
  // Clear the used memory.
  matrix_destroy(matrix_a);
  matrix_destroy(factor);
  // Return the exit status.
  return exit_status;
}

/**
 * Check the Cholesky factorization of matrices that are not positive-definite:
 * [[1, 2], [2, 1]] has the second pivot 1 - 2 * 2 = -3, the zero matrix is
 * positive semidefinite and [[-4, 0], [0, -4]] is negative-definite; each
 * returns the error value 1.
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int matrix_tests_cholesky_factorization_not_positive_definite(void) {
  printf("------------ Matrix Cholesky factorization of a matrix that is not positive-definite. ------------\n");
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  double array_indefinite[] = {1.0, 2.0, 2.0, 1.0};
  struct matrix *indefinite = matrix_from_array(array_indefinite, 2, 2);
  int create_status = unit_test_report("matrix_from_array(array_indefinite, 2, 2)", indefinite != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  double array_zero[] = {0.0, 0.0, 0.0, 0.0};
  struct matrix *zero_matrix = matrix_from_array(array_zero, 2, 2);
  create_status = unit_test_report("matrix_from_array(array_zero, 2, 2)", zero_matrix != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  double array_negative[] = {-4.0, 0.0, 0.0, -4.0};
  struct matrix *negative = matrix_from_array(array_negative, 2, 2);
  create_status = unit_test_report("matrix_from_array(array_negative, 2, 2)", negative != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  struct matrix *dest = matrix_create(2, 2);
  create_status = unit_test_report("matrix_create(2, 2)", dest != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  if (matrix_tests_cholesky_matrices_missing(indefinite, zero_matrix, negative, dest)) {
    // A creation failed; free what exists and fail the suite.
    matrix_destroy(indefinite);
    matrix_destroy(zero_matrix);
    matrix_destroy(negative);
    matrix_destroy(dest);
    return EXIT_FAILURE;
  }
  // Each matrix below is not positive-definite, so the factorization returns
  // the error value 1.
  int factor_status = matrix_cholesky_dest(indefinite, dest);
  int check_status = unit_test_value("matrix_cholesky_dest(indefinite, dest) return value", factor_status, 1, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  factor_status = matrix_cholesky_dest(zero_matrix, dest);
  check_status = unit_test_value("matrix_cholesky_dest(zero_matrix, dest) return value", factor_status, 1, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  factor_status = matrix_cholesky_dest(negative, dest);
  check_status = unit_test_value("matrix_cholesky_dest(negative, dest) return value", factor_status, 1, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  // Clear the used memory.
  matrix_destroy(indefinite);
  matrix_destroy(zero_matrix);
  matrix_destroy(negative);
  matrix_destroy(dest);
  // Return the exit status.
  return exit_status;
}

/**
 * Check one bad diagonal value of the Cholesky solve: build the case factor
 * from the known factor L = [[2, 0, 0], [6, 1, 0], [-8, 5, 3]] with the bad
 * value on its diagonal, solve the known system, expect the error value 1 and
 * check that the failed solve left the solution as it was.
 *
 * @param struct vector *right_hand_side_vector
 *   The right-hand side of the known system, b = [-20, -43, 192].
 * @param struct vector *solution
 *   The solution the solve writes into; it starts filled with 99.0 and keeps
 *   the fill on the failure.
 * @param int row
 *   The diagonal row position of the case's bad value.
 * @param double value
 *   The bad value to store on the diagonal.
 * @param const char *value_name
 *   The name of the value, for the check's report.
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int matrix_tests_cholesky_check_bad_diagonal(struct vector *right_hand_side_vector, struct vector *solution, int row, double value, const char *value_name) {
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  // The case factor: the known factor, row-major, with the case's bad value
  // replacing its diagonal entry.
  double case_values[] = {2.0, 0.0, 0.0, 6.0, 1.0, 0.0, -8.0, 5.0, 3.0};
  int diagonal_index = (row * 3) + row;
  case_values[diagonal_index] = value;
  struct matrix *case_factor = matrix_from_array(case_values, 3, 3);
  int create_status = unit_test_report("matrix_from_array(case_values, 3, 3)", case_factor != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  if (case_factor == NULL) {
    // The creation failure stands in the exit status; the caller owns the
    // right-hand side and the solution, so it frees them.
    return exit_status;
  }
  // The labels name the case: the value and the diagonal position.
  char case_name[CHOLESKY_CASE_LABEL_SIZE];
  snprintf(case_name, sizeof(case_name), "matrix_cholesky_solve_dest(factor_with_%s_at_%d, right_hand_side_vector, solution)", value_name, row);
  char case_label[CHOLESKY_CASE_LABEL_SIZE];
  snprintf(case_label, sizeof(case_label), "matrix_cholesky_solve_dest(factor_with_%s_at_%d, right_hand_side_vector, solution) return value", value_name, row);
  // The bad diagonal value fails the solve, before anything is written.
  int solve_status = matrix_cholesky_solve_dest(case_factor, right_hand_side_vector, solution);
  int check_status = unit_test_value(case_label, solve_status, 1, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  // The failed solve wrote nothing, so the solution keeps its fill.
  int untouched_status = matrix_tests_cholesky_check_untouched_vector(solution, 3, case_name);
  exit_status = unit_test_keep_status(exit_status, untouched_status);
  matrix_destroy(case_factor);
  // Return the exit status.
  return exit_status;
}

/**
 * Check that the Cholesky solve refuses a factor with a diagonal value that is
 * zero, NaN or infinite, at the first, the middle and the last diagonal entry;
 * each returns the error value 1 and leaves the solution as it was.
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int matrix_tests_cholesky_solve_bad_diagonal_values(void) {
  printf("------------ Matrix Cholesky solve with a bad diagonal value. ------------\n");
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  // Each case replaces one diagonal entry of the known factor with a bad
  // value: the zero, the NaN and the infinity at the first, the middle and
  // the last diagonal entry.
  double bad_values[] = {0.0, NAN, INFINITY, 0.0, NAN, INFINITY, 0.0, NAN, INFINITY};
  int bad_rows[] = {0, 0, 0, 1, 1, 1, 2, 2, 2};
  const char *bad_names[] = {"zero", "NaN", "infinity", "zero", "NaN", "infinity", "zero", "NaN", "infinity"};
  int case_count = sizeof(bad_values) / sizeof(bad_values[0]);
  // The right-hand side of the known system: b = [-20, -43, 192].
  double right_hand_side[] = {-20.0, -43.0, 192.0};
  struct vector *right_hand_side_vector = vector_create(3);
  int create_status = unit_test_report("vector_create(3)", right_hand_side_vector != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  // The solution starts filled with 99.0, a value no expected solution item
  // holds, so a write the solve misses fails the item checks.
  struct vector *solution = vector_create_with_value(3, 99.0);
  create_status = unit_test_report("vector_create_with_value(3, 99.0)", solution != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  if (right_hand_side_vector == NULL || solution == NULL) {
    // A creation failed; free what exists and fail the suite.
    vector_destroy(right_hand_side_vector);
    vector_destroy(solution);
    return EXIT_FAILURE;
  }
  const int set_status = unit_test_set_vector_items(right_hand_side_vector, right_hand_side, 3);
  exit_status = unit_test_keep_status(exit_status, set_status);
  // Each case checks one bad diagonal value of the known factor.
  for (int i = 0; i < case_count; i++) {
    int case_status = matrix_tests_cholesky_check_bad_diagonal(right_hand_side_vector, solution, bad_rows[i], bad_values[i], bad_names[i]);
    exit_status = unit_test_keep_status(exit_status, case_status);
  }
  // Clear the used memory.
  vector_destroy(right_hand_side_vector);
  vector_destroy(solution);
  // Return the exit status.
  return exit_status;
}

/**
 * Check the solve with the Cholesky factorization against the known answer:
 * with the factor L = [[2, 0, 0], [6, 1, 0], [-8, 5, 3]] of the matrix
 * A = [[4, 12, -16], [12, 37, -43], [-16, -43, 98]], the system A x = b with
 * b = [-20, -43, 192] has the known solution x = [1, 2, 3].
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int matrix_tests_cholesky_solve(void) {
  printf("------------ Matrix Cholesky solve. ------------\n");
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  // The known factor of A: L = [[2, 0, 0], [6, 1, 0], [-8, 5, 3]], row-major.
  double factor_values[] = {2.0, 0.0, 0.0, 6.0, 1.0, 0.0, -8.0, 5.0, 3.0};
  struct matrix *factor = matrix_from_array(factor_values, 3, 3);
  int create_status = unit_test_report("matrix_from_array(factor_values, 3, 3)", factor != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  // The right-hand side b = A * [1, 2, 3]: row 0 is 4 + 24 - 48 = -20, row 1
  // is 12 + 74 - 129 = -43 and row 2 is -16 - 86 + 294 = 192.
  double right_hand_side[] = {-20.0, -43.0, 192.0};
  struct vector *right_hand_side_vector = vector_create(3);
  create_status = unit_test_report("vector_create(3)", right_hand_side_vector != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  // The solution starts filled with 99.0, a value no expected solution item
  // holds, so a write the solve misses fails the item checks.
  struct vector *solution = vector_create(3);
  create_status = unit_test_report("vector_create(3)", solution != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  if (factor == NULL || right_hand_side_vector == NULL || solution == NULL) {
    // A creation failed; free what exists and fail the suite.
    matrix_destroy(factor);
    vector_destroy(right_hand_side_vector);
    vector_destroy(solution);
    return EXIT_FAILURE;
  }
  const int set_status = unit_test_set_vector_items(right_hand_side_vector, right_hand_side, 3);
  exit_status = unit_test_keep_status(exit_status, set_status);
  int fill_status = vector_fill(solution, 99.0);
  int check_status = unit_test_value("vector_fill(solution, 99.0) return value", fill_status, 0, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  // The solve with the known factor writes the solution into the vector.
  int solve_status = matrix_cholesky_solve_dest(factor, right_hand_side_vector, solution);
  check_status = unit_test_value("matrix_cholesky_solve_dest(factor, right_hand_side_vector, solution) return value", solve_status, 0, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  vector_println(solution);
  int solution_status = matrix_tests_cholesky_check_solution(solution, "matrix_cholesky_solve_dest(factor, right_hand_side_vector, solution)");
  exit_status = unit_test_keep_status(exit_status, solution_status);
  // Clear the used memory.
  matrix_destroy(factor);
  vector_destroy(right_hand_side_vector);
  vector_destroy(solution);
  // Return the exit status.
  return exit_status;
}

/**
 * Check the solve that follows the factorization, the workflow the issue asks
 * for: the factorization writes the factor of
 * A = [[4, 12, -16], [12, 37, -43], [-16, -43, 98]], the solve uses that
 * factor and returns the known solution x = [1, 2, 3] for b = [-20, -43, 192].
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int matrix_tests_cholesky_solve_after_factorization(void) {
  printf("------------ Matrix Cholesky solve after the factorization. ------------\n");
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  // The matrix to factorize: A = [[4, 12, -16], [12, 37, -43], [-16, -43, 98]].
  double matrix_values[] = {4.0, 12.0, -16.0, 12.0, 37.0, -43.0, -16.0, -43.0, 98.0};
  struct matrix *matrix_a = matrix_from_array(matrix_values, 3, 3);
  int create_status = unit_test_report("matrix_from_array(matrix_values, 3, 3)", matrix_a != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  struct matrix *factor = matrix_create(3, 3);
  create_status = unit_test_report("matrix_create(3, 3)", factor != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  // The right-hand side b = A * [1, 2, 3] = [-20, -43, 192].
  double right_hand_side[] = {-20.0, -43.0, 192.0};
  struct vector *right_hand_side_vector = vector_create(3);
  create_status = unit_test_report("vector_create(3)", right_hand_side_vector != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  // The solution starts filled with 99.0, a value no expected solution item
  // holds, so a write the solve misses fails the item checks.
  struct vector *solution = vector_create(3);
  create_status = unit_test_report("vector_create(3)", solution != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  if (matrix_tests_cholesky_mixed_objects_missing(matrix_a, factor, right_hand_side_vector, solution)) {
    // A creation failed; free what exists and fail the suite.
    matrix_destroy(matrix_a);
    matrix_destroy(factor);
    vector_destroy(right_hand_side_vector);
    vector_destroy(solution);
    return EXIT_FAILURE;
  }
  const int set_status = unit_test_set_vector_items(right_hand_side_vector, right_hand_side, 3);
  exit_status = unit_test_keep_status(exit_status, set_status);
  int fill_status = vector_fill(solution, 99.0);
  int check_status = unit_test_value("vector_fill(solution, 99.0) return value", fill_status, 0, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  // The factorization writes the factor of A into the matrix.
  int factor_status = matrix_cholesky_dest(matrix_a, factor);
  check_status = unit_test_value("matrix_cholesky_dest(matrix_a, factor) return value", factor_status, 0, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  // The solve with that factor writes the solution into the vector.
  int solve_status = matrix_cholesky_solve_dest(factor, right_hand_side_vector, solution);
  check_status = unit_test_value("matrix_cholesky_solve_dest(factor, right_hand_side_vector, solution) return value", solve_status, 0, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  vector_println(solution);
  int solution_status = matrix_tests_cholesky_check_solution(solution, "matrix_cholesky_solve_dest(factor, right_hand_side_vector, solution)");
  exit_status = unit_test_keep_status(exit_status, solution_status);
  // Clear the used memory.
  matrix_destroy(matrix_a);
  matrix_destroy(factor);
  vector_destroy(right_hand_side_vector);
  vector_destroy(solution);
  // Return the exit status.
  return exit_status;
}

/**
 * Check the Cholesky solve with a missing operand: a NULL factor, right-hand
 * side or solution each return the error value 1.
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int matrix_tests_cholesky_solve_missing_operands(void) {
  printf("------------ Matrix Cholesky solve with a missing operand. ------------\n");
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  // The known factor of A: L = [[2, 0, 0], [6, 1, 0], [-8, 5, 3]], row-major.
  double factor_values[] = {2.0, 0.0, 0.0, 6.0, 1.0, 0.0, -8.0, 5.0, 3.0};
  struct matrix *factor = matrix_from_array(factor_values, 3, 3);
  int create_status = unit_test_report("matrix_from_array(factor_values, 3, 3)", factor != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  // The right-hand side of the known system: b = [-20, -43, 192].
  double right_hand_side[] = {-20.0, -43.0, 192.0};
  struct vector *right_hand_side_vector = vector_create(3);
  create_status = unit_test_report("vector_create(3)", right_hand_side_vector != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  // The solution starts filled with 99.0, a value no expected solution item
  // holds, so a write the solve misses fails the item checks.
  struct vector *solution = vector_create_with_value(3, 99.0);
  create_status = unit_test_report("vector_create_with_value(3, 99.0)", solution != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  if (factor == NULL || right_hand_side_vector == NULL || solution == NULL) {
    // A creation failed; free what exists and fail the suite.
    matrix_destroy(factor);
    vector_destroy(right_hand_side_vector);
    vector_destroy(solution);
    return EXIT_FAILURE;
  }
  const int set_status = unit_test_set_vector_items(right_hand_side_vector, right_hand_side, 3);
  exit_status = unit_test_keep_status(exit_status, set_status);
  // A missing factor, right-hand side or solution fails the solve.
  int solve_status = matrix_cholesky_solve_dest(NULL, right_hand_side_vector, solution);
  int check_status = unit_test_value("matrix_cholesky_solve_dest(NULL, right_hand_side_vector, solution) return value", solve_status, 1, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  // The failure is found before writing, so the solution keeps its fill.
  int untouched_status = matrix_tests_cholesky_check_untouched_vector(solution, 3, "matrix_cholesky_solve_dest(NULL, right_hand_side_vector, solution)");
  exit_status = unit_test_keep_status(exit_status, untouched_status);
  solve_status = matrix_cholesky_solve_dest(factor, NULL, solution);
  check_status = unit_test_value("matrix_cholesky_solve_dest(factor, NULL, solution) return value", solve_status, 1, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  untouched_status = matrix_tests_cholesky_check_untouched_vector(solution, 3, "matrix_cholesky_solve_dest(factor, NULL, solution)");
  exit_status = unit_test_keep_status(exit_status, untouched_status);
  solve_status = matrix_cholesky_solve_dest(factor, right_hand_side_vector, NULL);
  check_status = unit_test_value("matrix_cholesky_solve_dest(factor, right_hand_side_vector, NULL) return value", solve_status, 1, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  // Clear the used memory.
  matrix_destroy(factor);
  vector_destroy(right_hand_side_vector);
  vector_destroy(solution);
  // Return the exit status.
  return exit_status;
}

/**
 * Check the Cholesky solve with a factor that cannot be solved with: a
 * non-square 3-by-2 factor and a 3-by-3 factor with a zero diagonal value
 * each return the error value 1.
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int matrix_tests_cholesky_solve_bad_factor(void) {
  printf("------------ Matrix Cholesky solve with a bad factor. ------------\n");
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  // A 3-by-2 factor is not square.
  double rectangular_values[] = {2.0, 0.0, 0.0, 6.0, 1.0, 0.0};
  struct matrix *rectangular = matrix_from_array(rectangular_values, 3, 2);
  int create_status = unit_test_report("matrix_from_array(rectangular_values, 3, 2)", rectangular != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  // A 3-by-3 factor with a zero diagonal value at (1, 1).
  double zero_diagonal_values[] = {2.0, 0.0, 0.0, 6.0, 0.0, 0.0, -8.0, 0.0, 3.0};
  struct matrix *zero_diagonal = matrix_from_array(zero_diagonal_values, 3, 3);
  create_status = unit_test_report("matrix_from_array(zero_diagonal_values, 3, 3)", zero_diagonal != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  // The right-hand side of the known system: b = [-20, -43, 192].
  double right_hand_side[] = {-20.0, -43.0, 192.0};
  struct vector *right_hand_side_vector = vector_create(3);
  create_status = unit_test_report("vector_create(3)", right_hand_side_vector != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  // The solution starts filled with 99.0, a value no expected solution item
  // holds, so a write the solve misses fails the item checks.
  struct vector *solution = vector_create_with_value(3, 99.0);
  create_status = unit_test_report("vector_create_with_value(3, 99.0)", solution != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  if (matrix_tests_cholesky_mixed_objects_missing(rectangular, zero_diagonal, right_hand_side_vector, solution)) {
    // A creation failed; free what exists and fail the suite.
    matrix_destroy(rectangular);
    matrix_destroy(zero_diagonal);
    vector_destroy(right_hand_side_vector);
    vector_destroy(solution);
    return EXIT_FAILURE;
  }
  const int set_status = unit_test_set_vector_items(right_hand_side_vector, right_hand_side, 3);
  exit_status = unit_test_keep_status(exit_status, set_status);
  // A non-square factor fails the solve.
  int solve_status = matrix_cholesky_solve_dest(rectangular, right_hand_side_vector, solution);
  int check_status = unit_test_value("matrix_cholesky_solve_dest(rectangular, right_hand_side_vector, solution) return value", solve_status, 1, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  // The failure is found before writing, so the solution keeps its fill.
  int untouched_status = matrix_tests_cholesky_check_untouched_vector(solution, 3, "matrix_cholesky_solve_dest(rectangular, right_hand_side_vector, solution)");
  exit_status = unit_test_keep_status(exit_status, untouched_status);
  // A zero diagonal value would divide by zero, so the solve fails on it.
  solve_status = matrix_cholesky_solve_dest(zero_diagonal, right_hand_side_vector, solution);
  check_status = unit_test_value("matrix_cholesky_solve_dest(zero_diagonal, right_hand_side_vector, solution) return value", solve_status, 1, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  untouched_status = matrix_tests_cholesky_check_untouched_vector(solution, 3, "matrix_cholesky_solve_dest(zero_diagonal, right_hand_side_vector, solution)");
  exit_status = unit_test_keep_status(exit_status, untouched_status);
  // Clear the used memory.
  matrix_destroy(rectangular);
  matrix_destroy(zero_diagonal);
  vector_destroy(right_hand_side_vector);
  vector_destroy(solution);
  // Return the exit status.
  return exit_status;
}

/**
 * Check that the Cholesky solve refuses a right-hand side of another size:
 * the 3-by-3 factor with a right-hand side of 2 and of 4 values each return
 * the error value 1 and leave the solution as it was; the size check refuses
 * a right-hand side before it reads it, so the values hold no meaning.
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int matrix_tests_cholesky_solve_right_hand_side_sizes(void) {
  printf("------------ Matrix Cholesky solve with a right-hand side of another size. ------------\n");
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  // The known factor of A: L = [[2, 0, 0], [6, 1, 0], [-8, 5, 3]], row-major.
  double factor_values[] = {2.0, 0.0, 0.0, 6.0, 1.0, 0.0, -8.0, 5.0, 3.0};
  struct matrix *factor = matrix_from_array(factor_values, 3, 3);
  int create_status = unit_test_report("matrix_from_array(factor_values, 3, 3)", factor != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  // The solution starts filled with 99.0, a value no expected solution item
  // holds, so a write the solve misses fails the item checks.
  struct vector *solution = vector_create_with_value(3, 99.0);
  create_status = unit_test_report("vector_create_with_value(3, 99.0)", solution != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  // The right-hand sides of 2 and of 4 values: neither has the factor's size,
  // and the size check refuses them before it reads them.
  struct vector *short_right_hand_side = vector_create(2);
  create_status = unit_test_report("vector_create(2)", short_right_hand_side != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  struct vector *long_right_hand_side = vector_create(4);
  create_status = unit_test_report("vector_create(4)", long_right_hand_side != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  struct vector *size_objects[] = {solution, short_right_hand_side, long_right_hand_side};
  if (matrix_tests_cholesky_objects_missing(factor, size_objects, 3)) {
    // An object is missing; free what exists and fail the suite.
    matrix_destroy(factor);
    vector_destroy(solution);
    vector_destroy(short_right_hand_side);
    vector_destroy(long_right_hand_side);
    return EXIT_FAILURE;
  }
  // A right-hand side of 2 values does not match the 3-by-3 factor.
  int solve_status = matrix_cholesky_solve_dest(factor, short_right_hand_side, solution);
  int check_status = unit_test_value("matrix_cholesky_solve_dest(factor, short_right_hand_side, solution) return value", solve_status, 1, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  // The failure is found before writing, so the solution keeps its fill.
  int untouched_status = matrix_tests_cholesky_check_untouched_vector(solution, 3, "matrix_cholesky_solve_dest(factor, short_right_hand_side, solution)");
  exit_status = unit_test_keep_status(exit_status, untouched_status);
  // A right-hand side of 4 values does not match the 3-by-3 factor either.
  solve_status = matrix_cholesky_solve_dest(factor, long_right_hand_side, solution);
  check_status = unit_test_value("matrix_cholesky_solve_dest(factor, long_right_hand_side, solution) return value", solve_status, 1, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  untouched_status = matrix_tests_cholesky_check_untouched_vector(solution, 3, "matrix_cholesky_solve_dest(factor, long_right_hand_side, solution)");
  exit_status = unit_test_keep_status(exit_status, untouched_status);
  // Clear the used memory.
  matrix_destroy(factor);
  vector_destroy(solution);
  vector_destroy(short_right_hand_side);
  vector_destroy(long_right_hand_side);
  // Return the exit status.
  return exit_status;
}

/**
 * Check that the Cholesky solve refuses a solution of another size: the
 * 3-by-3 factor with a solution of 2 and of 4 values each return the error
 * value 1 and leave the solution as it was; the size check refuses a solution
 * before it writes anything.
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int matrix_tests_cholesky_solve_solution_sizes(void) {
  printf("------------ Matrix Cholesky solve with a solution of another size. ------------\n");
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  // The known factor of A: L = [[2, 0, 0], [6, 1, 0], [-8, 5, 3]], row-major.
  double factor_values[] = {2.0, 0.0, 0.0, 6.0, 1.0, 0.0, -8.0, 5.0, 3.0};
  struct matrix *factor = matrix_from_array(factor_values, 3, 3);
  int create_status = unit_test_report("matrix_from_array(factor_values, 3, 3)", factor != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  // The right-hand side the factor solves with: its zeros stand in for the
  // known system's, the check under test is the solution's size.
  struct vector *right_hand_side_vector = vector_create(3);
  create_status = unit_test_report("vector_create(3)", right_hand_side_vector != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  // The solutions of 2 and of 4 values, filled with 99.0, a value no expected
  // solution item holds, so a write the solve misses fails the item checks.
  struct vector *short_solution = vector_create_with_value(2, 99.0);
  create_status = unit_test_report("vector_create_with_value(2, 99.0)", short_solution != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  struct vector *long_solution = vector_create_with_value(4, 99.0);
  create_status = unit_test_report("vector_create_with_value(4, 99.0)", long_solution != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  struct vector *size_objects[] = {right_hand_side_vector, short_solution, long_solution};
  if (matrix_tests_cholesky_objects_missing(factor, size_objects, 3)) {
    // An object is missing; free what exists and fail the suite.
    matrix_destroy(factor);
    vector_destroy(right_hand_side_vector);
    vector_destroy(short_solution);
    vector_destroy(long_solution);
    return EXIT_FAILURE;
  }
  // A solution of 2 values does not match the 3-by-3 factor.
  int solve_status = matrix_cholesky_solve_dest(factor, right_hand_side_vector, short_solution);
  int check_status = unit_test_value("matrix_cholesky_solve_dest(factor, right_hand_side_vector, short_solution) return value", solve_status, 1, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  // The failure is found before writing, so the solution keeps its fill.
  int untouched_status = matrix_tests_cholesky_check_untouched_vector(short_solution, 2, "matrix_cholesky_solve_dest(factor, right_hand_side_vector, short_solution)");
  exit_status = unit_test_keep_status(exit_status, untouched_status);
  // A solution of 4 values does not match the 3-by-3 factor either.
  solve_status = matrix_cholesky_solve_dest(factor, right_hand_side_vector, long_solution);
  check_status = unit_test_value("matrix_cholesky_solve_dest(factor, right_hand_side_vector, long_solution) return value", solve_status, 1, 0.0);
  exit_status = unit_test_keep_status(exit_status, check_status);
  untouched_status = matrix_tests_cholesky_check_untouched_vector(long_solution, 4, "matrix_cholesky_solve_dest(factor, right_hand_side_vector, long_solution)");
  exit_status = unit_test_keep_status(exit_status, untouched_status);
  // Clear the used memory.
  matrix_destroy(factor);
  vector_destroy(right_hand_side_vector);
  vector_destroy(short_solution);
  vector_destroy(long_solution);
  // Return the exit status.
  return exit_status;
}

/**
 * Run the test sections of the Cholesky factorization and of its solver.
 *
 * @return int
 *   The constant that represents the exit status.
 */
static int matrix_tests_run_cholesky_sections(void) {
  int exit_status = EXIT_SUCCESS;
  int section_status = matrix_tests_cholesky_factorization();
  exit_status = unit_test_keep_status(exit_status, section_status);
  section_status = matrix_tests_cholesky_factorization_on_a_one_by_one();
  exit_status = unit_test_keep_status(exit_status, section_status);
  section_status = matrix_tests_cholesky_factorization_missing_operands();
  exit_status = unit_test_keep_status(exit_status, section_status);
  section_status = matrix_tests_cholesky_factorization_non_square_matrix();
  exit_status = unit_test_keep_status(exit_status, section_status);
  section_status = matrix_tests_cholesky_factorization_mismatched_dimensions();
  exit_status = unit_test_keep_status(exit_status, section_status);
  section_status = matrix_tests_cholesky_factorization_non_finite_pivot();
  exit_status = unit_test_keep_status(exit_status, section_status);
  section_status = matrix_tests_cholesky_factorization_ignores_the_upper_triangle();
  exit_status = unit_test_keep_status(exit_status, section_status);
  section_status = matrix_tests_cholesky_factorization_not_positive_definite();
  exit_status = unit_test_keep_status(exit_status, section_status);
  section_status = matrix_tests_cholesky_solve();
  exit_status = unit_test_keep_status(exit_status, section_status);
  section_status = matrix_tests_cholesky_solve_after_factorization();
  exit_status = unit_test_keep_status(exit_status, section_status);
  section_status = matrix_tests_cholesky_solve_missing_operands();
  exit_status = unit_test_keep_status(exit_status, section_status);
  section_status = matrix_tests_cholesky_solve_bad_factor();
  exit_status = unit_test_keep_status(exit_status, section_status);
  section_status = matrix_tests_cholesky_solve_bad_diagonal_values();
  exit_status = unit_test_keep_status(exit_status, section_status);
  section_status = matrix_tests_cholesky_solve_right_hand_side_sizes();
  exit_status = unit_test_keep_status(exit_status, section_status);
  section_status = matrix_tests_cholesky_solve_solution_sizes();
  exit_status = unit_test_keep_status(exit_status, section_status);
  // Return the exit status.
  return exit_status;
}

/**
 * Run every matrix test section on the two 3 * 3 matrices and keep the exit
 * status of every section.
 *
 * @param struct matrix *matrix_a
 *   The first 3 * 3 matrix of the sections.
 * @param struct matrix *matrix_b
 *   The second 3 * 3 matrix of the sections.
 * @param double *array_a
 *   Pointer to the first value of the array that holds the matrix_a values.
 * @param double *array_b
 *   Pointer to the first value of the array that holds the matrix_b values.
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int matrix_tests_run_sections(struct matrix *matrix_a, struct matrix *matrix_b, double *array_a, double *array_b) {
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  // Run the sections. The scalar multiplication section scales matrix_a in
  // place, so the sections after it see the scaled matrix_a.
  int section_status = matrix_tests_setters_and_getters(matrix_a, matrix_b, array_a, array_b);
  exit_status = unit_test_keep_status(exit_status, section_status);
  section_status = matrix_tests_scalar_multiplication(matrix_a);
  exit_status = unit_test_keep_status(exit_status, section_status);
  section_status = matrix_tests_scalar_multiplication_on_zero_matrix();
  exit_status = unit_test_keep_status(exit_status, section_status);
  section_status = matrix_tests_addition_and_subtraction(matrix_a, matrix_b);
  exit_status = unit_test_keep_status(exit_status, section_status);
  section_status = matrix_tests_addition_and_subtraction_on_zero_matrices();
  exit_status = unit_test_keep_status(exit_status, section_status);
  section_status = matrix_tests_print_never_filled();
  exit_status = unit_test_keep_status(exit_status, section_status);
  section_status = matrix_tests_multiplication();
  exit_status = unit_test_keep_status(exit_status, section_status);
  section_status = matrix_tests_square_multiplication(matrix_a, matrix_b);
  exit_status = unit_test_keep_status(exit_status, section_status);
  section_status = matrix_tests_matrix_by_vector();
  exit_status = unit_test_keep_status(exit_status, section_status);
  section_status = matrix_tests_nested_operations();
  exit_status = unit_test_keep_status(exit_status, section_status);
  section_status = matrix_tests_fills();
  exit_status = unit_test_keep_status(exit_status, section_status);
  section_status = matrix_tests_copy();
  exit_status = unit_test_keep_status(exit_status, section_status);
  section_status = matrix_tests_casting();
  exit_status = unit_test_keep_status(exit_status, section_status);
  section_status = matrix_tests_create_random();
  exit_status = unit_test_keep_status(exit_status, section_status);
  section_status = matrix_tests_fill_random();
  exit_status = unit_test_keep_status(exit_status, section_status);
  section_status = matrix_tests_random_limits();
  exit_status = unit_test_keep_status(exit_status, section_status);
  section_status = matrix_tests_missing_operand_results(matrix_a, matrix_b);
  exit_status = unit_test_keep_status(exit_status, section_status);
  section_status = matrix_tests_missing_operand_status(matrix_a, matrix_b);
  exit_status = unit_test_keep_status(exit_status, section_status);
  section_status = matrix_tests_create();
  exit_status = unit_test_keep_status(exit_status, section_status);
  section_status = matrix_tests_set();
  exit_status = unit_test_keep_status(exit_status, section_status);
  section_status = matrix_tests_check_boundaries();
  exit_status = unit_test_keep_status(exit_status, section_status);
  section_status = matrix_tests_dest_operations();
  exit_status = unit_test_keep_status(exit_status, section_status);
  section_status = matrix_tests_transpose();
  exit_status = unit_test_keep_status(exit_status, section_status);
  section_status = matrix_tests_run_cholesky_sections();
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
int matrix_tests(void) {
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  // Create two matrices of 3 * 3 elements from arrays.
  int rows = 3;
  int columns = 3;

  double array_a[3][3] = {
      {1, 2, 3},
      {5, 6, 7},
      {9, 10, 11}};
  struct matrix *matrix_a = matrix_from_array(&array_a[0][0], rows, columns);
  int create_status = unit_test_report("matrix_from_array(array_a, 3, 3)", matrix_a != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);

  double array_b[3][3] = {
      {12, 20, 3},
      {45, 6, 9},
      {9, 5, 11}};
  struct matrix *matrix_b = matrix_from_array(&array_b[0][0], rows, columns);
  create_status = unit_test_report("matrix_from_array(array_b, 3, 3)", matrix_b != NULL, "gives a result");
  exit_status = unit_test_keep_status(exit_status, create_status);
  if (matrix_a == NULL || matrix_b == NULL) {
    // Every section needs both matrices; free what exists and fail.
    matrix_destroy(matrix_a);
    matrix_destroy(matrix_b);
    return EXIT_FAILURE;
  }

  // Run the sections and keep the exit status of every check.
  int section_status = matrix_tests_run_sections(matrix_a, matrix_b, &array_a[0][0], &array_b[0][0]);
  exit_status = unit_test_keep_status(exit_status, section_status);

  // Clear the used memory.
  matrix_destroy(matrix_a);
  matrix_destroy(matrix_b);

  // Return the exit status of every check.
  return exit_status;
}
