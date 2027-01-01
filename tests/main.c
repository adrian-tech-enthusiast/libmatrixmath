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
#include <allocator_counter_groups.h>
#include <test.h>
#include "allocation_unit_tests.h"
#include "cholesky_factor_unit_tests.h"
#include "cholesky_solution_unit_tests.h"
#include "empty_object_unit_tests.h"
#include "matrix_operation_unit_tests.h"
#include "matrix_unit_tests.h"
#include "operation_refusal_unit_tests.h"
#include "overlap_unit_tests.h"
#include "rounding_unit_tests.h"
#include "rows_unit_tests.h"
#include "status_unit_tests.h"
#include "text_unit_tests.h"
#include "vector_operation_unit_tests.h"
#include "vector_unit_tests.h"

/**
 * Run every group. A group that leaves a block of memory or an open file fails.
 *
 * @return int
 *   EXIT_SUCCESS when every check passed, otherwise EXIT_FAILURE.
 */
int main(void) {
  static const struct unit_test_group groups[] = {
    {"vectors", run_vector_unit_tests, NULL},
    {"operations with vectors", run_vector_operation_unit_tests, NULL},
    {"matrices", run_matrix_unit_tests, NULL},
    {"operations with matrices", run_matrix_operation_unit_tests, NULL},
    {"sums over the rows of a table", run_rows_unit_tests, NULL},
    {"the Cholesky factorization", run_cholesky_factor_unit_tests, NULL},
    {"the solve with a Cholesky factor", run_cholesky_solution_unit_tests, NULL},
    {"numbers that round", run_rounding_unit_tests, NULL},
    {"what the functions refuse", run_operation_refusal_unit_tests, NULL},
    {"objects without values", run_empty_object_unit_tests, NULL},
    {"objects that share memory", run_overlap_unit_tests, NULL},
    {"texts of vectors and matrices", run_text_unit_tests, NULL},
    {"the sentences for the statuses", run_status_unit_tests, NULL},
    {"missing memory", run_allocation_unit_tests, NULL},
  };
  return allocator_counter_run_groups(groups, sizeof(groups) / sizeof(groups[0]));
}
