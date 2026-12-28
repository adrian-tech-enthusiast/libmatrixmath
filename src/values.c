/**
 * @file values.c
 * @brief Whether a result may take the place of an operand, and what the library assumes about
 *   its values.
 */

#include <float.h>
#include <limits.h>
#include <stddef.h>
#include <allocator.h>
#include "values.h"

/**
 * What the library assumes about the machine. A compiler that has it otherwise
 * stops here with the message.
 */
_Static_assert(CHAR_BIT == 8, "libmatrixmath needs bytes of 8 bits: the sizes of its values are counted in them");

_Static_assert(INT_MAX == 2147483647, "libmatrixmath needs an int of 32 bits: it counts the values of a matrix, and a long long holds the product of two");

_Static_assert(DBL_MANT_DIG == 53 && DBL_MAX_EXP == 1024, "libmatrixmath needs the usual double of 64 bits (IEEE 754): its results depend on how that rounds");

/** {@inheritdoc} */
int matrixmath_internal_values_can_replace(const double *operand, const double *dest, size_t count) {
  if (dest == operand) {
    return 1;
  }
  size_t size = count * sizeof(double);
  return !allocator_blocks_overlap(operand, size, dest, size);
}
