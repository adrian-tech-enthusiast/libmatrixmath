#include <stdio.h>
#include <stdlib.h>
#include "../include/matrixmath.h"
#include "malloc_wrapper.h"
#include "unit_test_checks.h"
#include "vector_allocation_unit_tests.h"

/**
 * These checks need the allocation wrapper, which only the build that defines
 * MATRIXMATH_TEST_MALLOC_WRAPPER and links the test app with -Wl,--wrap=malloc
 * provides (see tests/malloc_wrapper.c); every other build compiles them away.
 */
#ifdef MATRIXMATH_TEST_MALLOC_WRAPPER

/**
 * The number of items of the list the check creates.
 *
 * The check fills the first item only, so the items it leaves unfilled are the
 * ones a missed initialization leaves uninitialized (#12).
 */
#define VECTOR_ALLOCATION_TESTS_LIST_SIZE 3

/**
 * The byte the wrapper fills every new block with while the list is created.
 *
 * The fill byte is nonzero, so an item the create does not initialize holds a
 * value no code chose, and the destroy of the half-filled list reads it as a
 * pointer (#12).
 */
#define VECTOR_ALLOCATION_TESTS_FILL_BYTE 0xFF

/**
 * Check that vector_create_multiple() NULL-initializes every item of the list.
 *
 * The check creates the list under the wrapper that fills every new block with
 * the fill byte (#12): before the fix the list's items hold that byte, the
 * per-item checks below fail on them, and the destroy of the half-filled list
 * reads an unfilled item as a pointer and crashes. After the fix every item is
 * NULL and the destroy is safe. The wrapper is disarmed before reporting, so
 * nothing else runs filled.
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int vector_allocation_tests_items_are_null_initialized(void) {
  // Fill every new block with the fill byte while the list is created.
  malloc_wrapper_reset();
  malloc_wrapper_fill_blocks(VECTOR_ALLOCATION_TESTS_FILL_BYTE);
  struct vector **items = vector_create_multiple(VECTOR_ALLOCATION_TESTS_LIST_SIZE);
  // Disarm the wrapper before reporting, so nothing else runs filled.
  malloc_wrapper_reset();
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  int list_status = unit_test_check_not_null(items, "vector_create_multiple(3)");
  exit_status = unit_test_keep_status(exit_status, list_status);
  if (items == NULL) {
    // Nothing to fill or to free.
    return EXIT_FAILURE;
  }
  // Every item of the list must be NULL at creation: the wrapper filled the
  // block with a nonzero byte, so an item that was not initialized holds the
  // fill byte instead of NULL (#12).
  for (int i = 0; i < VECTOR_ALLOCATION_TESTS_LIST_SIZE; i++) {
    if (items[i] == NULL) {
      printf("[Passed] vector_create_multiple(%d) item %d is NULL.\n", VECTOR_ALLOCATION_TESTS_LIST_SIZE, i);
    } else {
      printf("[Failed] vector_create_multiple(%d) item %d failed: expected NULL, got an item the create did not initialize.\n", VECTOR_ALLOCATION_TESTS_LIST_SIZE, i);
      exit_status = EXIT_FAILURE;
    }
  }
  // Fill the first item with a vector, and leave the other items unfilled.
  int filled_vector_capacity = 2;
  struct vector *filled_vector = vector_create(filled_vector_capacity);
  int filled_status = unit_test_check_not_null(filled_vector, "vector_create(2)");
  exit_status = unit_test_keep_status(exit_status, filled_status);
  items[0] = filled_vector;
  // Destroy the half-filled list: before the fix the unfilled items hold the
  // fill byte, the destroy reads one as a pointer, and the test app crashes on
  // that path (#12). After the fix every item is a vector or NULL.
  vector_destroy_multiple(items, VECTOR_ALLOCATION_TESTS_LIST_SIZE);
  // Return the exit status.
  return exit_status;
}

/**
 * Check that vector_create_multiple() returns NULL without crashing when
 * each of its allocations fails in turn.
 *
 * The check counts the allocations of one successful vector_create_multiple(3)
 * with the wrapper's call count: the list's items array, one call. It then
 * fails each of those calls in turn and requires NULL back, so every
 * allocation failure path of the create runs (#12): the create checks the
 * malloc result, and the init loop never writes through a NULL list. The
 * wrapper is disarmed before reporting, so nothing else runs failed.
 *
 * @return int
 *   The constant that represent the exit status.
 */
static int vector_allocation_tests_create_allocation_failures(void) {
  // Count the allocations of one successful create, no failing call armed.
  malloc_wrapper_reset();
  struct vector **counted_items = vector_create_multiple(VECTOR_ALLOCATION_TESTS_LIST_SIZE);
  int allocation_count = malloc_wrapper_call_count();
  if (counted_items == NULL) {
    printf("[Failed] vector_create_multiple(%d) returned NULL with no failing call.\n", VECTOR_ALLOCATION_TESTS_LIST_SIZE);
    return EXIT_FAILURE;
  }
  // Free the list the successful create built.
  vector_destroy_multiple(counted_items, VECTOR_ALLOCATION_TESTS_LIST_SIZE);

  // Fail each allocation in turn; the create must return NULL every time.
  for (int call_to_fail = 1; call_to_fail <= allocation_count; call_to_fail++) {
    malloc_wrapper_reset();
    malloc_wrapper_fail_call_number(call_to_fail);
    struct vector **failed_items = vector_create_multiple(VECTOR_ALLOCATION_TESTS_LIST_SIZE);
    // Disarm the wrapper before reporting, so nothing else runs failed.
    malloc_wrapper_reset();
    // The create must return NULL: the failed allocation is checked, and the
    // init loop never writes through the NULL the failure left.
    if (failed_items != NULL) {
      printf("[Failed] vector_create_multiple(%d) returned a list with its %d-th allocation failing.\n", VECTOR_ALLOCATION_TESTS_LIST_SIZE, call_to_fail);
      vector_destroy_multiple(failed_items, VECTOR_ALLOCATION_TESTS_LIST_SIZE);
      return EXIT_FAILURE;
    }
  }
  printf("[Passed] vector_create_multiple(%d) returned NULL for each of its %d allocations failing in turn.\n", VECTOR_ALLOCATION_TESTS_LIST_SIZE, allocation_count);
  return EXIT_SUCCESS;
}

/** {@inheritdoc} */
int vector_allocation_tests(void) {
  printf("------------ Vector allocation checks. ------------\n");
  // Keep the exit status of every check.
  int exit_status = EXIT_SUCCESS;
  int check_status = vector_allocation_tests_items_are_null_initialized();
  exit_status = unit_test_keep_status(exit_status, check_status);
  check_status = vector_allocation_tests_create_allocation_failures();
  exit_status = unit_test_keep_status(exit_status, check_status);
  // Return the exit status.
  return exit_status;
}

#endif // MATRIXMATH_TEST_MALLOC_WRAPPER
