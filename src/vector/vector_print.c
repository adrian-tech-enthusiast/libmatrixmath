/**
 * @file vector_print.c
 * @brief Print a vector to the standard output.
 */
#include <stdio.h>
#include "../../include/matrixmath.h"

/** {@inheritdoc} */
void vector_print(const struct vector *object) {
  if (object == NULL) {
    return;
  }
  printf("[");
  const char *separator = "";
  for (int i = 0; i < object->capacity; i++) {
    printf("%s%.13f", separator, object->items[i]);
    separator = ", ";
  }
  printf("]");
}

/** {@inheritdoc} */
void vector_println(const struct vector *object) {
  vector_print(object);
  printf("\n");
}
