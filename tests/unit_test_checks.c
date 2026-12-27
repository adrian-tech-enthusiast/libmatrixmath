/**
 * @file unit_test_checks.c
 * @brief What the unit tests share: checks of whole objects, and lists of calls.
 */

#include <stdlib.h>
#include <test.h>
#include "unit_test_checks.h"

/** {@inheritdoc} */
int unit_test_run_checks(const unit_test_check *checks, size_t count) {
  int status = EXIT_SUCCESS;
  for (size_t i = 0; i < count; i++) {
    int check_status = checks[i]();
    status = unit_test_both(status, check_status);
  }
  return status;
}

/** {@inheritdoc} */
int unit_test_both(int first_status, int second_status) {
  if (first_status != EXIT_SUCCESS || second_status != EXIT_SUCCESS) {
    return EXIT_FAILURE;
  }
  return EXIT_SUCCESS;
}

/** {@inheritdoc} */
int unit_test_vector(const char *name, const struct vector *vector, const double *expected, int count) {
  if (vector == NULL || vector->count != count) {
    return unit_test_report(name, 0, "gives a vector with the expected number of values");
  }
  return unit_test_array(name, vector->items, expected, (size_t)count, 0.0);
}

/** {@inheritdoc} */
int unit_test_matrix(const char *name, const struct matrix *matrix, const struct matrix *expected) {
  if (matrix == NULL || matrix->rows != expected->rows || matrix->columns != expected->columns) {
    return unit_test_report(name, 0, "gives a matrix with the expected rows and columns");
  }
  size_t value_count = (size_t)expected->rows * (size_t)expected->columns;
  return unit_test_array(name, matrix->items, expected->items, value_count, 0.0);
}

/** {@inheritdoc} */
int unit_test_refused_calls(const struct unit_test_refused_call *calls, size_t count) {
  int status = EXIT_SUCCESS;
  for (size_t i = 0; i < count; i++) {
    int call_status = unit_test_report(calls[i].name, calls[i].status == 1, "is refused");
    status = unit_test_both(status, call_status);
  }
  return status;
}

/** {@inheritdoc} */
int unit_test_refused_results(const struct unit_test_refused_result *results, size_t count) {
  int status = EXIT_SUCCESS;
  for (size_t i = 0; i < count; i++) {
    int result_status = unit_test_report(results[i].name, results[i].result == NULL, "gives NULL");
    status = unit_test_both(status, result_status);
  }
  return status;
}
