#ifndef OPERATION_ALLOCATION_UNIT_TESTS_H
#define OPERATION_ALLOCATION_UNIT_TESTS_H

/**
 * Test every operation that returns a new matrix or vector while an allocation
 * fails: it must return NULL, and must not lose memory.
 *
 * The tests exist only in a build that defines MATRIXMATH_TEST_MALLOC_WRAPPER
 * (see tests/malloc_wrapper.c).
 *
 * @return int
 *   EXIT_SUCCESS when every check passes, otherwise EXIT_FAILURE.
 */
int operation_allocation_tests(void);

#endif // OPERATION_ALLOCATION_UNIT_TESTS_H
