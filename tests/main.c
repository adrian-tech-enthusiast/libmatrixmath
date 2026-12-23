#include <stdio.h>
#include <stdlib.h>
#include <allocator.h>
#include <allocator_counter.h>
#include "allocation_unit_tests.h"
#include "matrix_unit_tests.h"
#include "operation_refusal_unit_tests.h"
#include "vector_unit_tests.h"

/**
 * Runs all tests, and checks after each group that no block is left.
 *
 * @return int
 *   EXIT_SUCCESS if all tests pass, otherwise EXIT_FAILURE.
 */
int main(void) {
  // The counter stands before malloc(), and has to stay as long as the program
  // uses memory.
  static struct allocator_counter counter;
  if (allocator_counter_start(&counter, NULL) != 0) {
    printf("[Failed] The counter could not be started.\n");
    return EXIT_FAILURE;
  }
  const struct allocator counting_allocator = allocator_counter_functions(&counter);
  if (allocator_set(&counting_allocator) != 0) {
    printf("[Failed] The counter could not be set as the allocator.\n");
    return EXIT_FAILURE;
  }

  int (*groups[])(void) = {
    vector_tests,
    matrix_tests,
    operation_refusal_tests
  };
  for (size_t i = 0; i < sizeof(groups) / sizeof(groups[0]); i++) {
    const int status = groups[i]();
    const size_t block_count = allocator_counter_blocks(&counter);
    if (block_count != 0) {
      printf("[Failed] After test group %zu, %zu blocks are left.\n", i + 1, block_count);
    }
    if (status != EXIT_SUCCESS || block_count != 0) {
      return EXIT_FAILURE;
    }
  }
  if (run_allocation_unit_tests(&counter) != EXIT_SUCCESS) {
    return EXIT_FAILURE;
  }

  // This one runs last: it sends the standard output into a file, and plain C
  // can't bring it back. So its messages go to the standard error.
  const int capture_status = vector_tests_output_capture();
  const size_t block_count = allocator_counter_blocks(&counter);
  if (block_count != 0) {
    fprintf(stderr, "[Failed] At the end, %zu blocks are left.\n", block_count);
    return EXIT_FAILURE;
  }
  return capture_status;
}
