/**
 * @file unit_test_checks.h
 * @brief What the unit tests share: checks of whole objects, and lists of calls.
 */
#ifndef UNIT_TEST_CHECKS_H
#define UNIT_TEST_CHECKS_H

#include <stddef.h>
#include "../include/matrixmath.h"

/**
 * What stands in a destination before a call. No result of the tests has it.
 */
#define UNIT_TEST_EARLIER_VALUE 99.0

/**
 * A check: it prints a line for each thing it looks at.
 *
 * @return int
 *   EXIT_SUCCESS when all of them passed, otherwise EXIT_FAILURE.
 */
typedef int (*unit_test_check)(void);

/**
 * A call that has to return 1, and what it returned.
 */
struct unit_test_refused_call {

  /**
   * The call, such as "vector_fill() without a vector".
   *
   * @var const char *name.
   */
  const char *name;

  /**
   * What it returned.
   *
   * @var int status.
   */
  int status;
};

/**
 * A call that has to return NULL, and what it returned.
 */
struct unit_test_refused_result {

  /**
   * The call, such as "vector_add() without the first vector".
   *
   * @var const char *name.
   */
  const char *name;

  /**
   * What it returned.
   *
   * @var const void *result.
   */
  const void *result;
};

/**
 * Run checks one after the other. Each of them runs, also after a failure.
 *
 * @param const unit_test_check *checks
 *   The checks.
 * @param size_t count
 *   How many there are.
 *
 * @return int
 *   EXIT_SUCCESS when all of them passed, otherwise EXIT_FAILURE.
 */
int unit_test_run_checks(const unit_test_check *checks, size_t count);

/**
 * Join the results of two checks.
 *
 * @param int first_status
 *   The result of the one.
 * @param int second_status
 *   The result of the other one.
 *
 * @return int
 *   EXIT_SUCCESS when both passed, otherwise EXIT_FAILURE.
 */
int unit_test_both(int first_status, int second_status);

/**
 * Check that a vector has exactly the expected values, and as many of them.
 *
 * @param const char *name
 *   Where the vector comes from.
 * @param const struct vector *vector
 *   The vector, or NULL, which fails.
 * @param const double *expected
 *   The values it has to have.
 * @param int count
 *   How many there are.
 *
 * @return int
 *   EXIT_SUCCESS or EXIT_FAILURE.
 */
int unit_test_vector(const char *name, const struct vector *vector, const double *expected, int count);

/**
 * Check that a matrix has the expected size and values.
 *
 * @param const char *name
 *   Where the matrix comes from.
 * @param const struct matrix *matrix
 *   The matrix, or NULL, which fails.
 * @param const struct matrix *expected
 *   The rows, the columns and the values it has to have.
 *
 * @return int
 *   EXIT_SUCCESS or EXIT_FAILURE.
 */
int unit_test_matrix(const char *name, const struct matrix *matrix, const struct matrix *expected);

/**
 * Check that each call returned 1.
 *
 * @param const struct unit_test_refused_call *calls
 *   The calls.
 * @param size_t count
 *   How many there are.
 *
 * @return int
 *   EXIT_SUCCESS or EXIT_FAILURE.
 */
int unit_test_refused_calls(const struct unit_test_refused_call *calls, size_t count);

/**
 * Check that each call returned NULL.
 *
 * @param const struct unit_test_refused_result *results
 *   The calls.
 * @param size_t count
 *   How many there are.
 *
 * @return int
 *   EXIT_SUCCESS or EXIT_FAILURE.
 */
int unit_test_refused_results(const struct unit_test_refused_result *results, size_t count);

#endif // UNIT_TEST_CHECKS_H
