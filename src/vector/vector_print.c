/**
 * @file vector_print.c
 * @brief Print a vector to the standard output.
 */
#include <stdio.h>
#include "../../include/matrixmath.h"

/** {@inheritdoc} */
void vector_print(const struct vector *vector) {
  if (vector == NULL) {
    return;
  }
  printf("[");
  const char *separator = "";
  for (int i = 0; i < vector->count; i++) {
    printf("%s%.13f", separator, vector->items[i]);
    separator = ", ";
  }
  printf("]\n");
}
