/**
 * @file values.h
 * @brief The values of a vector or a matrix are one array: may a result take the place of an operand?
 *
 * A matrix holds its rows one after the other in one block, so its values are
 * one array, like those of a vector. The loops of libnum work for both. They check
 * nothing: an operation asks vector_layout.h or matrix_layout.h first.
 *
 * The array of the results may be the array of an operand: each value is read
 * before the result is written to its place. An array that begins inside another
 * one is refused before, with matrixmath_internal_values_can_replace().
 */

#ifndef VALUES_H
#define VALUES_H

#include <stddef.h>

/**
 * Tell whether results may be written into an array while another one is read.
 *
 * @param const double *operand
 *   The array that is read.
 * @param const double *dest
 *   The array for the results.
 * @param size_t count
 *   The number of values in each array.
 *
 * @return int
 *   1 when they are one array, or don't overlap; 0 when one begins inside the
 *   other. A result would then take the place of a value that isn't read yet, or
 *   change an operand that the caller wants to keep.
 */
int matrixmath_internal_values_can_replace(const double *operand, const double *dest, size_t count);

#endif // VALUES_H
