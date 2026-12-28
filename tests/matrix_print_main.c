/**
 * @file matrix_print_main.c
 * @brief Print matrices, for the comparison with tests/expected/matrix_print.txt.
 */

#include <stdio.h>
#include <stdlib.h>
#include "../include/matrixmath.h"

/**
 * Print a missing matrix, one that was only set to 0, one that was never filled,
 * and one with values.
 *
 * @return int
 *   EXIT_SUCCESS when all of them were printed, otherwise EXIT_FAILURE.
 */
int main(void) {
  double values[] = {1.0, -2.5, 0.0, 4.0, 0.125, 1000.0};
  const struct matrix empty = {.rows = 0};
  const struct matrix matrix = {.items = values, .rows = 2, .columns = 3};
  struct matrix *fresh = matrix_create(1, 2);
  if (fresh == NULL) {
    return EXIT_FAILURE;
  }

  // The first two print nothing.
  printf("Matrices without values:\n");
  matrix_print(NULL);
  matrix_print(&empty);
  printf("Matrices with values:\n");
  matrix_print(fresh);
  matrix_print(&matrix);
  matrix_destroy(fresh);
  return EXIT_SUCCESS;
}
