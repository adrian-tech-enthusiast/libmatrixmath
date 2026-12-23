#include <stdio.h>
#include "../../include/matrixmath.h"

/** {@inheritdoc} */
void vector_print(const struct vector *object) {
  // Handle a NULL vector object.
  if (object == NULL) {
    return;
  }
  printf("[");
  // Print each value, reading the storage directly.
  for (int i = 0; i < object->capacity; i++) {
    // Print a comma and space to separate values after the first one.
    if (i != 0) {
      printf(", ");
    }
    double value = object->items[i];
    printf("%.13f", value);
  }
  printf("]");
}

/** {@inheritdoc} */
void vector_println(const struct vector *object) {
  vector_print(object);
  printf("\n");
}
