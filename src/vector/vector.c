/**
 * @file vector.c
 * @brief Create, fill, copy and free vectors, and reach their values.
 */
#include <float.h>
#include <limits.h>
#include <math.h>
#include <stddef.h>
#include <allocator.h>
#include "../../include/matrixmath.h"
#include "../values.h"

/**
 * What the library assumes about the machine. A compiler that has it otherwise
 * stops here with the message.
 */
_Static_assert(CHAR_BIT == 8, "libmatrixmath needs bytes of 8 bits: the sizes of its values are counted in them");
_Static_assert(INT_MAX == 2147483647, "libmatrixmath needs an int of 32 bits: it counts the values of a matrix, and a long long holds the product of two");
_Static_assert(DBL_MANT_DIG == 53 && DBL_MAX_EXP == 1024, "libmatrixmath needs the usual double of 64 bits (IEEE 754): its results depend on how that rounds");

/** {@inheritdoc} */
struct vector *vector_create(const int capacity) {
  return vector_create_with_value(capacity, 0.0);
}

/** {@inheritdoc} */
struct vector *vector_create_zeros(const int capacity) {
  return vector_create_with_value(capacity, 0.0);
}

/** {@inheritdoc} */
struct vector *vector_create_with_value(const int capacity, double default_value) {
  if (capacity <= 0) {
    return NULL;
  }
  struct vector *object = allocator_allocate(1, sizeof(*object));
  if (object == NULL) {
    return NULL;
  }
  object->capacity = capacity;
  object->items = allocator_allocate((size_t)capacity, sizeof(double));
  if (object->items == NULL) {
    vector_destroy(object);
    return NULL;
  }
  vector_values_fill(object->items, capacity, default_value);
  return object;
}

/** {@inheritdoc} */
struct vector *vector_create_random(const int capacity, const double min, const double max, vector_uniform_function uniform, void *state) {
  struct vector *object = vector_create(capacity);
  if (vector_fill_random(object, min, max, uniform, state) != 0) {
    vector_destroy(object);
    return NULL;
  }
  return object;
}

/** {@inheritdoc} */
struct vector **vector_create_multiple(int size) {
  if (size <= 0) {
    return NULL;
  }
  struct vector **items = allocator_allocate((size_t)size, sizeof(*items));
  if (items == NULL) {
    return NULL;
  }
  for (int i = 0; i < size; i++) {
    items[i] = NULL;
  }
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
  if (items == NULL || size <= 0) {
    return;
  }
  for (int i = 0; i < size; i++) {
    vector_destroy(items[i]);
  }
  allocator_free(items);
}

/**
 * Tell whether a vector is there and has a position.
 *
 * @param const struct vector *object
 *   The vector, or NULL.
 * @param int index
 *   The position.
 *
 * @return int
 *   1 when it has, otherwise 0.
 */
static int has_index(const struct vector *object, int index) {
  return object != NULL && index >= 0 && index < object->capacity;
}

/** {@inheritdoc} */
double *vector_set(struct vector *object, int index, double value) {
  if (!has_index(object, index)) {
    return NULL;
  }
  object->items[index] = value;
  return &object->items[index];
}

/** {@inheritdoc} */
double *vector_get(const struct vector *object, int index) {
  if (!has_index(object, index)) {
    return NULL;
  }
  return &object->items[index];
}

/** {@inheritdoc} */
struct vector *vector_concatenate(const struct vector *a, const struct vector *b) {
  if (a == NULL || b == NULL) {
    return NULL;
  }
  // An int counts the values, so a longer result can't exist.
  if (a->capacity > INT_MAX - b->capacity) {
    return NULL;
  }
  int capacity = a->capacity + b->capacity;
  struct vector *result = vector_create(capacity);
  if (result == NULL) {
    return NULL;
  }
  double *behind_a = &result->items[a->capacity];
  vector_values_copy(a->items, result->items, a->capacity);
  vector_values_copy(b->items, behind_a, b->capacity);
  return result;
}

/** {@inheritdoc} */
struct vector *vector_clone(const struct vector *a) {
  if (a == NULL) {
    return NULL;
  }
  struct vector *result = vector_create(a->capacity);
  if (result == NULL) {
    return NULL;
  }
  vector_values_copy(a->items, result->items, a->capacity);
  return result;
}

/** {@inheritdoc} */
int vector_walk(struct vector *a, vector_walk_function callback) {
  if (a == NULL || callback == NULL) {
    return 1;
  }
  for (int i = 0; i < a->capacity; i++) {
    a->items[i] = callback(a->items[i]);
  }
  return 0;
}

/** {@inheritdoc} */
int vector_fill(struct vector *object, const double value) {
  if (object == NULL) {
    return 1;
  }
  vector_values_fill(object->items, object->capacity, value);
  return 0;
}

/**
 * Tell whether two limits give a range for random values.
 *
 * The difference of two finite numbers can be too large for a double, and a limit
 * that is infinite or NaN makes it infinite or NaN. So one look at it is enough.
 *
 * @param double min
 *   The lower limit.
 * @param double max
 *   The upper limit.
 *
 * @return int
 *   1 when max - min is a finite number of 0 or more, otherwise 0.
 */
static int random_limits_are_allowed(double min, double max) {
  double range = max - min;
  return isfinite(range) && range >= 0.0;
}

/** {@inheritdoc} */
int vector_fill_random(struct vector *object, const double min, const double max, vector_uniform_function uniform, void *state) {
  if (object == NULL || uniform == NULL || !random_limits_are_allowed(min, max)) {
    return 1;
  }
  double range = max - min;
  for (int i = 0; i < object->capacity; i++) {
    double scale = uniform(state);
    object->items[i] = min + scale * range;
  }
  return 0;
}

/** {@inheritdoc} */
int vector_copy(const struct vector *src, struct vector *dest) {
  if (src == NULL || dest == NULL || dest->capacity < src->capacity) {
    return 1;
  }
  vector_values_copy(src->items, dest->items, src->capacity);
  return 0;
}
