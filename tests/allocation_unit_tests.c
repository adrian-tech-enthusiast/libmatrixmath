#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include "../include/matrixmath.h"
#include "allocation_unit_tests.h"
#include "stub_generator.h"

/**
 * The number of vectors in the list that one job creates.
 */
#define LIST_SIZE 3

/**
 * The rows and columns of a matrix with more values than an int can count:
 * 46341 * 46341 is 2147488281.
 */
#define TOO_MANY_ROWS 46341

/**
 * How a job can end.
 */
enum job_result {
  JOB_DONE,
  JOB_REFUSED,
  JOB_WRONG
};

/**
 * What the jobs calculate with.
 */
struct operands {
  /**
   * The matrix with the rows [1, 2] and [3, 4].
   *
   * @var const struct matrix *square.
   */
  const struct matrix *square;

  /**
   * The matrix with the row [5, 6].
   *
   * @var const struct matrix *row.
   */
  const struct matrix *row;

  /**
   * The vector [7, 8].
   *
   * @var const struct vector *pair.
   */
  const struct vector *pair;
};

/**
 * One job that allocates.
 */
struct allocating_job {
  /**
   * What the job is, for the pass or fail line.
   *
   * @var const char *name.
   */
  const char *name;

  /**
   * Does the job, and frees everything. JOB_REFUSED says that memory was missing
   * and that the library reported it.
   *
   * @var enum job_result (*run)(const struct operands *operands).
   */
  enum job_result (*run)(const struct operands *operands);

  /**
   * How often the job asks for memory.
   *
   * @var size_t call_count.
   */
  size_t call_count;
};

/**
 * Says whether two lists of numbers are the same.
 *
 * @param const double *values
 *   The numbers.
 * @param const double *expected
 *   The right ones.
 * @param int count
 *   The number of values in each list.
 *
 * @return enum job_result
 *   JOB_DONE when they are, otherwise JOB_WRONG.
 */
static enum job_result compare_values(const double *values, const double *expected, int count) {
  for (int i = 0; i < count; i++) {
    if (values[i] != expected[i]) {
      return JOB_WRONG;
    }
  }
  return JOB_DONE;
}

/**
 * Compares a vector that a function returned with the right one, and frees it.
 *
 * @param struct vector *result
 *   The vector, or NULL.
 * @param const double *expected
 *   Its right values.
 * @param int count
 *   Their number.
 *
 * @return enum job_result
 *   JOB_REFUSED for NULL, JOB_DONE for the right vector, otherwise JOB_WRONG.
 */
static enum job_result check_vector(struct vector *result, const double *expected, int count) {
  if (result == NULL) {
    return JOB_REFUSED;
  }
  enum job_result job_result = JOB_WRONG;
  if (result->capacity == count) {
    job_result = compare_values(result->items, expected, count);
  }
  vector_destroy(result);
  return job_result;
}

/**
 * Compares a matrix that a function returned with the right one, and frees it.
 *
 * @param struct matrix *result
 *   The matrix, or NULL.
 * @param const double *expected
 *   Its right values, row after row.
 * @param int rows
 *   The number of rows it must have.
 * @param int columns
 *   The number of columns it must have.
 *
 * @return enum job_result
 *   JOB_REFUSED for NULL, JOB_DONE for the right matrix, otherwise JOB_WRONG.
 */
static enum job_result check_matrix(struct matrix *result, const double *expected, int rows, int columns) {
  if (result == NULL) {
    return JOB_REFUSED;
  }
  enum job_result job_result = JOB_WRONG;
  if (result->rows == rows && result->columns == columns) {
    job_result = compare_values(result->items, expected, rows * columns);
  }
  matrix_destroy(result);
  return job_result;
}

/**
 * Creates a vector.
 *
 * @param const struct operands *operands
 *   What the jobs calculate with.
 *
 * @return enum job_result
 *   How the job ended.
 */
static enum job_result create_vector(const struct operands *operands) {
  (void)operands;
  const double expected[] = {0.0, 0.0};
  struct vector *result = vector_create(2);
  return check_vector(result, expected, 2);
}

/**
 * Creates a vector of zeros.
 *
 * @param const struct operands *operands
 *   What the jobs calculate with.
 *
 * @return enum job_result
 *   How the job ended.
 */
static enum job_result create_zeros(const struct operands *operands) {
  (void)operands;
  const double expected[] = {0.0, 0.0};
  struct vector *result = vector_create_zeros(2);
  return check_vector(result, expected, 2);
}

/**
 * Creates a vector with one value everywhere.
 *
 * @param const struct operands *operands
 *   What the jobs calculate with.
 *
 * @return enum job_result
 *   How the job ended.
 */
static enum job_result create_with_value(const struct operands *operands) {
  (void)operands;
  const double expected[] = {3.0, 3.0};
  struct vector *result = vector_create_with_value(2, 3.0);
  return check_vector(result, expected, 2);
}

/**
 * Creates a vector of random values.
 *
 * @param const struct operands *operands
 *   What the jobs calculate with.
 *
 * @return enum job_result
 *   How the job ended.
 */
static enum job_result create_random_vector(const struct operands *operands) {
  (void)operands;
  const double expected[] = {2.0, 2.5};
  // The generator gives 0 and 0.25, for the range from 2 to 4.
  struct stub_generator_state state = {0};
  struct vector *result = vector_create_random(2, 2.0, 4.0, stub_uniform, &state);
  return check_vector(result, expected, 2);
}

/**
 * Copies a vector.
 *
 * @param const struct operands *operands
 *   What the jobs calculate with.
 *
 * @return enum job_result
 *   How the job ended.
 */
static enum job_result clone_vector(const struct operands *operands) {
  const double expected[] = {7.0, 8.0};
  struct vector *result = vector_clone(operands->pair);
  return check_vector(result, expected, 2);
}

/**
 * Joins a vector with itself.
 *
 * @param const struct operands *operands
 *   What the jobs calculate with.
 *
 * @return enum job_result
 *   How the job ended.
 */
static enum job_result concatenate(const struct operands *operands) {
  const double expected[] = {7.0, 8.0, 7.0, 8.0};
  struct vector *result = vector_concatenate(operands->pair, operands->pair);
  return check_vector(result, expected, 4);
}

/**
 * Adds a vector to itself.
 *
 * @param const struct operands *operands
 *   What the jobs calculate with.
 *
 * @return enum job_result
 *   How the job ended.
 */
static enum job_result add_vectors(const struct operands *operands) {
  const double expected[] = {14.0, 16.0};
  struct vector *result = vector_add(operands->pair, operands->pair);
  return check_vector(result, expected, 2);
}

/**
 * Subtracts a vector from itself.
 *
 * @param const struct operands *operands
 *   What the jobs calculate with.
 *
 * @return enum job_result
 *   How the job ended.
 */
static enum job_result subtract_vectors(const struct operands *operands) {
  const double expected[] = {0.0, 0.0};
  struct vector *result = vector_sub(operands->pair, operands->pair);
  return check_vector(result, expected, 2);
}

/**
 * Multiplies the items of a vector with themselves.
 *
 * @param const struct operands *operands
 *   What the jobs calculate with.
 *
 * @return enum job_result
 *   How the job ended.
 */
static enum job_result multiply_items(const struct operands *operands) {
  const double expected[] = {49.0, 64.0};
  struct vector *result = vector_hadamard_product(operands->pair, operands->pair);
  return check_vector(result, expected, 2);
}

/**
 * Multiplies a vector by a number.
 *
 * @param const struct operands *operands
 *   What the jobs calculate with.
 *
 * @return enum job_result
 *   How the job ended.
 */
static enum job_result scale_vector(const struct operands *operands) {
  const double expected[] = {14.0, 16.0};
  struct vector *result = vector_scalar_mul(2.0, operands->pair);
  return check_vector(result, expected, 2);
}

/**
 * Subtracts a vector's items from a number.
 *
 * @param const struct operands *operands
 *   What the jobs calculate with.
 *
 * @return enum job_result
 *   How the job ended.
 */
static enum job_result subtract_from_number(const struct operands *operands) {
  const double expected[] = {3.0, 2.0};
  struct vector *result = vector_scalar_sub(10.0, operands->pair);
  return check_vector(result, expected, 2);
}

/**
 * Multiplies a matrix by a vector.
 *
 * @param const struct operands *operands
 *   What the jobs calculate with.
 *
 * @return enum job_result
 *   How the job ended.
 */
static enum job_result multiply_by_vector(const struct operands *operands) {
  const double expected[] = {23.0, 53.0};
  struct vector *result = matrix_mul_vector(operands->square, operands->pair);
  return check_vector(result, expected, 2);
}

/**
 * Makes a vector of a matrix with one row.
 *
 * @param const struct operands *operands
 *   What the jobs calculate with.
 *
 * @return enum job_result
 *   How the job ended.
 */
static enum job_result convert_to_vector(const struct operands *operands) {
  const double expected[] = {5.0, 6.0};
  struct vector *result = matrix_to_vector(operands->row);
  return check_vector(result, expected, 2);
}

/**
 * Creates a matrix.
 *
 * @param const struct operands *operands
 *   What the jobs calculate with.
 *
 * @return enum job_result
 *   How the job ended.
 */
static enum job_result create_matrix(const struct operands *operands) {
  (void)operands;
  const double expected[] = {0.0, 0.0, 0.0, 0.0};
  struct matrix *result = matrix_create(2, 2);
  return check_matrix(result, expected, 2, 2);
}

/**
 * Creates a matrix of random values.
 *
 * @param const struct operands *operands
 *   What the jobs calculate with.
 *
 * @return enum job_result
 *   How the job ended.
 */
static enum job_result create_random_matrix(const struct operands *operands) {
  (void)operands;
  const double expected[] = {2.0, 2.5, 3.0, 3.5};
  // The generator gives 0, 0.25, 0.5 and 0.75, for the range from 2 to 4.
  struct stub_generator_state state = {0};
  struct matrix *result = matrix_create_random(2, 2, 2.0, 4.0, stub_uniform, &state);
  return check_matrix(result, expected, 2, 2);
}

/**
 * Creates a matrix with the values of an array.
 *
 * @param const struct operands *operands
 *   What the jobs calculate with.
 *
 * @return enum job_result
 *   How the job ended.
 */
static enum job_result create_from_array(const struct operands *operands) {
  (void)operands;
  const double values[] = {1.0, 2.0};
  struct matrix *result = matrix_from_array(values, 1, 2);
  return check_matrix(result, values, 1, 2);
}

/**
 * Adds a matrix to itself.
 *
 * @param const struct operands *operands
 *   What the jobs calculate with.
 *
 * @return enum job_result
 *   How the job ended.
 */
static enum job_result add_matrices(const struct operands *operands) {
  const double expected[] = {2.0, 4.0, 6.0, 8.0};
  struct matrix *result = matrix_add(operands->square, operands->square);
  return check_matrix(result, expected, 2, 2);
}

/**
 * Subtracts a matrix from itself.
 *
 * @param const struct operands *operands
 *   What the jobs calculate with.
 *
 * @return enum job_result
 *   How the job ended.
 */
static enum job_result subtract_matrices(const struct operands *operands) {
  const double expected[] = {0.0, 0.0, 0.0, 0.0};
  struct matrix *result = matrix_sub(operands->square, operands->square);
  return check_matrix(result, expected, 2, 2);
}

/**
 * Multiplies a matrix by itself.
 *
 * @param const struct operands *operands
 *   What the jobs calculate with.
 *
 * @return enum job_result
 *   How the job ended.
 */
static enum job_result multiply_matrices(const struct operands *operands) {
  const double expected[] = {7.0, 10.0, 15.0, 22.0};
  struct matrix *result = matrix_mul(operands->square, operands->square);
  return check_matrix(result, expected, 2, 2);
}

/**
 * Multiplies a matrix by a number.
 *
 * @param const struct operands *operands
 *   What the jobs calculate with.
 *
 * @return enum job_result
 *   How the job ended.
 */
static enum job_result scale_matrix(const struct operands *operands) {
  const double expected[] = {2.0, 4.0, 6.0, 8.0};
  struct matrix *result = matrix_scalar_mul(2.0, operands->square);
  return check_matrix(result, expected, 2, 2);
}

/**
 * Transposes a matrix.
 *
 * @param const struct operands *operands
 *   What the jobs calculate with.
 *
 * @return enum job_result
 *   How the job ended.
 */
static enum job_result transpose_matrix(const struct operands *operands) {
  const double expected[] = {1.0, 3.0, 2.0, 4.0};
  struct matrix *result = matrix_transpose(operands->square);
  return check_matrix(result, expected, 2, 2);
}

/**
 * Makes a matrix with one column of a vector.
 *
 * @param const struct operands *operands
 *   What the jobs calculate with.
 *
 * @return enum job_result
 *   How the job ended.
 */
static enum job_result convert_to_matrix(const struct operands *operands) {
  const double expected[] = {7.0, 8.0};
  struct matrix *result = vector_to_matrix(operands->pair);
  return check_matrix(result, expected, 2, 1);
}

/**
 * Creates a list of vectors. Each place in it must be NULL.
 *
 * @param const struct operands *operands
 *   What the jobs calculate with.
 *
 * @return enum job_result
 *   How the job ended.
 */
static enum job_result create_list(const struct operands *operands) {
  (void)operands;
  struct vector **list = vector_create_multiple(LIST_SIZE);
  if (list == NULL) {
    return JOB_REFUSED;
  }
  int null_count = 0;
  for (int i = 0; i < LIST_SIZE; i++) {
    null_count += (list[i] == NULL);
    list[i] = NULL;
  }
  vector_destroy_multiple(list, LIST_SIZE);
  return (null_count == LIST_SIZE) ? JOB_DONE : JOB_WRONG;
}

/**
 * Asks for sizes that must be refused, before the first allocation: a matrix with
 * more values than an int can count, and sizes of 0 and less.
 *
 * @param const struct operands *operands
 *   What the jobs calculate with.
 *
 * @return enum job_result
 *   How the job ended.
 */
static enum job_result ask_for_wrong_sizes(const struct operands *operands) {
  (void)operands;
  const int rows[] = {TOO_MANY_ROWS, 0, 2, -2, 2, -2};
  const int columns[] = {TOO_MANY_ROWS, 2, 0, 2, -2, -2};
  for (size_t i = 0; i < sizeof(rows) / sizeof(rows[0]); i++) {
    struct matrix *matrix = matrix_create(rows[i], columns[i]);
    if (matrix != NULL) {
      matrix_destroy(matrix);
      return JOB_WRONG;
    }
  }
  for (int size = -1; size <= 0; size++) {
    struct vector *vector = vector_create(size);
    struct vector **list = vector_create_multiple(size);
    if (vector != NULL || list != NULL) {
      vector_destroy(vector);
      vector_destroy_multiple(list, size);
      return JOB_WRONG;
    }
  }
  return JOB_DONE;
}

/**
 * Does one job with enough memory, and then with each of its allocations failing:
 * first only that one, and then all from that one on.
 *
 * @param const struct allocating_job *job
 *   The job.
 * @param const struct operands *operands
 *   What the job calculates with.
 * @param struct allocator_counter *counter
 *   The counter that is set as the allocator.
 *
 * @return int
 *   The number of failures: 0 or 1.
 */
static int check_job(const struct allocating_job *job, const struct operands *operands, struct allocator_counter *counter) {
  const size_t earlier_block_count = allocator_counter_blocks(counter);
  const size_t earlier_call_count = allocator_counter_calls(counter);
  const enum job_result result = job->run(operands);
  const size_t call_count = allocator_counter_calls(counter) - earlier_call_count;
  int is_right = (result == JOB_DONE && call_count == job->call_count);
  for (size_t i = 1; i <= call_count; i++) {
    allocator_counter_fail_once(counter, i);
    const enum job_result result_of_one = job->run(operands);
    allocator_counter_fail_from(counter, i);
    const enum job_result result_of_all = job->run(operands);
    allocator_counter_fail_none(counter);
    const size_t block_count = allocator_counter_blocks(counter);
    if (result_of_one != JOB_REFUSED || result_of_all != JOB_REFUSED || block_count != earlier_block_count) {
      printf("  Allocation %zu fails: results %d and %d, and %zu blocks where %zu were before.\n", i, (int)result_of_one, (int)result_of_all, block_count, earlier_block_count);
      is_right = 0;
    }
  }
  printf("[%s] %s: %zu calls for memory, expected %zu, and each failure is reported.\n", (is_right == 1) ? "Passed" : "Failed", job->name, call_count, job->call_count);
  return (is_right == 1) ? 0 : 1;
}

/**
 * Does every job.
 *
 * @param const struct operands *operands
 *   What the jobs calculate with.
 * @param struct allocator_counter *counter
 *   The counter that is set as the allocator.
 *
 * @return int
 *   The number of failures.
 */
static int check_all_jobs(const struct operands *operands, struct allocator_counter *counter) {
  // A vector or a matrix is two blocks: the object and its values.
  const struct allocating_job jobs[] = {
    {"vector_create()", create_vector, 2},
    {"vector_create_zeros()", create_zeros, 2},
    {"vector_create_with_value()", create_with_value, 2},
    {"vector_create_random()", create_random_vector, 2},
    {"vector_clone()", clone_vector, 2},
    {"vector_concatenate()", concatenate, 2},
    {"vector_add()", add_vectors, 2},
    {"vector_sub()", subtract_vectors, 2},
    {"vector_hadamard_product()", multiply_items, 2},
    {"vector_scalar_mul()", scale_vector, 2},
    {"vector_scalar_sub()", subtract_from_number, 2},
    {"matrix_mul_vector()", multiply_by_vector, 2},
    {"matrix_to_vector()", convert_to_vector, 2},
    {"matrix_create()", create_matrix, 2},
    {"matrix_create_random()", create_random_matrix, 2},
    {"matrix_from_array()", create_from_array, 2},
    {"matrix_add()", add_matrices, 2},
    {"matrix_sub()", subtract_matrices, 2},
    {"matrix_mul()", multiply_matrices, 2},
    {"matrix_scalar_mul()", scale_matrix, 2},
    {"matrix_transpose()", transpose_matrix, 2},
    {"vector_to_matrix()", convert_to_matrix, 2},
    {"vector_create_multiple()", create_list, 1},
    {"Sizes that are refused", ask_for_wrong_sizes, 0}
  };
  int failure_count = 0;
  for (size_t i = 0; i < sizeof(jobs) / sizeof(jobs[0]); i++) {
    failure_count += check_job(&jobs[i], operands, counter);
  }
  return failure_count;
}

/** {@inheritdoc} */
int run_allocation_unit_tests(struct allocator_counter *counter) {
  printf("------------ Each allocation fails. ------------\n");
  const double square_values[] = {1.0, 2.0, 3.0, 4.0};
  const double row_values[] = {5.0, 6.0};
  struct matrix *square = matrix_from_array(square_values, 2, 2);
  struct matrix *row = matrix_from_array(row_values, 1, 2);
  struct vector *pair = vector_create_with_value(2, 7.0);
  int failure_count = 0;
  if (square == NULL || row == NULL || pair == NULL) {
    printf("[Failed] The objects for the jobs could not be created.\n");
    failure_count = 1;
  } else {
    pair->items[1] = 8.0;
    const struct operands operands = {.square = square, .row = row, .pair = pair};
    failure_count = check_all_jobs(&operands, counter);
  }
  matrix_destroy(square);
  matrix_destroy(row);
  vector_destroy(pair);
  return (failure_count == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}
