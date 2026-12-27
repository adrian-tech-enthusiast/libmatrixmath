#include <stdio.h>
#include <stdlib.h>
#include "../include/matrixmath.h"

/**
 * Print a missing matrix and a matrix of two rows, for the comparison with
 * tests/expected/matrix_print.txt.
 *
 * @return int
 *   EXIT_SUCCESS when both were printed, otherwise EXIT_FAILURE.
 */
int main(void) {
  double values[] = {1.0, -2.5, 0.0, 4.0, 0.125, 1000.0};
  struct matrix *object = matrix_from_array(values, 2, 3);
  if (object == NULL) {
    return EXIT_FAILURE;
  }
  // A missing matrix prints nothing between the two lines, and neither does one
  // that was only set to 0.
  const struct matrix empty = {.rows = 0};
  printf("A missing matrix:\n");
  matrix_print(NULL);
  matrix_print(&empty);
  printf("A matrix of 2 rows and 3 columns:\n");
  matrix_print(object);
  matrix_destroy(object);
  return EXIT_SUCCESS;
}
