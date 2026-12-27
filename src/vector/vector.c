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
#include "vector_layout.h"

/**
 * What the library assumes about the machine. A compiler that has it otherwise
 * stops here with the message.
 */
_Static_assert(CHAR_BIT == 8, "libmatrixmath needs bytes of 8 bits: the sizes of its values are counted in them");
_Static_assert(INT_MAX == 2147483647, "libmatrixmath needs an int of 32 bits: it counts the values of a matrix, and a long long holds the product of two");
_Static_assert(DBL_MANT_DIG == 53 && DBL_MAX_EXP == 1024, "libmatrixmath needs the usual double of 64 bits (IEEE 754): its results depend on how that rounds");

/** {@inheritdoc} */
struct vector *vector_create(int count) {
  if (count <= 0) {
    return NULL;
  }
  struct vector *vector = allocator_allocate(1, sizeof(*vector));
  if (vector == NULL) {
    return NULL;
  }
  vector->count = count;
  vector->items = allocator_allocate_zeroed((size_t)count, sizeof(double));
  if (vector->items == NULL) {
    vector_destroy(vector);
    return NULL;
  }
  return vector;
}

/** {@inheritdoc} */
struct vector *vector_create_with_value(int count, double value) {
  struct vector *vector = vector_create(count);
  if (vector == NULL) {
    return NULL;
  }
  vector_values_fill(vector->items, count, value);
  return vector;
}

/** {@inheritdoc} */
struct vector *vector_create_random(int count, const struct random_fill *fill) {
  struct vector *vector = vector_create(count);
  if (vector == NULL) {
    return NULL;
  }
  if (vector_fill_random(vector, fill) != 0) {
    vector_destroy(vector);
    return NULL;
  }
  return vector;
}

/** {@inheritdoc} */
void vector_destroy(struct vector *vector) {
  if (vector == NULL) {
    return;
  }
  // The values are missing when their allocation failed; freeing NULL is fine.
  allocator_free(vector->items);
  allocator_free(vector);
}

/**
 * Tell whether a vector is there and has a position.
 *
 * @param const struct vector *vector
 *   The vector, or NULL.
 * @param int index
 *   The position.
 *
 * @return int
 *   1 when it has, otherwise 0.
 */
static int has_position(const struct vector *vector, int index) {
  return vector != NULL && index >= 0 && index < vector->count;
}

/** {@inheritdoc} */
double *vector_set(struct vector *vector, int index, double value) {
  if (!has_position(vector, index)) {
    return NULL;
  }
  vector->items[index] = value;
  return &vector->items[index];
}

/** {@inheritdoc} */
double *vector_get(const struct vector *vector, int index) {
  if (!has_position(vector, index)) {
    return NULL;
  }
  return &vector->items[index];
}

/** {@inheritdoc} */
struct vector *vector_concatenate(const struct vector *a, const struct vector *b) {
  if (!vector_has_values(a) || !vector_has_values(b)) {
    return NULL;
  }
  // An int counts the values, so a longer result can't exist.
  if (a->count > INT_MAX - b->count) {
    return NULL;
  }
  int count = a->count + b->count;
  struct vector *result = vector_create(count);
  if (result == NULL) {
    return NULL;
  }
  double *behind_a = &result->items[a->count];
  vector_values_copy(a->items, result->items, a->count);
  vector_values_copy(b->items, behind_a, b->count);
  return result;
}

/** {@inheritdoc} */
struct vector *vector_clone(const struct vector *vector) {
  if (!vector_has_values(vector)) {
    return NULL;
  }
  struct vector *copy = vector_create(vector->count);
  if (copy == NULL) {
    return NULL;
  }
  vector_values_copy(vector->items, copy->items, vector->count);
  return copy;
}

/** {@inheritdoc} */
int vector_walk(struct vector *vector, vector_walk_function callback) {
  if (!vector_has_values(vector) || callback == NULL) {
    return 1;
  }
  for (int i = 0; i < vector->count; i++) {
    vector->items[i] = callback(vector->items[i]);
  }
  return 0;
}

/** {@inheritdoc} */
int vector_fill(struct vector *vector, double value) {
  if (!vector_has_values(vector)) {
    return 1;
  }
  vector_values_fill(vector->items, vector->count, value);
  return 0;
}

/**
 * Tell whether a fill has a generator and a range to fill.
 *
 * The difference of two finite numbers can be too large for a double, and a limit
 * that is infinite or NaN makes it infinite or NaN. So one look at it is enough.
 *
 * @param const struct random_fill *fill
 *   The fill, or NULL.
 *
 * @return int
 *   1 when the generator is there and maximum - minimum is a finite positive
 *   number, otherwise 0.
 */
static int random_fill_is_allowed(const struct random_fill *fill) {
  if (fill == NULL || fill->uniform == NULL) {
    return 0;
  }
  double range = fill->maximum - fill->minimum;
  return isfinite(range) && range > 0.0;
}

/**
 * Tell whether a number is one that a generator may give.
 *
 * @param double number
 *   The number.
 *
 * @return int
 *   1 when it is 0 or more, and less than 1, otherwise 0: also for a NaN.
 */
static int is_uniform_number(double number) {
  return number >= 0.0 && number < 1.0;
}

/**
 * Move a number of the generator into the range of a fill.
 *
 * @param const struct random_fill *fill
 *   The fill.
 * @param double number
 *   The number: 0 or more, and less than 1.
 *
 * @return double
 *   The value: minimum or more, and less than maximum.
 */
static double scale_into_range(const struct random_fill *fill, double number) {
  double range = fill->maximum - fill->minimum;
  double value = fill->minimum + number * range;
  if (value < fill->maximum) {
    return value;
  }
  // The sum was rounded up to the limit.
  return nextafter(fill->maximum, fill->minimum);
}

/** {@inheritdoc} */
int vector_fill_random(struct vector *vector, const struct random_fill *fill) {
  if (!vector_has_values(vector) || !random_fill_is_allowed(fill)) {
    return 1;
  }
  for (int i = 0; i < vector->count; i++) {
    double number = fill->uniform(fill->state);
    if (!is_uniform_number(number)) {
      return 1;
    }
    vector->items[i] = scale_into_range(fill, number);
  }
  return 0;
}

/** {@inheritdoc} */
int vector_copy(const struct vector *source, struct vector *dest) {
  if (!vector_has_same_size(source, dest)) {
    return 1;
  }
  vector_values_copy(source->items, dest->items, source->count);
  return 0;
}
