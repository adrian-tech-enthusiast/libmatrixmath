/**
 * @file matrix_print.c
 * @brief Print a matrix to the standard output.
 */
#include <stdio.h>
#include "../../include/matrixmath.h"

/**
 * Print one row on a line of its own.
 *
 * @param const double *values
 *   The values of the row.
 * @param int count
 *   The number of values.
 */
static void print_row(const double *values, int count) {
  printf(" [");
  for (int k = 0; k < count; k++) {
    printf(" %.13f ", values[k]);
  }
  printf("]\n");
}

/** {@inheritdoc} */
void matrix_print(const struct matrix *object) {
  if (object == NULL) {
    return;
  }
  printf("[\n");
  for (int j = 0; j < object->rows; j++) {
    const double *row = &object->items[j * object->columns];
    print_row(row, object->columns);
  }
  printf("]\n");
}
