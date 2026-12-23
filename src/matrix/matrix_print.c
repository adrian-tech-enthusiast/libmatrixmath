#include <stdio.h>
#include "../../include/matrixmath.h"

/** {@inheritdoc} */
void matrix_print(const struct matrix *object) {
  // Handle a NULL matrix object.
  if (object == NULL) {
    return;
  }
  printf("[\n");
  // Print each row, reading the storage directly in row-major order.
  for (int j = 0; j < object->rows; j++) {
    printf(" [");
    for (int k = 0; k < object->columns; k++) {
      int row_start = j * object->columns;
      int item_index = row_start + k;
      double value = object->items[item_index];
      printf(" %.13f ", value);
    }
    printf("]\n");
  }
  printf("]\n");
}
