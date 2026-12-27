/**
 * @file matrix_layout.h
 * @brief The size of a matrix: how many values it has, and whether another one has the same.
 */
#ifndef MATRIX_LAYOUT_H
#define MATRIX_LAYOUT_H

#include "../../include/matrixmath.h"

/**
 * Count the values of a matrix.
 *
 * @param const struct matrix *object
 *   The matrix.
 *
 * @return int
 *   Its rows times its columns. An int holds this for every matrix that
 *   matrix_create() gives.
 */
int matrix_value_count(const struct matrix *object);

/**
 * Tell whether two matrices are there and have the same rows and columns.
 *
 * @param const struct matrix *a
 *   The first matrix, or NULL.
 * @param const struct matrix *b
 *   The second matrix, or NULL.
 *
 * @return int
 *   1 when both are there and have the same size, otherwise 0.
 */
int matrix_has_same_size(const struct matrix *a, const struct matrix *b);

#endif // MATRIX_LAYOUT_H
