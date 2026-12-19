#include <stdio.h>
#include <stdlib.h>
#include "../include/matrixmath.h"
#include "matrix_allocation_tests.h"
#include "malloc_wrapper.h"
#include "unit_test_checks.h"

// These checks need the allocation wrapper, which only the build that defines
// MATRIXMATH_TEST_MALLOC_WRAPPER and links the test app with -Wl,--wrap=malloc
// provides (see tests/malloc_wrapper.c); every other build compiles them away.
#ifdef MATRIXMATH_TEST_MALLOC_WRAPPER

/**
 * The number of matrix_create()'s allocation calls that its items array uses.
 *
 * matrix_create() allocates in a fixed order: the first call allocates the
 * matrix structure, the second call allocates its items array, and the
 * remaining calls allocate the row vectors. The check below fails the second
 * call, the items array (#11).
 */
#define MATRIX_CREATE_ITEMS_ALLOCATION 2

/**
 * Check that matrix_create() returns NULL without crashing when its items
 * allocation fails.
 *
 * The check fails matrix_create()'s items allocation (#11): the create then
 * destroys the half-built matrix, and matrix_destroy() read the NULL items
 * array. The test app crashes on that path before the fix, and the check
 * passes after it. The wrapper is disarmed before reporting, so nothing else
 * runs failed.
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int matrix_allocation_tests_items_allocation_failure(void) {
  // Fail the items allocation of matrix_create().
  malloc_wrapper_reset();
  malloc_wrapper_fail_call_number(MATRIX_CREATE_ITEMS_ALLOCATION);
  struct matrix *failed_matrix = matrix_create(3, 3);
  // Disarm the wrapper before reporting, so nothing else runs failed.
  malloc_wrapper_reset();
  // matrix_create() must return NULL: the failed allocation is checked, and
  // the half-built matrix is destroyed without reading its NULL items array.
  if (failed_matrix != NULL) {
    printf("[Failed] matrix_create(3, 3) returned a matrix with its items allocation failing.\n");
    matrix_destroy(failed_matrix);
    return EXIT_FAILURE;
  }
  printf("[Passed] matrix_create(3, 3) returned NULL with its items allocation failing.\n");
  return EXIT_SUCCESS;
}

/**
 * {@inheritdoc}
 */
int matrix_allocation_tests(void) {
  printf("------------ Matrix allocation failures. ------------\n");
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  int check_status = matrix_allocation_tests_items_allocation_failure();
  exit_status = unit_test_keep_status(exit_status, check_status);
  // Return the exit status.
  return exit_status;
}

#endif /* MATRIXMATH_TEST_MALLOC_WRAPPER */
