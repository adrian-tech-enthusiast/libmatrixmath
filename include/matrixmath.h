/**
 * @file matrixmath.h
 * @brief Linear algebra with vectors and matrices of doubles.
 *
 * @see https://doi.org/10.1002/wics.18
 *   Nicholas J. Higham, "Cholesky factorization", 2009. Also at
 *   https://eprints.maths.manchester.ac.uk/1199/
 */
#ifndef MATRIXMATH_H
#define MATRIXMATH_H

/**
 * Every vector and matrix that these functions give comes from liballocator, and
 * goes back with vector_destroy(), vector_destroy_multiple() or
 * matrix_destroy().
 */

/**
 * The caller's generator of random numbers: it returns a value in [0, 1), and
 * keeps its state where the caller says.
 */
typedef double (*vector_uniform_function)(void *state);

/**
 * What vector_walk() does with each value: it gets one, and returns the new one.
 */
typedef double (*vector_walk_function)(double value);

/**
 * The data struct definition for an individual vector object.
 *
 * Definition: A vector is a list of numbers.
 *
 * The values live in one contiguous block of doubles, so reading and writing an
 * item is a direct array access and the block is allocated once per vector.
 */
struct vector {

  /**
   * Pointer to the contiguous block of values.
   *
   * One block of capacity doubles; vector_create zeroes it, so a vector that
   * was never filled reads as zeros.
   *
   * @var double *items.
   */
  double *items;

  /**
   * The maximum amount elements that the vector instance can contain.
   *
   * @var int capacity.
   */
  int capacity;
};

/**
 * Create a new vector object instance.
 *
 * The values block is allocated and zeroed, so the new vector reads as zeros.
 *
 * @param const int capacity
 *   The max size of the vector.
 *
 * @return struct vector*
 *   The pointer to the vector instance, otherwise NULL.
 */
struct vector *vector_create(const int capacity);

/**
 * Create a new vector filled with zeros.
 *
 * @param const int capacity
 *   The max size of the vector.
 *
 * @return struct vector*
 *   The pointer to the zero-filled vector instance, otherwise NULL.
 */
struct vector *vector_create_zeros(const int capacity);

/**
 * Create a new vector filled with a given default value.
 *
 * @param const int capacity
 *   The max size of the vector.
 * @param double default_value
 *   The value to initialize each element with.
 *
 * @return struct vector*
 *   The pointer to the value-filled vector instance, otherwise NULL.
 */
struct vector *vector_create_with_value(const int capacity, double default_value);

/**
 * Create a new vector object instance filled with random values in a range.
 *
 * The values come from the caller's generator, which returns a value in [0, 1)
 * and keeps its state in the caller's state; the library scales each value into
 * [min, max). The library holds no global state and picks no algorithm.
 *
 * Both limits must be finite, min must not be above max, and their difference
 * must fit a double. Other limits give NULL.
 *
 * @param const int capacity
 *   The maximum size of the vector.
 * @param const double min
 *   The minimum value for random initialization.
 * @param const double max
 *   The maximum value for random initialization.
 * @param vector_uniform_function uniform
 *   The caller's generator, returning a value in [0, 1).
 * @param void *state
 *   The caller's state for the generator.
 *
 * @return struct vector*
 *   The pointer to the vector instance, otherwise NULL.
 */
struct vector *vector_create_random(const int capacity, const double min, const double max, vector_uniform_function uniform, void *state);

/**
 * Creates multiple vectors.
 *
 * The items of the list are NULL-initialized, so destroying a half-filled
 * list is safe: every item is a vector or NULL.
 *
 * @param int size
 *   This represents the number of vectors to allocate space for.
 *
 * @return struct vector**
 *   The list of vector items; otherwise NULL.
 */
struct vector **vector_create_multiple(int size);

/**
 * Free the memory associated to a vector object.
 *
 * @param struct vector *object
 *   The vector object to be clean.
 */
void vector_destroy(struct vector *object);

/**
 * Destroys multiple vectors.
 *
 * @param struct vector **items
 *   The list of vectors to destroy.
 * @param int size
 *   The number of vectors to destroy.
 */
void vector_destroy_multiple(struct vector **items, int size);

/**
 * Sets the double value at the specified index in the given vector.
 *
 * @param struct vector *object
 *   The vector object.
 * @param int index
 *   The position to store the given value.
 * @param double value
 *   The value to store.
 *
 * @return double*
 *   The pointer to the double value stored at the given position, a pointer
 *   into the vector's storage; otherwise NULL when the index is out of range.
 */
double *vector_set(struct vector *object, int index, double value);

/**
 * Gets the double value stored at the given index in the given vector.
 *
 * @param const struct vector *object
 *   The vector object.
 * @param int index
 *   The position to read the value from.
 *
 * @return double*
 *   The pointer to the double value stored at the given position, a pointer
 *   into the vector's storage; otherwise NULL when the index is out of range.
 */
double *vector_get(const struct vector *object, int index);

/**
 * Concatenate two given vectors.
 *
 * Concatenates the elements of one or more vectors together so that the values
 * of one are appended to the end of the previous one.
 *
 * @param const struct vector *a
 *   The first vector to concatenate.
 * @param const struct vector *b
 *   The second vector to concatenate.
 *
 * @return struct vector*
 *   The pointer to the new vector instance, otherwise NULL.
 */
struct vector *vector_concatenate(const struct vector *a, const struct vector *b);

/**
 * Creating a copy of the given vector.
 *
 * @param const struct vector *a
 *   The vector to copy.
 *
 * @return struct vector*
 *   The pointer to the copy of the vector, otherwise NULL.
 */
struct vector *vector_clone(const struct vector *a);

/**
 * Apply a user supplied function to every member of a vector.
 *
 * @param struct vector *a
 *   The vector to run through the callback function.
 * @param vector_walk_function callback
 *   A callable to run for each element in each array.
 *
 * @return int
 *   Returns 0 if the walk operation succeeded, otherwise 1.
 */
int vector_walk(struct vector *a, vector_walk_function callback);

/**
 * Set the given value in all elements of the given vector.
 *
 * @param struct vector *object
 *   The vector object.
 * @param const double value
 *   The value to set in the vector.
 *
 * @return int
 *   Returns 0 when the operation succeeded, otherwise 1.
 */
int vector_fill(struct vector *object, const double value);

/**
 * Fill the given vector with random values between a specified range.
 *
 * The values come from the caller's generator, which returns a value in [0, 1)
 * and keeps its state in the caller's state; the library scales each value into
 * [min, max).
 *
 * Both limits must be finite, min must not be above max, and their difference
 * must fit a double. Other limits fail the fill, and no value changes.
 *
 * @param struct vector *object
 *   The vector object to fill.
 * @param const double min
 *   The minimum random value.
 * @param const double max
 *   The maximum random value.
 * @param vector_uniform_function uniform
 *   The caller's generator, returning a value in [0, 1).
 * @param void *state
 *   The caller's state for the generator.
 *
 * @return int
 *   Returns 0 when the operation succeeded, otherwise 1.
 */
int vector_fill_random(struct vector *object, const double min, const double max, vector_uniform_function uniform, void *state);

/**
 * Copies the contents of one vector to another.
 *
 * This function assumes that both vectors have the same length.
 *
 * @param const struct vector *src
 *   Pointer to the source vector.
 * @param struct vector *dest
 *   Pointer to the destination vector.
 *
 * @return int
 *   Returns 0 if successful, otherwise 1 if an error occurred.
 */
int vector_copy(const struct vector *src, struct vector *dest);

/**
 * Vector addition.
 *
 * @param const struct vector *a
 *   The first vector object to be added.
 * @param const struct vector *b
 *   The second vector object to be added.
 *
 * @return struct vector*
 *   The new vector instance with the sum of the two given vectors; otherwise NULL.
 */
struct vector *vector_add(const struct vector *a, const struct vector *b);

/**
 * Vector addition with destination.
 *
 * @param const struct vector *a
 *   The first vector object to be added.
 * @param const struct vector *b
 *   The second vector object to be added.
 * @param struct vector *dest
 *   The destination vector where the results of the operation will be stored.
 *
 * @return int
 *   Returns 0 when the operation succeeded, otherwise 1.
 */
int vector_add_dest(const struct vector *a, const struct vector *b, struct vector *dest);

/**
 * Vector subtraction.
 *
 * @param const struct vector *a
 *   The first vector object to be subtracted.
 * @param const struct vector *b
 *   The second vector object to be subtracted.
 *
 * @return struct vector*
 *   The new vector instance with the subtraction of the two given vectors; otherwise NULL.
 */
struct vector *vector_sub(const struct vector *a, const struct vector *b);

/**
 * Vector subtraction with destination.
 *
 * @param const struct vector *a
 *   The first vector object to be subtracted.
 * @param const struct vector *b
 *   The second vector object to be subtracted.
 * @param struct vector *dest
 *   The destination vector where the results of the operation will be stored.
 *
 * @return int
 *   Returns 0 when the operation succeeded, otherwise 1.
 */
int vector_sub_dest(const struct vector *a, const struct vector *b, struct vector *dest);

/**
 * Vector multiplication: dot product.
 *
 * The product is written into the double the caller provides.
 *
 * @param const struct vector *a
 *   The first vector object to be multiplied.
 * @param const struct vector *b
 *   The second vector object to be multiplied.
 * @param double *result
 *   The storage the caller provides for the product.
 *
 * @return int
 *   Returns 0 when the operation succeeded, otherwise 1.
 */
int vector_dot_product(const struct vector *a, const struct vector *b, double *result);

/**
 * Vector Hadamard product (also known as the element-wise product or entrywise product).
 *
 * The Hadamard product is an element-wise product. If we have a vector a = [1, 2, 3] and
 * a vector b = [9, 10, 11], then the Hadamard product would be
 * c = a * b = [(1*9), (2*10), (3*11)] = [9, 20, 33].
 *
 * @param const struct vector *a
 *   The first vector object to be multiplied.
 * @param const struct vector *b
 *   The second vector object to be multiplied.
 *
 * @return struct vector*
 *   The new vector instance with the Hadamard product of the two given vectors; otherwise NULL.
 */
struct vector *vector_hadamard_product(const struct vector *a, const struct vector *b);

/**
 * Vector multiplication by a scalar.
 *
 * @param double scalar
 *   The scalar to be multiplied.
 * @param const struct vector *a
 *   The second vector object to be multiplied.
 *
 * @return struct vector*
 *   The new vector instance with the multiplication; otherwise NULL.
 */
struct vector *vector_scalar_mul(double scalar, const struct vector *a);

/**
 * Vector multiplication by a scalar with destination.
 *
 * @param double scalar
 *   The scalar to be multiplied.
 * @param const struct vector *a
 *   The second vector object to be multiplied.
 * @param struct vector *dest
 *   The destination vector where the results of the operation will be stored.
 *
 * @return int
 *   Returns 0 when the operation succeeded, otherwise 1.
 */
int vector_scalar_mul_dest(double scalar, const struct vector *a, struct vector *dest);

/**
 * Subtraction of a vector from a scalar: result[i] = scalar - a[i].
 *
 * @param double scalar
 *   The scalar to subtract from.
 * @param const struct vector *a
 *   The vector whose values are subtracted.
 *
 * @return struct vector*
 *   The new vector instance with the subtraction; otherwise NULL.
 */
struct vector *vector_scalar_sub(double scalar, const struct vector *a);

/**
 * Prints a vector object.
 *
 * @param const struct vector *object
 *   The vector object to be print.
 */
void vector_print(const struct vector *object);

/**
 * Prints a vector object followed by a newline.
 *
 * @param const struct vector *object
 *   The vector object to be printed.
 */
void vector_println(const struct vector *object);

/**
 * The data struct definition for a matrix object using row-major order.
 *
 * Definition: A matrix, like a vector, is also a collection of numbers.
 * The difference is that a matrix is a table of numbers rather than a list.
 * This struct uses row-major order for organizing and accessing elements in the matrix.
 *
 * The values live in one contiguous block of doubles holding the rows one after
 * the other, so reading and writing an item is a direct array access and the
 * block is allocated once per matrix.
 */
struct matrix {

  /**
   * Pointer to the contiguous block of values.
   *
   * One block of rows * columns doubles in row-major order; matrix_create
   * zeroes it, so a matrix that was never filled reads as zeros.
   *
   * @var double *items.
   */
  double *items;

  /**
   * The number of rows in the matrix.
   *
   * @var int rows.
   */
  int rows;

  /**
   * The number of columns in the matrix.
   *
   * @var int columns.
   */
  int columns;
};

/**
 * Create a new matrix object instance.
 *
 * The values block is allocated and zeroed, so the new matrix reads as zeros.
 *
 * @param const int rows
 *   The number of rows in the matrix.
 * @param const int columns
 *   The number of columns in the matrix.
 *
 * @return struct matrix*
 *   The pointer to the matrix instance, otherwise NULL.
 */
struct matrix *matrix_create(const int rows, const int columns);

/**
 * Create a new matrix object instance filled with random values in a range.
 *
 * The values come from the caller's generator, which returns a value in [0, 1)
 * and keeps its state in the caller's state; the library scales each value into
 * [min, max). The library holds no global state and picks no algorithm.
 *
 * Both limits must be finite, min must not be above max, and their difference
 * must fit a double. Other limits give NULL.
 *
 * @param const int rows
 *   The number of rows in the matrix.
 * @param const int columns
 *   The number of columns in the matrix.
 * @param const double min
 *   The minimum value for random initialization.
 * @param const double max
 *   The maximum value for random initialization.
 * @param vector_uniform_function uniform
 *   The caller's generator, returning a value in [0, 1).
 * @param void *state
 *   The caller's state for the generator.
 *
 * @return struct matrix*
 *   The pointer to the matrix instance, otherwise NULL.
 */
struct matrix *matrix_create_random(const int rows, const int columns, const double min, const double max, vector_uniform_function uniform, void *state);

/**
 * Free the memory associated to a matrix object.
 *
 * @param struct matrix *object
 *   The matrix object to be clean.
 */
void matrix_destroy(struct matrix *object);

/**
 * Check if the given positions j and k are valid in the given matrix object.
 *
 * @param const struct matrix *object
 *   The matrix object.
 * @param int j
 *   The j position to check.
 * @param int k
 *   The k position to check.
 *
 * @return int
 *   Returns 1 if the given positions j and k are valid, otherwise 0.
 */
int matrix_check_boundaries(const struct matrix *object, int j, int k);

/**
 * Sets the double value at the specified index in the given matrix.
 *
 * @param struct matrix *object
 *   The matrix object.
 * @param int j
 *   The j position to store the given value.
 * @param int k
 *   The k position to store the given value.
 * @param double value
 *   The value to store.
 *
 * @return double*
 *   The pointer to the double value stored at the given position, a pointer
 *   into the matrix's storage; otherwise NULL when a position is out of range.
 */
double *matrix_set(struct matrix *object, int j, int k, double value);

/**
 * Gets the double value stored at the given index in the given matrix.
 *
 * @param const struct matrix *object
 *   The matrix object.
 * @param int j
 *   The row position to read the value from.
 * @param int k
 *   The column position to read the value from.
 *
 * @return double*
 *   The pointer to the double value stored at the given position, a pointer
 *   into the matrix's storage; otherwise NULL when a position is out of range.
 */
double *matrix_get(const struct matrix *object, int j, int k);

/**
 * Create a new matrix object instance from the given array values.
 *
 * @param const double *array
 *   The pointer to the tip(first) value on the array, row after row.
 * @param const int rows
 *   The number of rows in the matrix.
 * @param const int columns
 *   The number of columns in the matrix.
 *
 * @return struct matrix*
 *   The pointer to the matrix instance, otherwise NULL.
 */
struct matrix *matrix_from_array(const double *array, const int rows, const int columns);

/**
 * Set the given value in all elements of the given matrix.
 *
 * @param struct matrix *object
 *   The matrix object.
 * @param const double value
 *   The value to set in the matrix.
 *
 * @return int
 *   Returns 0 when the operation succeeded, otherwise 1.
 */
int matrix_fill(struct matrix *object, const double value);

/**
 * Fill the given matrix with random values between a specified range.
 *
 * The values come from the caller's generator, which returns a value in [0, 1)
 * and keeps its state in the caller's state; the library scales each value into
 * [min, max).
 *
 * Both limits must be finite, min must not be above max, and their difference
 * must fit a double. Other limits fail the fill, and no value changes.
 *
 * @param struct matrix *object
 *   The matrix object to fill.
 * @param const double min
 *   The minimum random value.
 * @param const double max
 *   The maximum random value.
 * @param vector_uniform_function uniform
 *   The caller's generator, returning a value in [0, 1).
 * @param void *state
 *   The caller's state for the generator.
 *
 * @return int
 *   Returns 0 when the operation succeeded, otherwise 1.
 */
int matrix_fill_random(struct matrix *object, const double min, const double max, vector_uniform_function uniform, void *state);

/**
 * Set the values of the matrix from the given array.
 *
 * @param struct matrix *object
 *   The matrix object.
 * @param const double *array
 *   The pointer to the tip(first) value on the array, row after row.
 * @param const int rows
 *   The number of rows in the matrix.
 * @param const int columns
 *   The number of columns in the matrix.
 *
 * @return int
 *   Returns 0 when the operation succeeded, otherwise 1.
 */
int matrix_fill_from_array(struct matrix *object, const double *array, const int rows, const int columns);

/**
 * Copies the contents of one matrix to another.
 *
 * This function assumes that both matrices have the same dimensions.
 *
 * @param const struct matrix *src
 *   Pointer to the source matrix.
 * @param struct matrix *dest
 *   Pointer to the destination matrix.
 *
 * @return int
 *   Returns 0 if successful, otherwise 1 if an error occurred.
 */
int matrix_copy(const struct matrix *src, struct matrix *dest);

/**
 * Matrix addition.
 *
 * @param const struct matrix *a
 *   The first matrix object to be added.
 * @param const struct matrix *b
 *   The second matrix object to be added.
 *
 * @return struct matrix*
 *   The new matrix instance with the sum of the two given matrices; otherwise NULL.
 */
struct matrix *matrix_add(const struct matrix *a, const struct matrix *b);

/**
 * Matrix addition with destination.
 *
 * @param const struct matrix *a
 *   The first matrix object to be added.
 * @param const struct matrix *b
 *   The second matrix object to be added.
 * @param struct matrix *dest
 *   The destination matrix where the results of the operation will be stored.
 *
 * @return int
 *   Returns 0 when the operation succeeded, otherwise 1.
 */
int matrix_add_dest(const struct matrix *a, const struct matrix *b, struct matrix *dest);

/**
 * Matrix subtraction.
 *
 * @param const struct matrix *a
 *   The first matrix object to be subtracted.
 * @param const struct matrix *b
 *   The second matrix object to be subtracted.
 *
 * @return struct matrix*
 *   The new matrix instance with the subtraction of the two given matrices; otherwise NULL.
 */
struct matrix *matrix_sub(const struct matrix *a, const struct matrix *b);

/**
 * Matrix subtraction with destination.
 *
 * @param const struct matrix *a
 *   The first matrix object to be subtracted.
 * @param const struct matrix *b
 *   The second matrix object to be subtracted.
 * @param struct matrix *dest
 *   The destination matrix where the results of the operation will be stored.
 *
 * @return int
 *   Returns 0 when the operation succeeded, otherwise 1.
 */
int matrix_sub_dest(const struct matrix *a, const struct matrix *b, struct matrix *dest);

/**
 * Matrix multiplication.
 *
 * @param const struct matrix *a
 *   The first matrix object to be multiplied.
 * @param const struct matrix *b
 *   The second matrix object to be multiplied.
 *
 * @return struct matrix*
 *   The new matrix instance with the product of two matrices; otherwise NULL.
 */
struct matrix *matrix_mul(const struct matrix *a, const struct matrix *b);

/**
 * Matrix multiplication by a scalar.
 *
 * @param double scalar
 *   The scalar to be multiplied.
 * @param const struct matrix *a
 *   The second matrix object to be multiplied.
 *
 * @return struct matrix*
 *   The new matrix instance with the result of the multiplication; otherwise NULL.
 */
struct matrix *matrix_scalar_mul(double scalar, const struct matrix *a);

/**
 * Matrix multiplication by a scalar with destination.
 *
 * @param double scalar
 *   The scalar to be multiplied.
 * @param const struct matrix *a
 *   The second matrix object to be multiplied.
 * @param struct matrix *dest
 *   The destination matrix where the results of the operation will be stored.
 *
 * @return int
 *   Returns 0 when the operation succeeded, otherwise 1.
 */
int matrix_scalar_mul_dest(double scalar, const struct matrix *a, struct matrix *dest);

/**
 * Matrix by vector multiplication.
 *
 * @param const struct matrix *a
 *   The matrix object to be multiplied.
 * @param const struct vector *b
 *   The vector object to be multiplied.
 *
 * @return struct vector*
 *   The new vector instance with the product result; otherwise NULL.
 */
struct vector *matrix_mul_vector(const struct matrix *a, const struct vector *b);

/**
 * Transpose the given matrix.
 *
 * @param const struct matrix *a
 *   The matrix object to transpose.
 *
 * @return struct matrix*
 *   The new transposed matrix instance; otherwise NULL.
 */
struct matrix *matrix_transpose(const struct matrix *a);

/**
 * Prints a matrix object.
 *
 * @param const struct matrix *object
 *   The matrix object to be print.
 */
void matrix_print(const struct matrix *object);

/**
 * Convert the given matrix into a vector.
 *
 * A one-row or one-column matrix gives its values; any other shape has no
 * single vector that holds it.
 *
 * @param const struct matrix *m
 *   The matrix object to be type casted.
 *
 * @return struct vector*
 *   The pointer to the new vector instance holding the matrix values; otherwise
 *   NULL when the matrix is NULL or has more than one row and more than one column.
 */
struct vector *matrix_to_vector(const struct matrix *m);

/**
 * Convert the given vector into a one column matrix.
 *
 * @param const struct vector *a
 *   The vector object to be type casted.
 *
 * @return struct matrix*
 *   The pointer to the new matrix instance, otherwise NULL.
 */
struct matrix *vector_to_matrix(const struct vector *a);

/**
 * The Cholesky factorization of a symmetric positive-definite matrix.
 *
 * A symmetric positive-definite matrix A factors as A = L * L^T, where L is
 * lower-triangular with positive diagonal values; this function writes that L
 * into dest, one row after the other: the Cholesky-Banachiewicz algorithm. It is the
 * algorithm in the section "Computation" of Higham (2009), which writes A = R^T * R
 * and computes R one column after the other. R is the transpose of L.
 *
 * Formula: A = L * L^T, the Cholesky decomposition.
 *
 * The strictly upper triangle of dest is set to zero, so dest holds the full
 * factor and the product of dest with its transpose is A again. Only the lower
 * triangle of a is read; the factorization fails when a computed pivot is not a
 * finite positive number, which marks a matrix that is not positive-definite,
 * or an input that holds a NaN or an infinity.
 *
 * When the factorization fails because a is not positive-definite, the contents
 * of dest are unspecified: the rows before the failing pivot hold values. Every
 * other failure is found before anything is written and leaves dest as it was.
 *
 * @param const struct matrix *a
 *   The symmetric positive-definite matrix to factorize.
 * @param struct matrix *dest
 *   The matrix that receives the lower-triangular factor L; it must have the
 *   same dimensions as a.
 *
 * @return int
 *   Returns 0 when the operation succeeded, otherwise 1 when a or dest is NULL,
 *   a is not square, the dimensions do not match, or a computed pivot is not a
 *   finite positive number, which marks a that is not positive-definite or that
 *   holds a NaN or an infinity.
 */
int matrix_cholesky_dest(const struct matrix *a, struct matrix *dest);

/**
 * The solve with a Cholesky factorization: solve A x = b with A = L * L^T.
 *
 * Given the lower-triangular Cholesky factor L of a symmetric positive-definite
 * matrix A, this function solves A x = b for x and writes x into dest: the
 * forward substitution L y = b, then the backward substitution L^T x = y.
 *
 * Formula: L y = b, then L^T x = y. These are the two steps at the end of the section
 * "Computation" of Higham (2009).
 *
 * A failed solve writes nothing: every failure is found before anything is
 * written and leaves dest as it was.
 *
 * @param const struct matrix *l
 *   The lower-triangular Cholesky factor of A, as matrix_cholesky_dest writes
 *   it; it must be square.
 * @param const struct vector *b
 *   The right-hand side of the system; its capacity must be the factor's size.
 * @param struct vector *dest
 *   The vector that receives the solution x; its capacity must be the factor's
 *   size.
 *
 * @return int
 *   Returns 0 when the operation succeeded, otherwise 1 when l, b or dest is
 *   NULL, a dimension does not match, l is not square, or l has a diagonal
 *   value that is zero, NaN or infinite.
 */
int matrix_cholesky_solve_dest(const struct matrix *l, const struct vector *b, struct vector *dest);

#endif // MATRIXMATH_H
