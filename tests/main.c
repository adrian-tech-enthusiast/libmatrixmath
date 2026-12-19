#include <stdlib.h>
#include "vector_tests.h"
#include "matrix_tests.h"
#include "matrix_allocation_tests.h"
#include "unit_test_checks.h"
#include "vector_allocation_tests.h"

/**
 * Main controller function.
 *
 * @param int argc
 *   The number of arguments passed by the user in the command line.
 * @param array argv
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
  int vector_test_status = vector_tests();
  int matrix_test_status = matrix_tests();
  // The allocation checks need the wrapper around malloc, which only
  // the build that defines MATRIXMATH_TEST_MALLOC_WRAPPER provides (see
  // tests/malloc_wrapper.c); every other build skips them.
  int allocation_test_status = EXIT_SUCCESS;
#ifdef MATRIXMATH_TEST_MALLOC_WRAPPER
  allocation_test_status = matrix_allocation_tests();
  int vector_allocation_test_status = vector_allocation_tests();
  allocation_test_status = unit_test_keep_status(allocation_test_status, vector_allocation_test_status);
#endif
  if (vector_test_status == EXIT_FAILURE || matrix_test_status == EXIT_FAILURE || allocation_test_status == EXIT_FAILURE) {
    // A test suite failed.
    return EXIT_FAILURE;
  }
  // Unit tests succeeded.
  return EXIT_SUCCESS;
}
