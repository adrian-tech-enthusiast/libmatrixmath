/**
 * @file vector_print.c
 * @brief Print a vector to the standard output, for a look at its values.
 */

#include <stdio.h>
#include "../include/matrixmath.h"
#include "vector_layout.h"

/** {@inheritdoc} */
void vector_print_values(const struct vector *vector) {
  if (!vector_internal_has_values(vector)) {
    return;
  }
  printf("[");
  const char *separator = "";
  for (int i = 0; i < vector->count; i++) {
    printf("%s%.13f", separator, vector->items[i]);
    separator = ", ";
  }
  printf("]");
}

/** {@inheritdoc} */
void vector_print(const struct vector *vector) {
  if (!vector_internal_has_values(vector)) {
    return;
  }
  vector_print_values(vector);
  printf("\n");
}
