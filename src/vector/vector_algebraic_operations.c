#include <stddef.h>
#include "../../include/matrixmath.h"

/** {@inheritdoc} */
struct vector *vector_add(const struct vector *a, const struct vector *b) {
  // Check the operands are present before reading them.
  if (a == NULL || b == NULL) {
    return NULL;
  }
  // Check the size of the two vectors matches.
  if (a->capacity != b->capacity) {
    return NULL;
  }
  // Create the new vector to store the result of the operation.
  struct vector *result = vector_create(a->capacity);
  if (result == NULL) {
    return NULL;
  }
  // Sum the values, reading the storage directly.
  for (int i = 0; i < a->capacity; i++) {
    double value_a = a->items[i];
    double value_b = b->items[i];
    double sum = value_a + value_b;
    result->items[i] = sum;
  }
  // Return the result of the operation.
  return result;
}

/** {@inheritdoc} */
int vector_add_dest(const struct vector *a, const struct vector *b, struct vector *dest) {
  // Check the operands and the destination are present before reading them.
  if (a == NULL || b == NULL || dest == NULL) {
    return 1;
  }
  // Check the size of the two vectors matches.
  if (a->capacity != b->capacity) {
    return 1;
  }
  // Check if the destination vector matches the expected size.
  if (dest->capacity != a->capacity) {
    return 1;
  }
  // Sum the values, reading the storage directly and writing the destination.
  for (int i = 0; i < a->capacity; i++) {
    double value_a = a->items[i];
    double value_b = b->items[i];
    double sum = value_a + value_b;
    dest->items[i] = sum;
  }
  // Return the result of the operation.
  return 0;
}

/** {@inheritdoc} */
struct vector *vector_sub(const struct vector *a, const struct vector *b) {
  // Check the operands are present before reading them.
  if (a == NULL || b == NULL) {
    return NULL;
  }
  // Check the size of the two vectors matches.
  if (a->capacity != b->capacity) {
    return NULL;
  }
  // Create the new vector to store the result of the operation.
  struct vector *result = vector_create(a->capacity);
  if (result == NULL) {
    return NULL;
  }
  // Subtract the values, reading the storage directly.
  for (int i = 0; i < a->capacity; i++) {
    double value_a = a->items[i];
    double value_b = b->items[i];
    double difference = value_a - value_b;
    result->items[i] = difference;
  }
  // Return the result of the operation.
  return result;
}

/** {@inheritdoc} */
int vector_sub_dest(const struct vector *a, const struct vector *b, struct vector *dest) {
  // Check the operands and the destination are present before reading them.
  if (a == NULL || b == NULL || dest == NULL) {
    return 1;
  }
  // Check the size of the two vectors matches.
  if (a->capacity != b->capacity) {
    return 1;
  }
  // Check if the destination vector matches the expected size.
  if (dest->capacity != a->capacity) {
    return 1;
  }
  // Subtract the values, reading the storage directly and writing the destination.
  for (int i = 0; i < a->capacity; i++) {
    double value_a = a->items[i];
    double value_b = b->items[i];
    double difference = value_a - value_b;
    dest->items[i] = difference;
  }
  // Return the result of the operation.
  return 0;
}

/** {@inheritdoc} */
int vector_dot_product(const struct vector *a, const struct vector *b, double *result) {
  // Check the operands and the result storage are present before reading them.
  if (a == NULL || b == NULL || result == NULL) {
    return 1;
  }
  // Check the size of the two vectors matches.
  if (a->capacity != b->capacity) {
    return 1;
  }
  // Multiply the values, reading the storage directly and accumulating.
  double product = 0;
  for (int i = 0; i < a->capacity; i++) {
    double value_a = a->items[i];
    double value_b = b->items[i];
    double term = value_a * value_b;
    product = product + term;
  }
  // Write the product into the storage the caller provided.
  *result = product;
  // The operation succeeded.
  return 0;
}

/** {@inheritdoc} */
struct vector *vector_hadamard_product(const struct vector *a, const struct vector *b) {
  // Check the operands are present before reading them.
  if (a == NULL || b == NULL) {
    return NULL;
  }
  // Check the size of the two vectors matches.
  if (a->capacity != b->capacity) {
    return NULL;
  }
  // Create the new vector to store the result of the operation.
  struct vector *result = vector_create(a->capacity);
  if (result == NULL) {
    return NULL;
  }
  // Multiply the values item by item, reading the storage directly.
  for (int i = 0; i < a->capacity; i++) {
    double value_a = a->items[i];
    double value_b = b->items[i];
    double product = value_a * value_b;
    result->items[i] = product;
  }
  // Return the result of the operation.
  return result;
}

/** {@inheritdoc} */
struct vector *vector_scalar_mul(double scalar, const struct vector *a) {
  // Check the operand is present before reading it.
  if (a == NULL) {
    return NULL;
  }
  // Create the new vector to store the result of the operation.
  struct vector *result = vector_create(a->capacity);
  if (result == NULL) {
    return NULL;
  }
  // Multiply the values, reading the storage directly.
  for (int i = 0; i < a->capacity; i++) {
    double value = a->items[i];
    double product = scalar * value;
    result->items[i] = product;
  }
  // Return the result of the operation.
  return result;
}

/** {@inheritdoc} */
int vector_scalar_mul_dest(double scalar, const struct vector *a, struct vector *dest) {
  // Check the operand and the destination are present before reading them.
  if (a == NULL || dest == NULL) {
    return 1;
  }
  // Check if the destination vector matches the expected size.
  if (dest->capacity != a->capacity) {
    return 1;
  }
  // Multiply the values, reading the storage directly and writing the destination.
  for (int i = 0; i < a->capacity; i++) {
    double value = a->items[i];
    double product = scalar * value;
    dest->items[i] = product;
  }
  // Return the result of the operation.
  return 0;
}

/** {@inheritdoc} */
struct vector *vector_scalar_sub(double scalar, const struct vector *a) {
  // Check the operand is present before reading it.
  if (a == NULL) {
    return NULL;
  }
  // Create the new vector to store the result of the operation.
  struct vector *result = vector_create(a->capacity);
  if (result == NULL) {
    return NULL;
  }
  // Subtract each value from the scalar, reading the storage directly.
  for (int i = 0; i < a->capacity; i++) {
    double value = a->items[i];
    double difference = scalar - value;
    result->items[i] = difference;
  }
  // Return the result of the operation.
  return result;
}
