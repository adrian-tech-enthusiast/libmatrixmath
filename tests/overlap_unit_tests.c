/*
  +----------------------------------------------------------------------+
  | Copyright 2024-2026 Adrián Morelos                                   |
  +----------------------------------------------------------------------+
  | This source file is subject to the Apache License 2.0 that is        |
  | bundled with this package in the file LICENSE, and is available      |
  | through the World Wide Web at                                        |
  | <https://www.apache.org/licenses/LICENSE-2.0>.                       |
  |                                                                      |
  | SPDX-License-Identifier: Apache-2.0                                  |
  +----------------------------------------------------------------------+
  | Author: Adrián Morelos <https://github.com/adrian-tech-enthusiast>   |
  +----------------------------------------------------------------------+
*/

/**
 * @file overlap_unit_tests.c
 * @brief The tests of objects that share memory.
 */

#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <test.h>
#include "../include/matrixmath.h"
#include "overlap_unit_tests.h"
#include "test_checks.h"

/**
 * The number of values of each operand here: a vector of 4 values, or a matrix
 * of 2 rows and 2 columns.
 */
#define VALUE_COUNT 4

/**
 * The number of values in the room. The operand stands in the middle third, so
 * that the destination can begin at each place from right before it to right
 * behind it.
 */
#define ROOM_COUNT (3 * VALUE_COUNT)

/**
 * Where the operand begins in the room.
 */
#define OPERAND_START VALUE_COUNT

/**
 * The values of the operand. As a matrix, they are positive definite.
 */
static const double operand_values[VALUE_COUNT] = {4.0, 2.0, 2.0, 5.0};

/**
 * The values of the second operand, which stands outside of the room.
 */
static double other_values[VALUE_COUNT] = {1.0, 3.0, 5.0, 7.0};

/**
 * Add the vector as the first operand.
 *
 * @param double *operand
 *   The values of the operand in the room.
 * @param double *dest
 *   The place for the results.
 *
 * @return enum matrix_status
 *   What the function returned.
 */
static enum matrix_status add_first_vector(double *operand, double *dest) {
  struct vector a = make_vector(operand, VALUE_COUNT);
  struct vector b = make_vector(other_values, VALUE_COUNT);
  struct vector sums = make_vector(dest, VALUE_COUNT);
  return vector_add_dest(&a, &b, &sums);
}

/**
 * Add the vector as the second operand.
 *
 * @param double *operand
 *   The values of the operand in the room.
 * @param double *dest
 *   The place for the results.
 *
 * @return enum matrix_status
 *   What the function returned.
 */
static enum matrix_status add_second_vector(double *operand, double *dest) {
  struct vector a = make_vector(other_values, VALUE_COUNT);
  struct vector b = make_vector(operand, VALUE_COUNT);
  struct vector sums = make_vector(dest, VALUE_COUNT);
  return vector_add_dest(&a, &b, &sums);
}

/**
 * Subtract from the vector.
 *
 * @param double *operand
 *   The values of the operand in the room.
 * @param double *dest
 *   The place for the results.
 *
 * @return enum matrix_status
 *   What the function returned.
 */
static enum matrix_status subtract_from_vector(double *operand, double *dest) {
  struct vector a = make_vector(operand, VALUE_COUNT);
  struct vector b = make_vector(other_values, VALUE_COUNT);
  struct vector differences = make_vector(dest, VALUE_COUNT);
  return vector_sub_dest(&a, &b, &differences);
}

/**
 * Subtract the vector.
 *
 * @param double *operand
 *   The values of the operand in the room.
 * @param double *dest
 *   The place for the results.
 *
 * @return enum matrix_status
 *   What the function returned.
 */
static enum matrix_status subtract_vector(double *operand, double *dest) {
  struct vector a = make_vector(other_values, VALUE_COUNT);
  struct vector b = make_vector(operand, VALUE_COUNT);
  struct vector differences = make_vector(dest, VALUE_COUNT);
  return vector_sub_dest(&a, &b, &differences);
}

/**
 * Multiply the vector as the first operand, value by value.
 *
 * @param double *operand
 *   The values of the operand in the room.
 * @param double *dest
 *   The place for the results.
 *
 * @return enum matrix_status
 *   What the function returned.
 */
static enum matrix_status multiply_first_vector(double *operand, double *dest) {
  struct vector a = make_vector(operand, VALUE_COUNT);
  struct vector b = make_vector(other_values, VALUE_COUNT);
  struct vector products = make_vector(dest, VALUE_COUNT);
  return vector_hadamard_product_dest(&a, &b, &products);
}

/**
 * Multiply the vector as the second operand, value by value.
 *
 * @param double *operand
 *   The values of the operand in the room.
 * @param double *dest
 *   The place for the results.
 *
 * @return enum matrix_status
 *   What the function returned.
 */
static enum matrix_status multiply_second_vector(double *operand, double *dest) {
  struct vector a = make_vector(other_values, VALUE_COUNT);
  struct vector b = make_vector(operand, VALUE_COUNT);
  struct vector products = make_vector(dest, VALUE_COUNT);
  return vector_hadamard_product_dest(&a, &b, &products);
}

/**
 * Subtract the vector from a number.
 *
 * @param double *operand
 *   The values of the operand in the room.
 * @param double *dest
 *   The place for the results.
 *
 * @return enum matrix_status
 *   What the function returned.
 */
static enum matrix_status subtract_from_number(double *operand, double *dest) {
  struct vector vector = make_vector(operand, VALUE_COUNT);
  struct vector differences = make_vector(dest, VALUE_COUNT);
  return vector_scalar_sub_dest(&vector, 3.0, &differences);
}

/**
 * Multiply the vector by a number.
 *
 * @param double *operand
 *   The values of the operand in the room.
 * @param double *dest
 *   The place for the results.
 *
 * @return enum matrix_status
 *   What the function returned.
 */
static enum matrix_status scale_vector(double *operand, double *dest) {
  struct vector vector = make_vector(operand, VALUE_COUNT);
  struct vector products = make_vector(dest, VALUE_COUNT);
  return vector_scalar_mul_dest(&vector, 3.0, &products);
}

/**
 * Copy the vector.
 *
 * @param double *operand
 *   The values of the operand in the room.
 * @param double *dest
 *   The place for the results.
 *
 * @return enum matrix_status
 *   What the function returned.
 */
static enum matrix_status copy_vector(double *operand, double *dest) {
  struct vector source = make_vector(operand, VALUE_COUNT);
  struct vector copy = make_vector(dest, VALUE_COUNT);
  return vector_copy(&source, &copy);
}

/**
 * Add the matrix as the first operand.
 *
 * @param double *operand
 *   The values of the operand in the room.
 * @param double *dest
 *   The place for the results.
 *
 * @return enum matrix_status
 *   What the function returned.
 */
static enum matrix_status add_first_matrix(double *operand, double *dest) {
  struct matrix a = make_matrix(operand, 2, 2);
  struct matrix b = make_matrix(other_values, 2, 2);
  struct matrix sums = make_matrix(dest, 2, 2);
  return matrix_add_dest(&a, &b, &sums);
}

/**
 * Add the matrix as the second operand.
 *
 * @param double *operand
 *   The values of the operand in the room.
 * @param double *dest
 *   The place for the results.
 *
 * @return enum matrix_status
 *   What the function returned.
 */
static enum matrix_status add_second_matrix(double *operand, double *dest) {
  struct matrix a = make_matrix(other_values, 2, 2);
  struct matrix b = make_matrix(operand, 2, 2);
  struct matrix sums = make_matrix(dest, 2, 2);
  return matrix_add_dest(&a, &b, &sums);
}

/**
 * Subtract from the matrix.
 *
 * @param double *operand
 *   The values of the operand in the room.
 * @param double *dest
 *   The place for the results.
 *
 * @return enum matrix_status
 *   What the function returned.
 */
static enum matrix_status subtract_from_matrix(double *operand, double *dest) {
  struct matrix a = make_matrix(operand, 2, 2);
  struct matrix b = make_matrix(other_values, 2, 2);
  struct matrix differences = make_matrix(dest, 2, 2);
  return matrix_sub_dest(&a, &b, &differences);
}

/**
 * Subtract the matrix.
 *
 * @param double *operand
 *   The values of the operand in the room.
 * @param double *dest
 *   The place for the results.
 *
 * @return enum matrix_status
 *   What the function returned.
 */
static enum matrix_status subtract_matrix(double *operand, double *dest) {
  struct matrix a = make_matrix(other_values, 2, 2);
  struct matrix b = make_matrix(operand, 2, 2);
  struct matrix differences = make_matrix(dest, 2, 2);
  return matrix_sub_dest(&a, &b, &differences);
}

/**
 * Multiply the matrix by a number.
 *
 * @param double *operand
 *   The values of the operand in the room.
 * @param double *dest
 *   The place for the results.
 *
 * @return enum matrix_status
 *   What the function returned.
 */
static enum matrix_status scale_matrix(double *operand, double *dest) {
  struct matrix matrix = make_matrix(operand, 2, 2);
  struct matrix products = make_matrix(dest, 2, 2);
  return matrix_scalar_mul_dest(&matrix, 3.0, &products);
}

/**
 * Multiply by a matrix on the right: the operand is the matrix on the left.
 *
 * @param double *operand
 *   The values of the operand in the room.
 * @param double *dest
 *   The place for the results.
 *
 * @return enum matrix_status
 *   What the function returned.
 */
static enum matrix_status multiply_left_matrix(double *operand, double *dest) {
  struct matrix a = make_matrix(operand, 2, 2);
  struct matrix b = make_matrix(other_values, 2, 2);
  struct matrix product = make_matrix(dest, 2, 2);
  return matrix_mul_dest(&a, &b, &product);
}

/**
 * Multiply by a matrix on the left: the operand is the matrix on the right.
 *
 * @param double *operand
 *   The values of the operand in the room.
 * @param double *dest
 *   The place for the results.
 *
 * @return enum matrix_status
 *   What the function returned.
 */
static enum matrix_status multiply_right_matrix(double *operand, double *dest) {
  struct matrix a = make_matrix(other_values, 2, 2);
  struct matrix b = make_matrix(operand, 2, 2);
  struct matrix product = make_matrix(dest, 2, 2);
  return matrix_mul_dest(&a, &b, &product);
}

/**
 * Multiply a matrix with one column by a vector with one value: the operand is the matrix.
 *
 * @param double *operand
 *   The values of the operand in the room.
 * @param double *dest
 *   The place for the results.
 *
 * @return enum matrix_status
 *   What the function returned.
 */
static enum matrix_status multiply_matrix_by_vector(double *operand, double *dest) {
  struct matrix matrix = make_matrix(operand, VALUE_COUNT, 1);
  struct vector vector = make_vector(other_values, 1);
  struct vector product = make_vector(dest, VALUE_COUNT);
  return matrix_mul_vector_dest(&matrix, &vector, &product);
}

/**
 * Multiply a matrix of zeros by the vector.
 *
 * @param double *operand
 *   The values of the operand in the room.
 * @param double *dest
 *   The place for the results.
 *
 * @return enum matrix_status
 *   What the function returned.
 */
static enum matrix_status multiply_vector_by_matrix(double *operand, double *dest) {
  double zeros[VALUE_COUNT * VALUE_COUNT] = {0.0};
  struct matrix matrix = make_matrix(zeros, VALUE_COUNT, VALUE_COUNT);
  struct vector vector = make_vector(operand, VALUE_COUNT);
  struct vector product = make_vector(dest, VALUE_COUNT);
  return matrix_mul_vector_dest(&matrix, &vector, &product);
}

/**
 * Transpose the matrix.
 *
 * @param double *operand
 *   The values of the operand in the room.
 * @param double *dest
 *   The place for the results.
 *
 * @return enum matrix_status
 *   What the function returned.
 */
static enum matrix_status transpose_matrix(double *operand, double *dest) {
  struct matrix matrix = make_matrix(operand, 2, 2);
  struct matrix transposed = make_matrix(dest, 2, 2);
  return matrix_transpose_dest(&matrix, &transposed);
}

/**
 * Copy the matrix.
 *
 * @param double *operand
 *   The values of the operand in the room.
 * @param double *dest
 *   The place for the results.
 *
 * @return enum matrix_status
 *   What the function returned.
 */
static enum matrix_status copy_matrix(double *operand, double *dest) {
  struct matrix source = make_matrix(operand, 2, 2);
  struct matrix copy = make_matrix(dest, 2, 2);
  return matrix_copy(&source, &copy);
}

/**
 * Set a matrix from an array.
 *
 * @param double *operand
 *   The array in the room.
 * @param double *dest
 *   The values of the matrix.
 *
 * @return enum matrix_status
 *   What the function returned.
 */
static enum matrix_status fill_from_array(double *operand, double *dest) {
  const struct matrix source = make_matrix(operand, 2, 2);
  struct matrix matrix = make_matrix(dest, 2, 2);
  return matrix_fill_from_array(&matrix, source.items, source.row_count, source.column_count);
}

/**
 * Factor the matrix.
 *
 * @param double *operand
 *   The values of the operand in the room.
 * @param double *dest
 *   The place for the results.
 *
 * @return enum matrix_status
 *   What the function returned.
 */
static enum matrix_status factor_matrix(double *operand, double *dest) {
  struct matrix a = make_matrix(operand, 2, 2);
  struct matrix factor = make_matrix(dest, 2, 2);
  return matrix_cholesky_dest(&a, &factor);
}

/**
 * Solve with the vector as the right-hand side. The factor has 1 on its diagonal
 * and 0 elsewhere.
 *
 * @param double *operand
 *   The values of the operand in the room.
 * @param double *dest
 *   The place for the results.
 *
 * @return enum matrix_status
 *   What the function returned.
 */
static enum matrix_status solve_with_vector(double *operand, double *dest) {
  double factor_values[VALUE_COUNT * VALUE_COUNT] = {0.0};
  for (size_t i = 0; i < VALUE_COUNT; i++) {
    factor_values[i * VALUE_COUNT + i] = 1.0;
  }
  const struct matrix factor = {.items = factor_values, .row_count = VALUE_COUNT, .column_count = VALUE_COUNT};
  struct vector b = make_vector(operand, VALUE_COUNT);
  struct vector solution = make_vector(dest, VALUE_COUNT);
  return matrix_cholesky_solve_dest(&factor, &b, &solution);
}

/**
 * A call with one operand and a destination in the room.
 */
struct overlap_case {

  /**
   * The function, and which operand stands in the room.
   *
   * @var const char *name.
   */
  const char *name;

  /**
   * The call.
   *
   * @var enum matrix_status (*call)(double *operand, double *dest).
   */
  enum matrix_status (*call)(double *operand, double *dest);

  /**
   * 1 when the destination may be the operand itself, otherwise 0.
   *
   * @var bool may_replace_operand.
   */
  bool may_replace_operand;
};

/**
 * The calls: each function that writes into an object of the caller, with each of
 * its operands.
 */
static const struct overlap_case overlap_cases[] = {
  {"vector_add_dest() with a", add_first_vector, true},
  {"vector_add_dest() with b", add_second_vector, true},
  {"vector_sub_dest() with a", subtract_from_vector, true},
  {"vector_sub_dest() with b", subtract_vector, true},
  {"vector_hadamard_product_dest() with a", multiply_first_vector, true},
  {"vector_hadamard_product_dest() with b", multiply_second_vector, true},
  {"vector_scalar_mul_dest()", scale_vector, true},
  {"vector_scalar_sub_dest()", subtract_from_number, true},
  {"vector_copy()", copy_vector, true},
  {"matrix_add_dest() with a", add_first_matrix, true},
  {"matrix_add_dest() with b", add_second_matrix, true},
  {"matrix_sub_dest() with a", subtract_from_matrix, true},
  {"matrix_sub_dest() with b", subtract_matrix, true},
  {"matrix_mul_dest() with a", multiply_left_matrix, false},
  {"matrix_mul_dest() with b", multiply_right_matrix, false},
  {"matrix_scalar_mul_dest()", scale_matrix, true},
  {"matrix_mul_vector_dest() with the matrix", multiply_matrix_by_vector, false},
  {"matrix_mul_vector_dest() with the vector", multiply_vector_by_matrix, false},
  {"matrix_transpose_dest()", transpose_matrix, false},
  {"matrix_copy()", copy_matrix, true},
  {"matrix_fill_from_array()", fill_from_array, true},
  {"matrix_cholesky_dest()", factor_matrix, true},
  {"matrix_cholesky_solve_dest() with b", solve_with_vector, true},
};

/**
 * Write the values that stand in the room before a call: the operand in the
 * middle, and other numbers around it.
 *
 * @param double *room
 *   The room, with ROOM_COUNT values.
 */
static void prepare_room(double *room) {
  for (size_t i = 0; i < ROOM_COUNT; i++) {
    room[i] = EARLIER_VALUE;
  }
  for (size_t i = 0; i < VALUE_COUNT; i++) {
    room[OPERAND_START + i] = operand_values[i];
  }
}

/**
 * Make a call with a destination that begins at one place of the room. It is
 * refused when it begins inside the operand or ends there, and nothing changes
 * then. The places right before the operand and right behind it are allowed. The place
 * of the operand itself is allowed for the operations that say so.
 *
 * @param const struct overlap_case *test
 *   The call.
 * @param size_t dest_start
 *   Where the destination begins.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_place(const struct overlap_case *test, size_t dest_start) {
  double room[ROOM_COUNT];
  double earlier_room[ROOM_COUNT];
  prepare_room(room);
  prepare_room(earlier_room);
  enum matrix_status status = test->call(&room[OPERAND_START], &room[dest_start]);
  int distance = (int)dest_start - OPERAND_START;
  char name[NAME_SIZE];
  (void)snprintf(name, sizeof(name), "%s and a destination %d values from it", test->name, distance); // The room is enough for each case.
  bool is_operand = (distance == 0);
  bool is_apart = (distance == -VALUE_COUNT || distance == VALUE_COUNT);
  if (is_apart || (is_operand && test->may_replace_operand)) {
    return unit_test_report(name, "is allowed", status == MATRIX_OK);
  }
  size_t failure_count = unit_test_report(name, "is refused", status == MATRIX_BAD_ARGUMENT);
  failure_count += unit_test_array(name, room, earlier_room, ROOM_COUNT);
  return failure_count;
}

/**
 * Make each call with a destination at each place of the room.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_places(void) {
  size_t failure_count = 0;
  for (size_t i = 0; i < sizeof(overlap_cases) / sizeof(overlap_cases[0]); i++) {
    for (size_t dest_start = 0; dest_start <= ROOM_COUNT - VALUE_COUNT; dest_start++) {
      failure_count += check_place(&overlap_cases[i], dest_start);
    }
  }
  return failure_count;
}

/**
 * Multiply a row of 4 values by a column of ones: the operand is the row.
 *
 * @param double *operand
 *   The 4 values in the room.
 * @param double *dest
 *   The place for the product, which has one value.
 *
 * @return enum matrix_status
 *   What the function returned.
 */
static enum matrix_status multiply_row_by_ones(double *operand, double *dest) {
  double ones[] = {1.0, 1.0, 1.0, 1.0};
  struct matrix row = make_matrix(operand, 1, 4);
  struct matrix column = make_matrix(ones, 4, 1);
  struct matrix product = make_matrix(dest, 1, 1);
  return matrix_mul_dest(&row, &column, &product);
}

/**
 * Multiply a row of ones by a column of 4 values: the operand is the column.
 *
 * @param double *operand
 *   The 4 values in the room.
 * @param double *dest
 *   The place for the product, which has one value.
 *
 * @return enum matrix_status
 *   What the function returned.
 */
static enum matrix_status multiply_ones_by_column(double *operand, double *dest) {
  double ones[] = {1.0, 1.0, 1.0, 1.0};
  struct matrix row = make_matrix(ones, 1, 4);
  struct matrix column = make_matrix(operand, 4, 1);
  struct matrix product = make_matrix(dest, 1, 1);
  return matrix_mul_dest(&row, &column, &product);
}

/**
 * Multiply a matrix with one row by a vector of ones: the operand is the matrix.
 *
 * @param double *operand
 *   The 4 values in the room.
 * @param double *dest
 *   The place for the product, which has one value.
 *
 * @return enum matrix_status
 *   What the function returned.
 */
static enum matrix_status multiply_row_by_vector(double *operand, double *dest) {
  double ones[] = {1.0, 1.0, 1.0, 1.0};
  struct matrix row = make_matrix(operand, 1, 4);
  struct vector vector = make_vector(ones, 4);
  struct vector product = make_vector(dest, 1);
  return matrix_mul_vector_dest(&row, &vector, &product);
}

/**
 * Multiply a matrix with one row of ones by a vector: the operand is the vector.
 *
 * @param double *operand
 *   The 4 values in the room.
 * @param double *dest
 *   The place for the product, which has one value.
 *
 * @return enum matrix_status
 *   What the function returned.
 */
static enum matrix_status multiply_ones_by_vector(double *operand, double *dest) {
  double ones[] = {1.0, 1.0, 1.0, 1.0};
  struct matrix row = make_matrix(ones, 1, 4);
  struct vector vector = make_vector(operand, 4);
  struct vector product = make_vector(dest, 1);
  return matrix_mul_vector_dest(&row, &vector, &product);
}

/**
 * The products with one value, of an operand with 4.
 */
static const struct overlap_case small_products[] = {
  {"matrix_mul_dest() with a row", multiply_row_by_ones, false},
  {"matrix_mul_dest() with a column", multiply_ones_by_column, false},
  {"matrix_mul_vector_dest() with a row", multiply_row_by_vector, false},
  {"matrix_mul_vector_dest() with a vector", multiply_ones_by_vector, false},
};

/**
 * Write a product with one value to one place of a room, in which the operand has the places
 * 1 to 4. So the two have different sizes, and each place of the operand is refused.
 *
 * @param const struct overlap_case *test
 *   The product.
 * @param size_t dest_start
 *   The place, from 0 to 5.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_small_product(const struct overlap_case *test, size_t dest_start) {
  double room[] = {EARLIER_VALUE, 4.0, 2.0, 2.0, 5.0, EARLIER_VALUE};
  double expected_room[] = {EARLIER_VALUE, 4.0, 2.0, 2.0, 5.0, EARLIER_VALUE};
  bool is_apart = (dest_start == 0 || dest_start == 5);
  if (is_apart) {
    expected_room[dest_start] = 13.0;
  }
  enum matrix_status status = test->call(&room[1], &room[dest_start]);
  enum matrix_status expected_status = is_apart ? MATRIX_OK : MATRIX_BAD_ARGUMENT;
  char name[NAME_SIZE];
  (void)snprintf(name, sizeof(name), "%s at 1 to 4, and the product at place %zu,", test->name, dest_start); // The room is enough for each case.
  size_t failure_count = unit_test_report(name, is_apart ? "is allowed" : "is refused", status == expected_status);
  failure_count += unit_test_array(name, room, expected_room, 6);
  return failure_count;
}

/**
 * Write each product with one value to each place of the room.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_small_products(void) {
  size_t failure_count = 0;
  for (size_t i = 0; i < sizeof(small_products) / sizeof(small_products[0]); i++) {
    for (size_t dest_start = 0; dest_start <= 5; dest_start++) {
      failure_count += check_small_product(&small_products[i], dest_start);
    }
  }
  return failure_count;
}

/**
 * Solve with a solution that begins at one place of a room in which the factor
 * stands too. Here the place of the factor itself is refused as well: the solution
 * would take the place of values that are still needed.
 *
 * The factor [2, 0; 1, 2] begins at place 2, and b = [8, 12] has the solution
 * [1, 2].
 *
 * @param size_t solution_start
 *   Where the solution begins.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_solution_place(size_t solution_start) {
  double room[] = {EARLIER_VALUE, EARLIER_VALUE, 2.0, 0.0, 1.0, 2.0, EARLIER_VALUE, EARLIER_VALUE};
  const double earlier_room[] = {EARLIER_VALUE, EARLIER_VALUE, 2.0, 0.0, 1.0, 2.0, EARLIER_VALUE, EARLIER_VALUE};
  const double expected[] = {1.0, 2.0};
  double b_values[] = {8.0, 12.0};
  const struct matrix factor = {.items = &room[2], .row_count = 2, .column_count = 2};
  const struct vector b = {.items = b_values, .count = 2};
  struct vector solution = {.items = &room[solution_start], .count = 2};
  enum matrix_status status = matrix_cholesky_solve_dest(&factor, &b, &solution);
  char name[NAME_SIZE];
  (void)snprintf(name, sizeof(name), "a solution at place %zu, and the factor at 2 to 5,", solution_start); // The room is enough for each case.
  if (solution_start == 0 || solution_start == 6) {
    size_t failure_count = unit_test_report(name, "is allowed", status == MATRIX_OK);
    return failure_count + check_vector_values(name, &solution, expected, 2);
  }
  size_t failure_count = unit_test_report(name, "is refused", status == MATRIX_BAD_ARGUMENT);
  failure_count += unit_test_array(name, room, earlier_room, 8);
  return failure_count;
}

/** {@inheritdoc} */
size_t run_overlap_unit_tests(void) {
  size_t failure_count = check_places();
  failure_count += check_small_products();
  for (size_t solution_start = 0; solution_start <= 6; solution_start++) {
    failure_count += check_solution_place(solution_start);
  }
  return failure_count;
}
