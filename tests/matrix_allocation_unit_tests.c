#include <stdio.h>
#include <stdlib.h>
#include "../include/matrixmath.h"
#include "matrix_allocation_unit_tests.h"
#include "malloc_wrapper.h"
#include "unit_test_checks.h"

/**
 * These checks need the allocation wrapper, which only the build that defines
 * MATRIXMATH_TEST_MALLOC_WRAPPER and links the test app with -Wl,--wrap=malloc
 * provides (see tests/malloc_wrapper.c); every other build compiles them away.
 */
#ifdef MATRIXMATH_TEST_MALLOC_WRAPPER

/**
 * Check that matrix_create() returns NULL without crashing when each of its
 * allocations fails in turn.
 *
 * The check counts the allocations of one successful matrix_create(3, 3) with
 * the wrapper's call count: the matrix structure and its one contiguous values
 * block, two in all. It then fails each of those calls
 * in turn and requires NULL back, so every allocation failure path of the
 * create runs (#11). The wrapper is disarmed before reporting, so nothing
 * else runs failed.
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int matrix_allocation_tests_create_allocation_failures(void) {
  // Count the allocations of one successful create, no failing call armed.
  malloc_wrapper_reset();
  struct matrix *counted_matrix = matrix_create(3, 3);
  int allocation_count = malloc_wrapper_call_count();
  if (counted_matrix == NULL) {
    printf("[Failed] matrix_create(3, 3) returned NULL with no failing call.\n");
    return EXIT_FAILURE;
  }
  // Free the matrix the successful create built.
  matrix_destroy(counted_matrix);

  // Fail each allocation in turn; matrix_create must return NULL every time.
  for (int call_to_fail = 1; call_to_fail <= allocation_count; call_to_fail++) {
    malloc_wrapper_reset();
    malloc_wrapper_fail_call_number(call_to_fail);
    struct matrix *failed_matrix = matrix_create(3, 3);
    // Disarm the wrapper before reporting, so nothing else runs failed.
    malloc_wrapper_reset();
    // matrix_create() must return NULL: the failed allocation is checked, and
    // the half-built matrix is destroyed without reading what it never set.
    if (failed_matrix != NULL) {
      printf("[Failed] matrix_create(3, 3) returned a matrix with its %d-th allocation failing.\n", call_to_fail);
      matrix_destroy(failed_matrix);
      return EXIT_FAILURE;
    }
  }
  printf("[Passed] matrix_create(3, 3) returned NULL for each of its %d allocations failing in turn.\n", allocation_count);
  return EXIT_SUCCESS;
}

/**
 * Check that matrix_create() rejects a shape whose value count passes INT_MAX
 * before any allocation: every index into the values block is an int, so a
 * block holding more than INT_MAX values would overflow its indices (#16).
 *
 * A 46341 by 46341 matrix holds 2147488281 values, past INT_MAX. The check
 * arms the wrapper to fail the call that would allocate the values block, so
 * a build without the limit never gets the block's 17 GB, and requires NULL
 * back with the wrapper's call count still 0: with the limit the create fails
 * before any allocation.
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int matrix_allocation_tests_create_past_int_max(void) {
  // Arm the wrapper to fail the values-block call, so a build without the
  // limit never asks the system for the 17 GB block.
  malloc_wrapper_reset();
  malloc_wrapper_fail_call_number(2);
  struct matrix *wide_matrix = matrix_create(46341, 46341);
  int allocation_count = malloc_wrapper_call_count();
  // Disarm the wrapper before reporting, so nothing else runs failed.
  malloc_wrapper_reset();
  // The shape must fail with NULL.
  if (wide_matrix != NULL) {
    printf("[Failed] matrix_create(46341, 46341) returned a matrix.\n");
    matrix_destroy(wide_matrix);
    return EXIT_FAILURE;
  }
  // The limit fails the create before any allocation: the call count stays 0.
  if (allocation_count != 0) {
    printf("[Failed] matrix_create(46341, 46341) made %d allocation call(s) before failing.\n", allocation_count);
    return EXIT_FAILURE;
  }
  printf("[Passed] matrix_create(46341, 46341) returned NULL with the call count still 0.\n");
  return EXIT_SUCCESS;
}

/** {@inheritdoc} */
int matrix_allocation_tests(void) {
  printf("------------ Matrix allocation failures. ------------\n");
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  int check_status = matrix_allocation_tests_create_allocation_failures();
  exit_status = unit_test_keep_status(exit_status, check_status);
  check_status = matrix_allocation_tests_create_past_int_max();
  exit_status = unit_test_keep_status(exit_status, check_status);
  // Return the exit status.
  return exit_status;
}

#endif // MATRIXMATH_TEST_MALLOC_WRAPPER
