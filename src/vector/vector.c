#include <float.h>
#include <limits.h>
#include <math.h>
#include <stddef.h>
#include <allocator.h>
#include "../../include/matrixmath.h"

/**
 * What the library assumes about the machine. A compiler that has it otherwise
 * stops here with the message.
 */
_Static_assert(CHAR_BIT == 8, "libmatrixmath needs bytes of 8 bits: the sizes of its values are counted in them");
_Static_assert(INT_MAX == 2147483647, "libmatrixmath needs an int of 32 bits: it counts the values of a matrix, and a long long holds the product of two");
_Static_assert(DBL_MANT_DIG == 53 && DBL_MAX_EXP == 1024, "libmatrixmath needs the usual double of 64 bits (IEEE 754): its results depend on how that rounds");

/** {@inheritdoc} */
struct vector *vector_create(const int capacity) {
  if (capacity <= 0) {
    // Vector with no capacity not allowed.
    return NULL;
  }
  struct vector *object = allocator_allocate(1, sizeof(*object));
  if (object == NULL) {
    return NULL;
  }
  object->capacity = capacity;
  // The values are one contiguous block.
  object->items = allocator_allocate((size_t)capacity, sizeof(double));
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
  (void)vector_fill(object, default_value);
  // Return the vector object.
  return object;
}

/** {@inheritdoc} */
struct vector *vector_create_random(const int capacity, const double min, const double max, vector_uniform_function uniform, void *state) {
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
  struct vector **items = allocator_allocate((size_t)size, sizeof(*items));
  if (items == NULL) {
    return NULL;
  }
  // NULL initialize the items, so destroying a half-filled list never reads
  // an uninitialized pointer.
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
  // The values are missing when their allocation failed; freeing NULL is fine.
  allocator_free(object->items);
  allocator_free(object);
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
  allocator_free(items);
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
double *vector_get(const struct vector *object, int index) {
  // Check for valid index.
  if (object == NULL || index < 0 || index >= object->capacity) {
    // Index out of bounds.
    return NULL;
  }
  // Return the pointer to the value in the contiguous block.
  return &object->items[index];
}

/** {@inheritdoc} */
struct vector *vector_concatenate(const struct vector *a, const struct vector *b) {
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
struct vector *vector_clone(const struct vector *a) {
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
int vector_walk(struct vector *a, vector_walk_function callback) {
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
int vector_fill_random(struct vector *object, const double min, const double max, vector_uniform_function uniform, void *state) {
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
int vector_copy(const struct vector *src, struct vector *dest) {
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
