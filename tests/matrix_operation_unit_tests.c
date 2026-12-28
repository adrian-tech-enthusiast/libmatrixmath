/**
 * @file matrix_operation_unit_tests.c
 * @brief The tests of what is calculated with matrices.
 */

#include <stdio.h>
#include <stdlib.h>
#include <test.h>
#include "../include/matrixmath.h"
#include "matrix_operation_unit_tests.h"
#include "test_checks.h"

/**
 * The most values that a matrix here has.
 */
#define MOST_VALUES 18

/**
 * A matrix that stands in a table.
 */
struct table {

  /**
   * The number of rows.
   *
   * @var int rows.
   */
  int rows;

  /**
   * The number of columns.
   *
   * @var int columns.
   */
  int columns;

  /**
   * The values, row after row.
   *
   * @var double values[MOST_VALUES].
   */
  double values[MOST_VALUES];
};

/**
 * An operation with two matrices that returns a new one.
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
   * @var struct matrix* (*operation)(const struct matrix *, const struct matrix *).
   */
  struct matrix* (*operation)(const struct matrix *, const struct matrix *);

  /**
   * The first matrix.
   *
   * @var struct table a.
   */
  struct table a;

  /**
   * The second matrix.
   *
   * @var struct table b.
   */
  struct table b;

  /**
   * The result.
   *
   * @var struct table expected.
   */
  struct table expected;
};

/**
 * The operations that return a new matrix.
 */
static const struct result_case result_cases[] = {
  {"matrix_add()", matrix_add, {2, 3, {4.5, 9.0, 13.5, 22.5, 27.0, 31.5}}, {2, 3, {12.0, 20.0, 3.0, 45.0, 6.0, 9.0}}, {2, 3, {16.5, 29.0, 16.5, 67.5, 33.0, 40.5}}},
  {"matrix_add() of one column", matrix_add, {3, 1, {-6.0, 175.0, 133.0}}, {3, 1, {1.0, 2.0, 3.0}}, {3, 1, {-5.0, 177.0, 136.0}}},
  {"matrix_add() of zeros", matrix_add, {3, 3, {0.0}}, {3, 3, {0.0}}, {3, 3, {0.0}}},
  {"matrix_sub()", matrix_sub, {2, 3, {16.5, 29.0, 16.5, 67.5, 33.0, 40.5}}, {2, 3, {12.0, 20.0, 3.0, 45.0, 6.0, 9.0}}, {2, 3, {4.5, 9.0, 13.5, 22.5, 27.0, 31.5}}},
  {"matrix_sub() of zeros", matrix_sub, {3, 3, {0.0}}, {3, 3, {0.0}}, {3, 3, {0.0}}},
  {"matrix_mul() of 2x2 and 2x3", matrix_mul, {2, 2, {1.0, 1.0, 2.0, 2.0}}, {2, 3, {1.0, 1.0, 1.0, 2.0, 2.0, 2.0}}, {2, 3, {3.0, 3.0, 3.0, 6.0, 6.0, 6.0}}},
  {"matrix_mul() of 3x3 and 3x3", matrix_mul, {3, 3, {4.5, 9.0, 13.5, 22.5, 27.0, 31.5, 40.5, 45.0, 49.5}}, {3, 3, {12.0, 20.0, 3.0, 45.0, 6.0, 9.0, 9.0, 5.0, 11.0}}, {3, 3, {580.5, 211.5, 243.0, 1768.5, 769.5, 657.0, 2956.5, 1327.5, 1071.0}}},
  {"matrix_mul() of 3x6 and 6x1", matrix_mul, {3, 6, {0.0, 0.0, 0.0, 0.0, 0.0, -1.0, 5.0, 6.0, 7.0, 8.0, 9.0, 10.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0}}, {6, 1, {1.0, 2.0, 3.0, 4.0, 5.0, 6.0}}, {3, 1, {-6.0, 175.0, 133.0}}},
};

/**
 * Check the operations that return a new matrix.
 *
 * @return int
 *   The number of failures.
 */
static int check_results(void) {
  int failure_count = 0;
  for (size_t i = 0; i < sizeof(result_cases) / sizeof(result_cases[0]); i++) {
    struct result_case test = result_cases[i];
    const struct matrix a = make_matrix(test.a.values, test.a.rows, test.a.columns);
    const struct matrix b = make_matrix(test.b.values, test.b.rows, test.b.columns);
    const struct matrix expected = make_matrix(test.expected.values, test.expected.rows, test.expected.columns);
    struct matrix *result = test.operation(&a, &b);
    failure_count += check_matrix_values(test.name, result, &expected);
    matrix_destroy(result);
  }
  return failure_count;
}

/**
 * An operation with two matrices that writes into a matrix of the caller. The
 * operands are [1, 2, 3; 4, 5, 6] and [10, 20, 30; 40, 50, 60].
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
   * @var int (*operation)(const struct matrix *, const struct matrix *, struct matrix *).
   */
  int (*operation)(const struct matrix *, const struct matrix *, struct matrix *);

  /**
   * The result.
   *
   * @var struct table expected.
   */
  struct table expected;
};

/**
 * The operations that write into a matrix of the caller.
 */
static const struct destination_case destination_cases[] = {
  {"matrix_add_dest()", matrix_add_dest, {2, 3, {11.0, 22.0, 33.0, 44.0, 55.0, 66.0}}},
  {"matrix_sub_dest()", matrix_sub_dest, {2, 3, {-9.0, -18.0, -27.0, -36.0, -45.0, -54.0}}},
};

/**
 * Check one operation with three destinations: a matrix of its own, the first
 * operand and the second one.
 *
 * @param struct destination_case test
 *   The operation.
 *
 * @return int
 *   The number of failures.
 */
static int check_three_destinations(struct destination_case test) {
  static const char *const places[] = {"a matrix of its own", "the first operand", "the second operand"};
  const struct matrix expected = make_matrix(test.expected.values, test.expected.rows, test.expected.columns);
  int failure_count = 0;
  for (int i = 0; i < 3; i++) {
    struct table tables[] = {{2, 3, {EARLIER_VALUE}}, {2, 3, {1.0, 2.0, 3.0, 4.0, 5.0, 6.0}}, {2, 3, {10.0, 20.0, 30.0, 40.0, 50.0, 60.0}}};
    const struct matrix a = make_matrix(tables[1].values, tables[1].rows, tables[1].columns);
    const struct matrix b = make_matrix(tables[2].values, tables[2].rows, tables[2].columns);
    struct matrix dest = make_matrix(tables[i].values, tables[i].rows, tables[i].columns);
    int result = test.operation(&a, &b, &dest);
    char name[NAME_SIZE];
    (void)snprintf(name, sizeof(name), "%s into %s", test.name, places[i]); // A name that is cut still names the function.
    failure_count += unit_test_report(name, result == 0, "returns 0");
    failure_count += check_matrix_values(name, &dest, &expected);
  }
  return failure_count;
}

/**
 * Check the operations that write into a matrix of the caller.
 *
 * @return int
 *   The number of failures.
 */
static int check_destinations(void) {
  int failure_count = 0;
  for (size_t i = 0; i < sizeof(destination_cases) / sizeof(destination_cases[0]); i++) {
    failure_count += check_three_destinations(destination_cases[i]);
  }
  return failure_count;
}

/**
 * Multiply a matrix by a number: into a new matrix, into another one and into
 * itself.
 *
 * @return int
 *   The number of failures.
 */
static int check_scalar_products(void) {
  struct table table = {2, 3, {1.0, 2.0, 3.0, 5.0, 6.0, 7.0}};
  struct table dest_table = {2, 3, {EARLIER_VALUE}};
  struct table expected_table = {2, 3, {4.5, 9.0, 13.5, 22.5, 27.0, 31.5}};
  struct matrix matrix = make_matrix(table.values, table.rows, table.columns);
  struct matrix dest = make_matrix(dest_table.values, dest_table.rows, dest_table.columns);
  const struct matrix expected = make_matrix(expected_table.values, expected_table.rows, expected_table.columns);
  struct matrix *result = matrix_scalar_mul(4.5, &matrix);
  int failure_count = check_matrix_values("matrix_scalar_mul()", result, &expected);
  matrix_destroy(result);
  int dest_result = matrix_scalar_mul_dest(4.5, &matrix, &dest);
  int own_result = matrix_scalar_mul_dest(4.5, &matrix, &matrix);
  failure_count += unit_test_report("matrix_scalar_mul_dest(), also into its operand,", dest_result == 0 && own_result == 0, "returns 0");
  failure_count += check_matrix_values("matrix_scalar_mul_dest() into a matrix of its own", &dest, &expected);
  failure_count += check_matrix_values("matrix_scalar_mul_dest() into its operand", &matrix, &expected);
  return failure_count;
}

/**
 * Multiply a matrix of zeros by a number.
 *
 * @return int
 *   The number of failures.
 */
static int check_scalar_product_of_zeros(void) {
  struct table zeros = {3, 3, {0.0}};
  const struct matrix matrix = make_matrix(zeros.values, zeros.rows, zeros.columns);
  struct matrix *result = matrix_scalar_mul(4.5, &matrix);
  int failure_count = check_matrix_values("matrix_scalar_mul() of zeros", result, &matrix);
  matrix_destroy(result);
  return failure_count;
}

/**
 * Multiply a matrix of 3 rows and 6 columns by a vector.
 *
 * @return int
 *   The number of failures.
 */
static int check_product_with_vector(void) {
  struct table table = {3, 6, {1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 2.0, 2.0, 2.0, 2.0, 2.0, 2.0, 3.0, 3.0, 3.0, 3.0, 3.0, 3.0}};
  double values[] = {1.0, 2.0, 3.0, 4.0, 5.0, 6.0};
  const double expected[] = {21.0, 42.0, 63.0};
  const struct matrix matrix = make_matrix(table.values, table.rows, table.columns);
  const struct vector vector = {.items = values, .count = 6};
  struct vector *product = matrix_mul_vector(&matrix, &vector);
  int failure_count = check_vector_values("matrix_mul_vector() of 3x6 and 6 values", product, expected, 3);
  vector_destroy(product);
  return failure_count;
}

/**
 * Multiply with two rows whose sums depend on the order of the additions, because 1e16 + 1
 * is rounded to 1e16. From the first product to the last, the sums are 1 and 0. The other
 * way round, they are 0 and 1.
 *
 * @return int
 *   The number of failures.
 */
static int check_order_of_additions(void) {
  double values[] = {1e16, -1e16, 1.0, 1.0, 1e16, -1e16};
  double ones[] = {1.0, 1.0, 1.0};
  double sums[] = {1.0, 0.0};
  const struct matrix rows = make_matrix(values, 2, 3);
  const struct matrix column = make_matrix(ones, 3, 1);
  const struct vector vector = make_vector(ones, 3);
  const struct matrix expected = make_matrix(sums, 2, 1);
  struct matrix *matrix_product = matrix_mul(&rows, &column);
  struct vector *vector_product = matrix_mul_vector(&rows, &vector);
  int failure_count = check_matrix_values("the sums of matrix_mul() from the first product to the last", matrix_product, &expected);
  failure_count += check_vector_values("the sums of matrix_mul_vector() from the first product to the last", vector_product, sums, 2);
  matrix_destroy(matrix_product);
  vector_destroy(vector_product);
  return failure_count;
}

/**
 * Transpose a matrix of 2 rows and 3 columns.
 *
 * @return int
 *   The number of failures.
 */
static int check_transposition(void) {
  struct table table = {2, 3, {1.0, 2.0, 3.0, 4.0, 5.0, 6.0}};
  struct table expected_table = {3, 2, {1.0, 4.0, 2.0, 5.0, 3.0, 6.0}};
  const struct matrix matrix = make_matrix(table.values, table.rows, table.columns);
  const struct matrix expected = make_matrix(expected_table.values, expected_table.rows, expected_table.columns);
  struct matrix *transposed = matrix_transpose(&matrix);
  int failure_count = check_matrix_values("matrix_transpose()", transposed, &expected);
  matrix_destroy(transposed);
  return failure_count;
}

/** {@inheritdoc} */
int run_matrix_operation_unit_tests(void) {
  int failure_count = check_results();
  failure_count += check_destinations();
  failure_count += check_scalar_products();
  failure_count += check_scalar_product_of_zeros();
  failure_count += check_product_with_vector();
  failure_count += check_order_of_additions();
  failure_count += check_transposition();
  return (failure_count == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}
