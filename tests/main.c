#include <stdlib.h>
#include "vector_unit_tests.h"
#include "matrix_unit_tests.h"
#include "matrix_allocation_unit_tests.h"
#include "operation_allocation_unit_tests.h"
#include "operation_refusal_unit_tests.h"
#include "unit_test_checks.h"
#include "vector_allocation_unit_tests.h"

/**
 * Main controller function.
 *
 * @param int argc
 *   The number of arguments passed by the user in the command line.
 * @param char const *argv[]
 *   Array of char, the arguments names.
 *
 * @return int
 *   EXIT_SUCCESS when every test passes, otherwise EXIT_FAILURE.
 */
int main(int argc, char const *argv[]) {
  // The test app takes no arguments.
  (void)argc;
  (void)argv;
  // Run the test suites and keep their exit statuses.
  int exit_status = EXIT_SUCCESS;
  int vector_test_status = vector_tests();
  exit_status = unit_test_keep_status(exit_status, vector_test_status);
  int matrix_test_status = matrix_tests();
  exit_status = unit_test_keep_status(exit_status, matrix_test_status);
  int refusal_test_status = operation_refusal_tests();
  exit_status = unit_test_keep_status(exit_status, refusal_test_status);
  // The allocation checks need the wrapper around malloc, which only
  // the build that defines MATRIXMATH_TEST_MALLOC_WRAPPER provides (see
  // tests/malloc_wrapper.c); every other build skips them.
  int allocation_test_status = EXIT_SUCCESS;
#ifdef MATRIXMATH_TEST_MALLOC_WRAPPER
  allocation_test_status = matrix_allocation_tests();
  int vector_allocation_test_status = vector_allocation_tests();
  allocation_test_status = unit_test_keep_status(allocation_test_status, vector_allocation_test_status);
  int operation_allocation_test_status = operation_allocation_tests();
  allocation_test_status = unit_test_keep_status(allocation_test_status, operation_allocation_test_status);
#endif
  exit_status = unit_test_keep_status(exit_status, allocation_test_status);
  // The output capture test runs last: it redirects standard output into a
  // temporary file, and standard C11 cannot restore the original standard
  // output, so every other suite must have printed its reports before it.
  int output_capture_status = vector_tests_output_capture();
  exit_status = unit_test_keep_status(exit_status, output_capture_status);
  // Return the exit status of every suite.
  return exit_status;
}
