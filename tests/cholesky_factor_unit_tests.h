/**
 * @file cholesky_factor_unit_tests.h
 * @brief The tests of the Cholesky factorization.
 */

#ifndef CHOLESKY_FACTOR_UNIT_TESTS_H
#define CHOLESKY_FACTOR_UNIT_TESTS_H

/**
 * Test which factors are found, and which matrices are refused.
 *
 * @return int
 *   EXIT_SUCCESS when every check passed, otherwise EXIT_FAILURE.
 */
int run_cholesky_factor_unit_tests(void);

#endif // CHOLESKY_FACTOR_UNIT_TESTS_H
