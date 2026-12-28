/**
 * @file operation_refusal_unit_tests.h
 * @brief The tests of what the functions refuse: missing objects, and sizes that don't fit.
 */

#ifndef OPERATION_REFUSAL_UNIT_TESTS_H
#define OPERATION_REFUSAL_UNIT_TESTS_H

/**
 * Test that a refused call returns NULL or 1, and changes nothing.
 *
 * @return int
 *   EXIT_SUCCESS when every check passed, otherwise EXIT_FAILURE.
 */
int run_operation_refusal_unit_tests(void);

#endif // OPERATION_REFUSAL_UNIT_TESTS_H
