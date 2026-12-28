/**
 * @file overlap_unit_tests.h
 * @brief The tests of objects that share memory.
 */

#ifndef OVERLAP_UNIT_TESTS_H
#define OVERLAP_UNIT_TESTS_H

/**
 * Write results into places before, inside and behind an operand.
 *
 * @return int
 *   EXIT_SUCCESS when all tests pass, otherwise EXIT_FAILURE.
 */
int run_overlap_unit_tests(void);

#endif // OVERLAP_UNIT_TESTS_H
