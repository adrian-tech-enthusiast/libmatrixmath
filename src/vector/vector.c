#include <stdlib.h>
#include <stdint.h>
#include <limits.h>
#include <math.h>
#include "../../include/matrixmath.h"

/** {@inheritdoc} */
struct vector *vector_create(const int capacity) {
  if (capacity <= 0) {
    // Vector with no capacity not allowed.
    return NULL;
  }
  // Allocate vector memory space.
  size_t size = sizeof(struct vector);
  struct vector *object = malloc(size);
  if (object == NULL) {
    return NULL;
  }
  // Init vector object properties; the values block starts missing.
  object->capacity = capacity;
  object->items = NULL;
  // Check the values block size against overflow before the multiplication.
  size_t items_count = (size_t)capacity;
  if (items_count > SIZE_MAX / sizeof(double)) {
    vector_destroy(object);
    return NULL;
  }
  // Try to set the requested vector capacity: one contiguous block of doubles.
  size_t items_size = items_count * sizeof(double);
  object->items = malloc(items_size);
  if (object->items == NULL) {
    vector_destroy(object);
    return NULL;
  }
  // Zero the values block, so a vector that was never filled reads as zeros.
  for (int i = 0; i < object->capacity; i++) {
    object->items[i] = 0.0;
  }
  // Return the vector object.
  return object;
}

/** {@inheritdoc} */
struct vector *vector_create_zeros(const int capacity) {
  // Reuse the generalized function to create a vector with a specific default value.
  return vector_create_with_value(capacity, 0.0);
}

/** {@inheritdoc} */
struct vector *vector_create_with_value(const int capacity, double default_value) {
  // Create a new vector object instance.
  struct vector *object = vector_create(capacity);
  if (object == NULL) {
    return NULL;
  }
  // Fill the vector with the provided default value; the fill only fails on a
  // missing vector, which the create above rules out, so the status is ignored.
  vector_fill(object, default_value);
  // Return the vector object.
  return object;
}

/** {@inheritdoc} */
struct vector *vector_create_random(const int capacity, const double min, const double max, double (*uniform)(void *state), void *state) {
  // Create a new vector object instance.
  struct vector *object = vector_create(capacity);
  if (object == NULL) {
    return NULL;
  }
  // Fill the vector with random values; a missing generator fails the fill, so
  // release the half-built vector before returning.
  int fill_status = vector_fill_random(object, min, max, uniform, state);
  if (fill_status != 0) {
    vector_destroy(object);
    return NULL;
  }
  // Return the vector object.
  return object;
}

/** {@inheritdoc} */
struct vector **vector_create_multiple(int size) {
  // Ensure size is valid.
  if (size <= 0) {
    return NULL;
  }
  // Check the size of the list against overflow before the multiplication.
  size_t items_count = (size_t)size;
  if (items_count > SIZE_MAX / sizeof(struct vector *)) {
    return NULL;
  }
  // Try to set the requested the items memory.
  size_t items_size = items_count * sizeof(struct vector *);
  struct vector **items = malloc(items_size);
  if (items == NULL) {
    return NULL;
  }
  // NULL initialize the items, so destroying a half-filled list never reads
  // an uninitialized pointer (#12).
  for (int i = 0; i < size; i++) {
    items[i] = NULL;
  }
  // Return the list of vectors.
  return items;
}

/** {@inheritdoc} */
void vector_destroy(struct vector *object) {
  if (object == NULL) {
    return;
  }
  // Free the contiguous values block.
  if (object->items != NULL) {
    free(object->items);
    object->items = NULL;
  }
  object->capacity = 0;
  // Free the object.
  free(object);
}

/** {@inheritdoc} */
void vector_destroy_multiple(struct vector **items, int size) {
  // Check for NULL or invalid size.
  if (items == NULL || size <= 0) {
    return;
  }
  for (int i = 0; i < size; i++) {
    vector_destroy(items[i]);
  }
  free(items);
}

/** {@inheritdoc} */
double *vector_set(struct vector *object, int index, double value) {
  // Check for valid index.
  if (object == NULL || index < 0 || index >= object->capacity) {
    // Index out of bounds.
    return NULL;
  }
  // Store the value in the contiguous block; no per-element allocation.
  object->items[index] = value;
  // Return the pointer to the value stored in the storage.
  return &object->items[index];
}

/** {@inheritdoc} */
double *vector_get(struct vector *object, int index) {
  // Check for valid index.
  if (object == NULL || index < 0 || index >= object->capacity) {
    // Index out of bounds.
    return NULL;
  }
  // Return the pointer to the value in the contiguous block.
  return &object->items[index];
}

/** {@inheritdoc} */
struct vector *vector_concatenate(struct vector *a, struct vector *b) {
  // Ensure both vectors are valid.
  if (a == NULL || b == NULL) {
    return NULL;
  }
  // Keep the sum of the capacities inside int: the result's indices are ints,
  // and a sum past INT_MAX would overflow them.
  if (a->capacity > INT_MAX - b->capacity) {
    return NULL;
  }
  int capacity = a->capacity + b->capacity;
  // Create the new vector to store the result of the operation.
  struct vector *result = vector_create(capacity);
  if (result == NULL) {
    return NULL;
  }
  // Copy the values of a, reading the storage directly.
  for (int i = 0; i < a->capacity; i++) {
    result->items[i] = a->items[i];
  }
  // Copy the values of b after the values of a, reading the storage directly.
  for (int j = 0; j < b->capacity; j++) {
    int offset = a->capacity + j;
    result->items[offset] = b->items[j];
  }
  // Return the result of the operation.
  return result;
}

/** {@inheritdoc} */
struct vector *vector_clone(struct vector *a) {
  // Ensure the source vector is valid.
  if (a == NULL) {
    return NULL;
  }
  // Create the new vector to store the result of the operation.
  struct vector *result = vector_create(a->capacity);
  if (result == NULL) {
    return NULL;
  }
  // Copy the values, reading the storage directly.
  for (int i = 0; i < a->capacity; i++) {
    result->items[i] = a->items[i];
  }
  // Return the result of the operation.
  return result;
}

/** {@inheritdoc} */
int vector_walk(struct vector *a, double (*callback)(double)) {
  // Check for NULL pointers.
  if (a == NULL || callback == NULL) {
    return 1;
  }
  // Apply the callback to every value, reading and writing the storage directly.
  for (int i = 0; i < a->capacity; i++) {
    double value = a->items[i];
    double transformed = callback(value);
    a->items[i] = transformed;
  }
  // The walk succeeded.
  return 0;
}

/** {@inheritdoc} */
int vector_fill(struct vector *object, const double value) {
  // Check for NULL vector object.
  if (object == NULL) {
    return 1;
  }
  // Set the value in every element, writing the storage directly.
  for (int i = 0; i < object->capacity; i++) {
    object->items[i] = value;
  }
  // The fill succeeded.
  return 0;
}

/** {@inheritdoc} */
int vector_fill_random(struct vector *object, const double min, const double max, double (*uniform)(void *state), void *state) {
  // Check for a NULL object and a NULL generator.
  if (object == NULL || uniform == NULL) {
    return 1;
  }
  // Refuse limits that give no range: one that isn't finite, a lower one above
  // the upper one, or two whose difference is too large for a double.
  const double range = max - min;
  if (isfinite(range) == 0 || range < 0.0) {
    return 1;
  }
  // Assign a random value to each element, writing the storage directly. The
  // generator gives a value in [0, 1); scale it linearly into [min, max).
  for (int i = 0; i < object->capacity; i++) {
    double scale = uniform(state);
    double value = min + scale * range;
    object->items[i] = value;
  }
  // The fill succeeded.
  return 0;
}

/** {@inheritdoc} */
int vector_copy(struct vector *src, struct vector *dest) {
  // Ensure both source and destination are valid.
  if (src == NULL || dest == NULL) {
    return 1;
  }
  // Ensure destination capacity is sufficient.
  if (dest->capacity < src->capacity) {
    return 1;
  }
  // Copy the values, reading the source storage directly.
  for (int i = 0; i < src->capacity; i++) {
    dest->items[i] = src->items[i];
  }
  // The copy succeeded.
  return 0;
}
