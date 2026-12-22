#ifndef MATRIX_ALLOCATION_UNIT_TESTS_H
#define MATRIX_ALLOCATION_UNIT_TESTS_H

/**
 * Matrix allocation failure tests function.
 *
 * The checks count the allocations of one successful matrix_create(), fail
 * each of them in turn, and require NULL back without a crash, so every
 * allocation failure path of the create runs. They exist only in a build that
 * defines MATRIXMATH_TEST_MALLOC_WRAPPER and links the test app with
 * -Wl,--wrap=malloc (see tests/malloc_wrapper.c); every other build compiles
 * them away.
 *
 * @return int
 *   EXIT_SUCCESS when every check passes, otherwise EXIT_FAILURE.
 */
int matrix_allocation_tests(void);

#endif // MATRIX_ALLOCATION_UNIT_TESTS_H
