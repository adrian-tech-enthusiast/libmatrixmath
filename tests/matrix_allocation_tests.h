#ifndef MATRIX_ALLOCATION_TESTS_H
#define MATRIX_ALLOCATION_TESTS_H

/**
 * Matrix allocation failure tests function.
 *
 * The checks fail one of matrix_create()'s malloc calls and require NULL back
 * without a crash, so the allocation failure paths of the create run. They
 * exist only in a build that defines MATRIXMATH_TEST_MALLOC_WRAPPER and links
 * the test app with -Wl,--wrap=malloc (see tests/malloc_wrapper.c); every
 * other build compiles them away.
 *
 * @return int
 *   EXIT_SUCCESS when every check passes, otherwise EXIT_FAILURE.
 */
int matrix_allocation_tests(void);

#endif
