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
 * @file matrix_rows.c
 * @brief Three sums of products over the rows of a table.
 */

#include <stdbool.h>
#include <stddef.h>
#include <allocator_overlap.h>
#include <allocator_size.h>
#include <num.h>
#include <num_rows.h>
#include "../include/matrixmath_rows.h"
#include "../include/matrixmath_status_codes.h"

/**
 * The rows that are multiplied by a vector side by side. A processor can begin the next addition of
 * one sum only when the last one has ended, so it works on several sums meanwhile. On one machine,
 * 32 rows with 15 columns took a quarter less time than one after the other. With 8 rows, tables
 * with many rows gain a little more, and those with 4 rows lose it.
 */
#define ROWS_PER_PASS 4

/**
 * The rows whose squares are added in one go. Their multiples stand in an array of 4 KiB meanwhile.
 */
#define ROWS_PER_GROUP 32

/**
 * Tell whether some rows are there.
 *
 * @param const struct matrix_rows *rows
 *   The rows, or NULL.
 *
 * @return bool
 *   True when there is at least one value.
 */
static bool has_values(const struct matrix_rows *rows) {
  if (rows == NULL || rows->values == NULL) {
    return false;
  }
  return rows->row_count > 0 && rows->column_count > 0;
}

/**
 * Tell whether an array can take the sums of some rows. It can't be a part of the numbers that are
 * read, because each of them is needed for several sums. Arrays that are larger than the memory
 * can't be apart either, so they are refused too.
 *
 * @param const struct matrix_rows *rows
 *   The rows. They have values.
 * @param const double *numbers
 *   The vector or the factors, or NULL.
 * @param size_t number_count
 *   How many there are.
 * @param const double *sums
 *   The array for the sums, or NULL.
 * @param size_t sum_count
 *   How many there are, or SIZE_MAX for a number that doesn't fit into a size_t.
 *
 * @return bool
 *   True when both arrays are there, and the sums share no memory with the others.
 */
static bool can_take_sums(const struct matrix_rows *rows, const double *numbers, size_t number_count, const double *sums, size_t sum_count) {
  if (numbers == NULL || sums == NULL) {
    return false;
  }
  size_t value_count = allocator_size_multiply(rows->row_count, rows->column_count);
  const struct allocator_block blocks[] = {
    allocator_read_doubles(rows->values, value_count),
    allocator_read_doubles(numbers, number_count),
    allocator_written_doubles(sums, sum_count),
  };
  return allocator_are_apart(blocks, sizeof(blocks) / sizeof(blocks[0]));
}

/**
 * Multiply ROWS_PER_PASS rows by a vector, side by side. Each product has the bits of
 * num_dot_product().
 *
 * @param const double *values
 *   The rows, one after the other.
 * @param const double *vector
 *   The vector.
 * @param double *products_out
 *   The place for one number for each row.
 * @param size_t column_count
 *   The number of columns.
 */
static void multiply_pass(const double *values, const double *vector, double *products_out, size_t column_count) {
  double sums[ROWS_PER_PASS] = {0.0};
  for (size_t column = 0; column < column_count; column++) {
    for (size_t row = 0; row < ROWS_PER_PASS; row++) {
      double product = values[(row * column_count) + column] * vector[column];
      sums[row] += product;
    }
  }
  num_copy(sums, products_out, ROWS_PER_PASS);
}

/** {@inheritdoc} */
enum matrix_status matrix_rows_multiply_vector_into(const struct matrix_rows *rows, const double *vector, double *products_out) {
  if (!has_values(rows) || !can_take_sums(rows, vector, rows->column_count, products_out, rows->row_count)) {
    return MATRIX_BAD_ARGUMENT;
  }
  size_t passes_end = rows->row_count - (rows->row_count % ROWS_PER_PASS);
  for (size_t row = 0; row < passes_end; row += ROWS_PER_PASS) {
    multiply_pass(&rows->values[row * rows->column_count], vector, &products_out[row], rows->column_count);
  }
  for (size_t row = passes_end; row < rows->row_count; row++) {
    products_out[row] = num_dot_product(&rows->values[row * rows->column_count], vector, rows->column_count);
  }
  return MATRIX_OK;
}

/** {@inheritdoc} */
enum matrix_status matrix_rows_add_multiples(const struct matrix_rows *rows, const double *factors, double *sums) {
  if (!has_values(rows) || !can_take_sums(rows, factors, rows->row_count, sums, rows->column_count)) {
    return MATRIX_BAD_ARGUMENT;
  }
  const struct num_multiples multiples = {
    .factors = factors,
    .factor_step = 1,
    .rows = rows->values,
    .row_step = rows->column_count,
    .row_count = rows->row_count,
  };
  num_add_multiples(&multiples, sums, rows->column_count);
  return MATRIX_OK;
}

/**
 * Add the squares of a group of rows to some columns of the sums, which stand side by side.
 *
 * Each row of the sums gets the multiples of the group, and their factors are the values in one
 * column of the group. So num_add_multiples() can add four of them in one pass, in their order.
 *
 * @param const struct matrix_rows *group
 *   The rows, at most ROWS_PER_GROUP.
 * @param const double *factors
 *   The factors, one for each row of the group.
 * @param size_t start
 *   The first of the columns. They are NUM_SUMS_PER_BLOCK, or those that are left.
 * @param double *sums
 *   All of the sums.
 */
static void add_columns_of_squares(const struct matrix_rows *group, const double *factors, size_t start, double *sums) {
  double multiples[ROWS_PER_GROUP * NUM_SUMS_PER_BLOCK];
  size_t block_count = num_smaller_size(NUM_SUMS_PER_BLOCK, group->column_count - start);
  for (size_t row = 0; row < group->row_count; row++) {
    const double *values = &group->values[(row * group->column_count) + start];
    num_scale(factors[row], values, &multiples[row * NUM_SUMS_PER_BLOCK], block_count);
  }
  struct num_multiples products = {.factor_step = group->column_count, .rows = multiples, .row_step = NUM_SUMS_PER_BLOCK, .row_count = group->row_count};
  for (size_t i = start; i < group->column_count; i++) {
    size_t count = num_smaller_size(block_count, i - start + 1);
    products.factors = &group->values[i];
    num_add_multiples(&products, &sums[(i * group->column_count) + start], count);
  }
}

/** {@inheritdoc} */
enum matrix_status matrix_rows_add_squares(const struct matrix_rows *rows, const double *factors, double *sums) {
  if (!has_values(rows)) {
    return MATRIX_BAD_ARGUMENT;
  }
  size_t sum_count = allocator_size_multiply(rows->column_count, rows->column_count);
  if (!can_take_sums(rows, factors, rows->row_count, sums, sum_count)) {
    return MATRIX_BAD_ARGUMENT;
  }
  struct matrix_rows group = {.column_count = rows->column_count};
  for (size_t row = 0; row < rows->row_count; row += ROWS_PER_GROUP) {
    group.values = &rows->values[row * rows->column_count];
    group.row_count = num_smaller_size(ROWS_PER_GROUP, rows->row_count - row);
    for (size_t start = 0; start < rows->column_count; start += NUM_SUMS_PER_BLOCK) {
      add_columns_of_squares(&group, &factors[row], start, sums);
    }
  }
  return MATRIX_OK;
}
