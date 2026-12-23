#ifndef UNIT_TEST_CHECKS_H
#define UNIT_TEST_CHECKS_H

#include "../include/matrixmath.h"

/**
 * Keep the exit status of every check.
 *
 * @param int exit_status
 *   The exit status kept so far.
 * @param int check_status
 *   The status of the check or of the section that just ran.
 *
 * @return int
 *   The constant that represent the exit status.
 */
int unit_test_keep_status(int exit_status, int check_status);

/**
 * Check that a result pointer is not NULL and report the check.
 *
 * @param const void *result
 *   The pointer the checked operation returned.
 * @param const char *result_name
 *   The name of the checked operation, for the report.
 *
 * @return int
 *   The constant that represent the exit status.
 */
int unit_test_check_not_null(const void *result, const char *result_name);

/**
 * Check that a result pointer is NULL and report the check.
 *
 * @param const void *result
 *   The pointer the checked operation returned.
 * @param const char *result_name
 *   The name of the checked operation, for the report.
 *
 * @return int
 *   The constant that represent the exit status.
 */
int unit_test_check_null(const void *result, const char *result_name);

/**
 * Check that an integer value equals the expected one and report the check.
 *
 * @param int actual
 *   The value the checked operation produced.
 * @param int expected
 *   The expected value.
 * @param const char *check_name
 *   The name of the checked value, for the report.
 *
 * @return int
 *   The constant that represent the exit status.
 */
int unit_test_check_int(int actual, int expected, const char *check_name);

/**
 * Check that a double value equals the expected one within the tolerance and
 * report the check.
 *
 * @param double actual
 *   The value the checked operation produced.
 * @param double expected
 *   The expected value.
 * @param const char *check_name
 *   The name of the checked value, for the report.
 *
 * @return int
 *   The constant that represent the exit status.
 */
int unit_test_check_double(double actual, double expected, const char *check_name);

/**
 * Check that a vector item equals the expected one within the tolerance and
 * report the check.
 *
 * @param struct vector *object
 *   The vector to read the item from.
 * @param int index
 *   The position of the item.
 * @param double expected
 *   The expected value of the item.
 * @param const char *object_name
 *   The name of the checked operation, for the report.
 *
 * @return int
 *   The constant that represent the exit status.
 */
int unit_test_check_vector_item(struct vector *object, int index, double expected, const char *object_name);

/**
 * Check that a matrix item equals the expected one within the tolerance and
 * report the check.
 *
 * @param struct matrix *object
 *   The matrix to read the item from.
 * @param int j
 *   The row position of the item.
 * @param int k
 *   The column position of the item.
 * @param double expected
 *   The expected value of the item.
 * @param const char *object_name
 *   The name of the checked operation, for the report.
 *
 * @return int
 *   The constant that represent the exit status.
 */
int unit_test_check_matrix_item(struct matrix *object, int j, int k, double expected, const char *object_name);

/**
 * Set the first values of a vector, and check what vector_set() gives for each:
 * the address of the stored value.
 *
 * @param struct vector *object
 *   The vector.
 * @param const double *values
 *   The values.
 * @param int count
 *   The number of values.
 *
 * @return int
 *   EXIT_SUCCESS when each value is stored, otherwise EXIT_FAILURE.
 */
int unit_test_set_vector_items(struct vector *object, const double *values, int count);

#endif // UNIT_TEST_CHECKS_H
