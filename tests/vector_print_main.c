/**
 * @file vector_print_main.c
 * @brief Print vectors, for the comparison with tests/expected/vector_print.txt.
 */

#include <stdio.h>
#include <stdlib.h>
#include "../include/matrixmath.h"

/**
 * Print a missing vector, one that was only set to 0, one that was never filled,
 * and three with values.
 *
 * @return int
 *   EXIT_SUCCESS when all of them were printed, otherwise EXIT_FAILURE.
 */
int main(void) {
  double values[] = {4.0, 3.0, -0.125, 1.0 / 3.0};
  const struct vector empty = {.count = 0};
  const struct vector pair = {.items = values, .count = 2};
  const struct vector one = {.items = values, .count = 1};
  const struct vector four = {.items = values, .count = 4};
  struct vector *fresh = vector_create(3);
  if (fresh == NULL) {
    return EXIT_FAILURE;
  }

  // The first two print nothing.
  printf("Vectors without values:\n");
  vector_print(NULL);
  vector_print(&empty);
  printf("Vectors with values:\n");
  vector_print(fresh);
  vector_print(&pair);
  vector_print(&one);
  vector_print(&four);
  printf("Inside of a line: ");
  vector_print_values(NULL);
  vector_print_values(&empty);
  vector_print_values(&pair);
  printf(" and ");
  vector_print_values(&one);
  printf(".\n");
  vector_destroy(fresh);
  return EXIT_SUCCESS;
}
