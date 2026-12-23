#include <stddef.h>
#include "../../include/matrixmath.h"

/** {@inheritdoc} */
struct matrix *matrix_add(const struct matrix *a, const struct matrix *b) {
  // Check the operands are present before reading them.
  if (a == NULL || b == NULL) {
    return NULL;
  }
  // For matrices to be added together they must have identical dimensions.
  if (a->rows != b->rows || a->columns != b->columns) {
    return NULL;
  }
  // Create the new Matrix to store the result of the operation.
  struct matrix *result = matrix_create(a->rows, a->columns);
  if (result == NULL) {
    return NULL;
  }
  // Sum the values, reading the storage directly in row-major order.
  for (int j = 0; j < a->rows; j++) {
    for (int k = 0; k < a->columns; k++) {
      int item_index = (j * a->columns) + k;
      double value_a = a->items[item_index];
      double value_b = b->items[item_index];
      double sum = value_a + value_b;
      result->items[item_index] = sum;
    }
  }
  // Return the result of the operation.
  return result;
}

/** {@inheritdoc} */
int matrix_add_dest(const struct matrix *a, const struct matrix *b, struct matrix *dest) {
  // Check the operands and the destination are present before reading them.
  if (a == NULL || b == NULL || dest == NULL) {
    return 1;
  }
  // For matrices to be added together they must have identical dimensions.
  if (a->rows != b->rows || a->columns != b->columns) {
    return 1;
  }
  // Check if the destination matrix matches the expected dimensions.
  if (dest->rows != a->rows || dest->columns != a->columns) {
    return 1;
  }
  // Sum the values, reading the storage directly and writing the destination.
  for (int j = 0; j < a->rows; j++) {
    for (int k = 0; k < a->columns; k++) {
      int item_index = (j * a->columns) + k;
      double value_a = a->items[item_index];
      double value_b = b->items[item_index];
      double sum = value_a + value_b;
      dest->items[item_index] = sum;
    }
  }
  // Return the result of the operation.
  return 0;
}

/** {@inheritdoc} */
struct matrix *matrix_sub(const struct matrix *a, const struct matrix *b) {
  // Check the operands are present before reading them.
  if (a == NULL || b == NULL) {
    return NULL;
  }
  // For matrices to be subtracted together they must have identical dimensions.
  if (a->rows != b->rows || a->columns != b->columns) {
    return NULL;
  }
  // Create the new Matrix to store the result of the operation.
  struct matrix *result = matrix_create(a->rows, a->columns);
  if (result == NULL) {
    return NULL;
  }
  // Subtract the values, reading the storage directly in row-major order.
  for (int j = 0; j < a->rows; j++) {
    for (int k = 0; k < a->columns; k++) {
      int item_index = (j * a->columns) + k;
      double value_a = a->items[item_index];
      double value_b = b->items[item_index];
      double difference = value_a - value_b;
      result->items[item_index] = difference;
    }
  }
  // Return the result of the operation.
  return result;
}

/** {@inheritdoc} */
int matrix_sub_dest(const struct matrix *a, const struct matrix *b, struct matrix *dest) {
  // Check the operands and the destination are present before reading them.
  if (a == NULL || b == NULL || dest == NULL) {
    return 1;
  }
  // For matrices to be subtracted together they must have identical dimensions.
  if (a->rows != b->rows || a->columns != b->columns) {
    return 1;
  }
  // Check if the destination matrix matches the expected dimensions.
  if (dest->rows != a->rows || dest->columns != a->columns) {
    return 1;
  }
  // Subtract the values, reading the storage directly and writing the destination.
  for (int j = 0; j < a->rows; j++) {
    for (int k = 0; k < a->columns; k++) {
      int item_index = (j * a->columns) + k;
      double value_a = a->items[item_index];
      double value_b = b->items[item_index];
      double difference = value_a - value_b;
      dest->items[item_index] = difference;
    }
  }
  // Return the result of the operation.
  return 0;
}

/** {@inheritdoc} */
struct matrix *matrix_mul(const struct matrix *a, const struct matrix *b) {
  // Check the operands are present before reading them.
  if (a == NULL || b == NULL) {
    return NULL;
  }
  // To multiply two matrices, the columns of the first must equal the rows of
  // the second; the product has the first matrix's rows and the second's columns.
  if (a->columns != b->rows) {
    return NULL;
  }
  // Create the new Matrix to store the result of the operation.
  struct matrix *result = matrix_create(a->rows, b->columns);
  if (result == NULL) {
    return NULL;
  }
  // Multiply the values, reading the storage directly in row-major order.
  for (int j = 0; j < a->rows; j++) {
    for (int k = 0; k < b->columns; k++) {
      double product = 0;
      for (int l = 0; l < b->rows; l++) {
        int a_index = (j * a->columns) + l;
        int b_index = (l * b->columns) + k;
        double value_a = a->items[a_index];
        double value_b = b->items[b_index];
        double term = value_a * value_b;
        product = product + term;
      }
      int result_index = (j * b->columns) + k;
      result->items[result_index] = product;
    }
  }
  // Return the result of the operation.
  return result;
}

/** {@inheritdoc} */
struct matrix *matrix_scalar_mul(double scalar, const struct matrix *a) {
  // Check the operand is present before reading it.
  if (a == NULL) {
    return NULL;
  }
  // Create the new Matrix to store the result of the operation.
  struct matrix *result = matrix_create(a->rows, a->columns);
  if (result == NULL) {
    return NULL;
  }
  // Multiply the values, reading the storage directly in row-major order.
  for (int j = 0; j < a->rows; j++) {
    for (int k = 0; k < a->columns; k++) {
      int item_index = (j * a->columns) + k;
      double value = a->items[item_index];
      double product = scalar * value;
      result->items[item_index] = product;
    }
  }
  // Return the result of the operation.
  return result;
}

/** {@inheritdoc} */
int matrix_scalar_mul_dest(double scalar, const struct matrix *a, struct matrix *dest) {
  // Check the operand and the destination are present before reading them.
  if (a == NULL || dest == NULL) {
    return 1;
  }
  // Check if the destination matrix matches the expected dimensions.
  if (dest->rows != a->rows || dest->columns != a->columns) {
    return 1;
  }
  // Multiply the values, reading the storage directly and writing the destination.
  for (int j = 0; j < a->rows; j++) {
    for (int k = 0; k < a->columns; k++) {
      int item_index = (j * a->columns) + k;
      double value = a->items[item_index];
      double product = scalar * value;
      dest->items[item_index] = product;
    }
  }
  // Return the result of the operation.
  return 0;
}

/** {@inheritdoc} */
struct vector *matrix_mul_vector(const struct matrix *a, const struct vector *b) {
  // Check the operands are present before reading them.
  if (a == NULL || b == NULL) {
    return NULL;
  }
  // To multiply a matrix by a vector, the columns of the matrix must equal the
  // capacity of the vector.
  if (a->columns != b->capacity) {
    return NULL;
  }
  // Create the new Vector to store the result of the operation.
  struct vector *result = vector_create(a->rows);
  if (result == NULL) {
    return NULL;
  }
  // Multiply the values, reading the storage directly in row-major order.
  for (int j = 0; j < a->rows; j++) {
    double product = 0;
    for (int k = 0; k < a->columns; k++) {
      int a_index = (j * a->columns) + k;
      double value_a = a->items[a_index];
      double value_b = b->items[k];
      double term = value_a * value_b;
      product = product + term;
    }
    result->items[j] = product;
  }
  // Return the result of the operation.
  return result;
}

/** {@inheritdoc} */
struct matrix *matrix_transpose(const struct matrix *a) {
  // Check if the input matrix is NULL.
  if (a == NULL) {
    return NULL;
  }
  // Create the transposed matrix.
  struct matrix *transposed = matrix_create(a->columns, a->rows);
  if (transposed == NULL) {
    return NULL;
  }
  // Fill the transposed matrix, reading the storage directly in row-major order.
  for (int j = 0; j < a->rows; j++) {
    for (int k = 0; k < a->columns; k++) {
      int source_index = (j * a->columns) + k;
      double value = a->items[source_index];
      int target_index = (k * transposed->columns) + j;
      transposed->items[target_index] = value;
    }
  }
  // Return the transposed matrix.
  return transposed;
}
