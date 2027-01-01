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
 * @file main.c
 * @brief The unit tests of libmatrixmath.
 */

#include <stddef.h>
#include <stdlib.h>
#include <allocator_counter.h>
#include <test.h>
#include "allocation_unit_tests.h"
#include "cholesky_factor_unit_tests.h"
#include "cholesky_solution_unit_tests.h"
#include "empty_object_unit_tests.h"
#include "matrix_operation_unit_tests.h"
#include "matrix_unit_tests.h"
#include "operation_refusal_unit_tests.h"
#include "overlap_unit_tests.h"
#include "random_fill_unit_tests.h"
#include "vector_operation_unit_tests.h"
#include "vector_unit_tests.h"

/**
 * Count the blocks of memory that the program has now.
 *
 * @param const void *counter
 *   The counter, a struct allocator_counter.
 *
 * @return size_t
 *   The number of blocks.
 */
static size_t count_blocks(const void *counter) {
  return allocator_counter_blocks(counter);
}

/**
 * Run every group. A group that leaves a block of memory or an open file fails.
 *
 * @return int
 *   EXIT_SUCCESS when every check passed, otherwise EXIT_FAILURE.
 */
int main(void) {
  struct allocator_counter *counter = allocator_counter_of_program();
  if (allocator_counter_install(counter) != ALLOCATOR_OK) {
    (void)unit_test_report("the counter", 0, "stands before malloc()"); // The program ends with a failure anyway.
    return EXIT_FAILURE;
  }
  static const struct unit_test_group groups[] = {
    {"vectors", run_vector_unit_tests},
    {"operations with vectors", run_vector_operation_unit_tests},
    {"matrices", run_matrix_unit_tests},
    {"operations with matrices", run_matrix_operation_unit_tests},
    {"the Cholesky factorization", run_cholesky_factor_unit_tests},
    {"the solve with a Cholesky factor", run_cholesky_solution_unit_tests},
    {"random fills", run_random_fill_unit_tests},
    {"what the functions refuse", run_operation_refusal_unit_tests},
    {"objects without values", run_empty_object_unit_tests},
    {"objects that share memory", run_overlap_unit_tests},
    {"missing memory", run_allocation_unit_tests},
  };
  return unit_test_run_groups(groups, sizeof(groups) / sizeof(groups[0]), count_blocks, counter);
}
