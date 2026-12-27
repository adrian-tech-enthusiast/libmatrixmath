/**
 * @file values.h
 * @brief The loops over the values of a vector or a matrix: one array, and a count.
 *
 * Nothing is checked here: an operation asks vector_layout.h or matrix_layout.h
 * first, and then hands its arrays to one of these loops.
 *
 * A matrix holds its rows one after the other in one block, so its values are
 * one array too, like those of a vector.
 *
 * The array of the results may be the array of an operand: each value is read
 * before the result is written to its place. An array that begins inside another
 * one is refused before, with matrixmath_internal_values_can_replace().
 */
#ifndef VALUES_H
#define VALUES_H

/**
 * Copy the values of an array.
 *
 * @param const double *source
 *   The values.
 * @param double *copies
 *   Room for as many values.
 * @param int count
 *   The number of values.
 */
void matrixmath_internal_values_copy(const double *source, double *copies, int count);

/**
 * Set every value of an array to one number.
 *
 * @param double *values
 *   The values.
 * @param int count
 *   The number of values.
 * @param double value
 *   The number.
 */
void matrixmath_internal_values_fill(double *values, int count, double value);

/**
 * Add two arrays, value by value.
 *
 * @param const double *a
 *   The first values.
 * @param const double *b
 *   The second values.
 * @param double *sums
 *   Room for as many results.
 * @param int count
 *   The number of values in each array.
 */
void matrixmath_internal_values_add(const double *a, const double *b, double *sums, int count);

/**
 * Subtract an array from another one, value by value: a[i] - b[i].
 *
 * @param const double *a
 *   The values to subtract from.
 * @param const double *b
 *   The values to subtract.
 * @param double *differences
 *   Room for as many results.
 * @param int count
 *   The number of values in each array.
 */
void matrixmath_internal_values_subtract(const double *a, const double *b, double *differences, int count);

/**
 * Multiply every value of an array by one number.
 *
 * @param double scalar
 *   The number.
 * @param const double *values
 *   The values.
 * @param double *products
 *   Room for as many results.
 * @param int count
 *   The number of values.
 */
void matrixmath_internal_values_scale(double scalar, const double *values, double *products, int count);

/**
 * Add the products of two arrays: the sum of a[i] * b[i].
 *
 * They are added one after the other, from the first to the last.
 *
 * @param const double *a
 *   The first values.
 * @param const double *b
 *   The second values.
 * @param int count
 *   The number of values in each array.
 *
 * @return double
 *   The sum.
 */
double matrixmath_internal_values_dot_product(const double *a, const double *b, int count);

/**
 * Tell whether results may be written into an array while another one is read.
 *
 * @param const double *operand
 *   The array that is read.
 * @param const double *dest
 *   The array for the results.
 * @param int count
 *   The number of values in each array.
 *
 * @return int
 *   1 when they are one array, or don't overlap; 0 when one begins inside the
 *   other. A result would then take the place of a value that isn't read yet, or
 *   change an operand that the caller wants to keep.
 */
int matrixmath_internal_values_can_replace(const double *operand, const double *dest, int count);

#endif // VALUES_H
