/**
 * @file matrix_layout.h
 * @brief The size of a matrix: whether it has values, how many, and whether another one has the same.
 */
#ifndef MATRIX_LAYOUT_H
#define MATRIX_LAYOUT_H

#include "../../include/matrixmath.h"

/**
 * Tell whether a matrix is there and has values.
 *
 * @param const struct matrix *matrix
 *   The matrix, or NULL.
 *
 * @return int
 *   1 when it has at least one row and one column, otherwise 0. A struct that
 *   was only set to 0 has none.
 */
int matrix_has_values(const struct matrix *matrix);

/**
 * Count the values of a matrix.
 *
 * @param const struct matrix *matrix
 *   The matrix.
 *
 * @return int
 *   Its rows times its columns. An int holds this for every matrix that
 *   matrix_create() gives.
 */
int matrix_value_count(const struct matrix *matrix);

/**
 * Tell whether two matrices have values, in the same rows and columns.
 *
 * @param const struct matrix *a
 *   The first matrix, or NULL.
 * @param const struct matrix *b
 *   The second matrix, or NULL.
 *
 * @return int
 *   1 when both have values and the same size, otherwise 0.
 */
int matrix_has_same_size(const struct matrix *a, const struct matrix *b);

#endif // MATRIX_LAYOUT_H
