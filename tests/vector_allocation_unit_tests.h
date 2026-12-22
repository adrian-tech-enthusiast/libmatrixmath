#ifndef VECTOR_ALLOCATION_UNIT_TESTS_H
#define VECTOR_ALLOCATION_UNIT_TESTS_H

/**
 * Vector allocation checks function.
 *
 * The checks create a list of vectors under the wrapper that fills every new
 * block with a nonzero byte, require every item of the list to be NULL at
 * creation, and destroy the half-filled list without a crash (#12). Another
 * check counts the allocations of one successful create, fails each of them
 * in turn, and requires NULL back without a crash, so every allocation
 * failure path of the create runs. They exist only in a build that defines
 * MATRIXMATH_TEST_MALLOC_WRAPPER and links the test app with
 * -Wl,--wrap=malloc (see tests/malloc_wrapper.c); every other build compiles
 * them away.
 *
 * @return int
 *   EXIT_SUCCESS when every check passes, otherwise EXIT_FAILURE.
 */
int vector_allocation_tests(void);

#endif // VECTOR_ALLOCATION_UNIT_TESTS_H
