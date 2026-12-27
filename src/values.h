/**
 * @file values.h
 * @brief What the vectors and the matrices do with their values: one array, and a count.
 *
 * A matrix holds its rows one after the other in one block, so its values are
 * one array too, like those of a vector.
 *
 * The array of the results may be the array of an operand: each value is read
 * before the result is written to its place.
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
void vector_values_copy(const double *source, double *copies, int count);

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
void vector_values_fill(double *values, int count, double value);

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
void vector_values_add(const double *a, const double *b, double *sums, int count);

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
void vector_values_subtract(const double *a, const double *b, double *differences, int count);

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
void vector_values_scale(double scalar, const double *values, double *products, int count);

#endif // VALUES_H
