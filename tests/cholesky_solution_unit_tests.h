/**
 * @file cholesky_solution_unit_tests.h
 * @brief The tests of the solve with a Cholesky factor.
 */

#ifndef CHOLESKY_SOLUTION_UNIT_TESTS_H
#define CHOLESKY_SOLUTION_UNIT_TESTS_H

/**
 * Test which solutions are found, and which systems are refused.
 *
 * @return int
 *   EXIT_SUCCESS when every check passed, otherwise EXIT_FAILURE.
 */
int run_cholesky_solution_unit_tests(void);

#endif // CHOLESKY_SOLUTION_UNIT_TESTS_H
