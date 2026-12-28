/**
 * @file allocation_unit_tests.c
 * @brief The tests in which memory is missing.
 */

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <allocator_counter.h>
#include <test.h>
#include "../include/matrixmath.h"
#include "allocation_unit_tests.h"
#include "stub_generator.h"
#include "test_checks.h"

/**
 * How often each job asks for memory: once for the object, once for its values.
 */
#define REQUEST_COUNT 2

/**
 * The most rounds of a job: one more than any job here needs.
 */
#define MOST_ROUNDS 4

/**
 * The room for the name of a check.
 */
#define NAME_SIZE 100

/**
 * The values of the matrix whose rows are [1, 2] and [3, 4].
 */
static double square_values[] = {1.0, 2.0, 3.0, 4.0};

/**
 * The matrix whose rows are [1, 2] and [3, 4].
 */
static const struct matrix square = {.items = square_values, .rows = 2, .columns = 2};

/**
 * The values of the matrix with the row [5, 6].
 */
static double row_values[] = {5.0, 6.0};

/**
 * The matrix with the row [5, 6].
 */
static const struct matrix row = {.items = row_values, .rows = 1, .columns = 2};

/**
 * The values of the vector [7, 8].
 */
static double pair_values[] = {7.0, 8.0};

/**
 * The vector [7, 8].
 */
static const struct vector pair = {.items = pair_values, .count = 2};

/**
 * Tell whether two lists of numbers are the same.
 *
 * @param const double *values
 *   The numbers.
 * @param const double *expected
 *   The right ones.
 * @param int count
 *   The number of values in each list.
 *
 * @return enum allocator_job_result
 *   ALLOCATOR_JOB_DONE when they are, otherwise ALLOCATOR_JOB_WRONG.
 */
static enum allocator_job_result compare_values(const double *values, const double *expected, int count) {
  for (int i = 0; i < count; i++) {
    if (values[i] != expected[i]) {
      return ALLOCATOR_JOB_WRONG;
    }
  }
  return ALLOCATOR_JOB_DONE;
}

/**
 * Compare a vector that a function returned with the right one, and free it.
 *
 * @param struct vector *result
 *   The vector, or NULL.
 * @param const double *expected
 *   Its right values.
 * @param int count
 *   Their number.
 *
 * @return enum allocator_job_result
 *   ALLOCATOR_JOB_FAILED for NULL, ALLOCATOR_JOB_DONE for the right vector, otherwise ALLOCATOR_JOB_WRONG.
 */
static enum allocator_job_result check_vector(struct vector *result, const double *expected, int count) {
  if (result == NULL) {
    return ALLOCATOR_JOB_FAILED;
  }
  enum allocator_job_result job_result = ALLOCATOR_JOB_WRONG;
  if (result->count == count) {
    job_result = compare_values(result->items, expected, count);
  }
  vector_destroy(result);
  return job_result;
}

/**
 * Compare a matrix that a function returned with the right one, and free it.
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
 * @return enum allocator_job_result
 *   ALLOCATOR_JOB_FAILED for NULL, ALLOCATOR_JOB_DONE for the right matrix, otherwise ALLOCATOR_JOB_WRONG.
 */
static enum allocator_job_result check_matrix(struct matrix *result, const double *expected, int rows, int columns) {
  if (result == NULL) {
    return ALLOCATOR_JOB_FAILED;
  }
  enum allocator_job_result job_result = ALLOCATOR_JOB_WRONG;
  if (result->rows == rows && result->columns == columns) {
    job_result = compare_values(result->items, expected, rows * columns);
  }
  matrix_destroy(result);
  return job_result;
}

/**
 * Create a vector.
 *
 * @param void *context
 *   Not used.
 *
 * @return enum allocator_job_result
 *   How the job ended.
 */
static enum allocator_job_result create_vector(void *context) {
  (void)context;
  const double expected[] = {0.0, 0.0};
  struct vector *result = vector_create(2);
  return check_vector(result, expected, 2);
}

/**
 * Create a vector with one value everywhere.
 *
 * @param void *context
 *   Not used.
 *
 * @return enum allocator_job_result
 *   How the job ended.
 */
static enum allocator_job_result create_with_value(void *context) {
  (void)context;
  const double expected[] = {3.0, 3.0};
  struct vector *result = vector_create_with_value(2, 3.0);
  return check_vector(result, expected, 2);
}

/**
 * Create a vector of random values.
 *
 * @param void *context
 *   Not used.
 *
 * @return enum allocator_job_result
 *   How the job ended.
 */
static enum allocator_job_result create_random_vector(void *context) {
  (void)context;
  const double expected[] = {2.0, 2.5};
  // The generator gives 0 and 0.25, for the range from 2 to 4.
  struct stub_generator_state state = {0};
  const struct random_fill fill = {.minimum = 2.0, .maximum = 4.0, .uniform = stub_uniform, .state = &state};
  struct vector *result = vector_create_random(2, &fill);
  return check_vector(result, expected, 2);
}

/**
 * Copy a vector.
 *
 * @param void *context
 *   Not used.
 *
 * @return enum allocator_job_result
 *   How the job ended.
 */
static enum allocator_job_result clone_vector(void *context) {
  (void)context;
  const double expected[] = {7.0, 8.0};
  struct vector *result = vector_clone(&pair);
  return check_vector(result, expected, 2);
}

/**
 * Join a vector with itself.
 *
 * @param void *context
 *   Not used.
 *
 * @return enum allocator_job_result
 *   How the job ended.
 */
static enum allocator_job_result concatenate(void *context) {
  (void)context;
  const double expected[] = {7.0, 8.0, 7.0, 8.0};
  struct vector *result = vector_concatenate(&pair, &pair);
  return check_vector(result, expected, 4);
}

/**
 * Add a vector to itself.
 *
 * @param void *context
 *   Not used.
 *
 * @return enum allocator_job_result
 *   How the job ended.
 */
static enum allocator_job_result add_vectors(void *context) {
  (void)context;
  const double expected[] = {14.0, 16.0};
  struct vector *result = vector_add(&pair, &pair);
  return check_vector(result, expected, 2);
}

/**
 * Subtract a vector from itself.
 *
 * @param void *context
 *   Not used.
 *
 * @return enum allocator_job_result
 *   How the job ended.
 */
static enum allocator_job_result subtract_vectors(void *context) {
  (void)context;
  const double expected[] = {0.0, 0.0};
  struct vector *result = vector_sub(&pair, &pair);
  return check_vector(result, expected, 2);
}

/**
 * Multiply the items of a vector with themselves.
 *
 * @param void *context
 *   Not used.
 *
 * @return enum allocator_job_result
 *   How the job ended.
 */
static enum allocator_job_result multiply_items(void *context) {
  (void)context;
  const double expected[] = {49.0, 64.0};
  struct vector *result = vector_hadamard_product(&pair, &pair);
  return check_vector(result, expected, 2);
}

/**
 * Multiply a vector by a number.
 *
 * @param void *context
 *   Not used.
 *
 * @return enum allocator_job_result
 *   How the job ended.
 */
static enum allocator_job_result scale_vector(void *context) {
  (void)context;
  const double expected[] = {14.0, 16.0};
  struct vector *result = vector_scalar_mul(2.0, &pair);
  return check_vector(result, expected, 2);
}

/**
 * Subtract a vector's items from a number.
 *
 * @param void *context
 *   Not used.
 *
 * @return enum allocator_job_result
 *   How the job ended.
 */
static enum allocator_job_result subtract_from_number(void *context) {
  (void)context;
  const double expected[] = {3.0, 2.0};
  struct vector *result = vector_scalar_sub(10.0, &pair);
  return check_vector(result, expected, 2);
}

/**
 * Multiply a matrix by a vector.
 *
 * @param void *context
 *   Not used.
 *
 * @return enum allocator_job_result
 *   How the job ended.
 */
static enum allocator_job_result multiply_by_vector(void *context) {
  (void)context;
  const double expected[] = {23.0, 53.0};
  struct vector *result = matrix_mul_vector(&square, &pair);
  return check_vector(result, expected, 2);
}

/**
 * Make a vector of a matrix with one row.
 *
 * @param void *context
 *   Not used.
 *
 * @return enum allocator_job_result
 *   How the job ended.
 */
static enum allocator_job_result convert_to_vector(void *context) {
  (void)context;
  const double expected[] = {5.0, 6.0};
  struct vector *result = matrix_to_vector(&row);
  return check_vector(result, expected, 2);
}

/**
 * Create a matrix.
 *
 * @param void *context
 *   Not used.
 *
 * @return enum allocator_job_result
 *   How the job ended.
 */
static enum allocator_job_result create_matrix(void *context) {
  (void)context;
  const double expected[] = {0.0, 0.0, 0.0, 0.0};
  struct matrix *result = matrix_create(2, 2);
  return check_matrix(result, expected, 2, 2);
}

/**
 * Create a matrix of random values.
 *
 * @param void *context
 *   Not used.
 *
 * @return enum allocator_job_result
 *   How the job ended.
 */
static enum allocator_job_result create_random_matrix(void *context) {
  (void)context;
  const double expected[] = {2.0, 2.5, 3.0, 3.5};
  // The generator gives 0, 0.25, 0.5 and 0.75, for the range from 2 to 4.
  struct stub_generator_state state = {0};
  const struct random_fill fill = {.minimum = 2.0, .maximum = 4.0, .uniform = stub_uniform, .state = &state};
  struct matrix *result = matrix_create_random(2, 2, &fill);
  return check_matrix(result, expected, 2, 2);
}

/**
 * Create a matrix with the values of an array.
 *
 * @param void *context
 *   Not used.
 *
 * @return enum allocator_job_result
 *   How the job ended.
 */
static enum allocator_job_result create_from_array(void *context) {
  (void)context;
  const double values[] = {1.0, 2.0};
  struct matrix *result = matrix_from_array(values, 1, 2);
  return check_matrix(result, values, 1, 2);
}

/**
 * Add a matrix to itself.
 *
 * @param void *context
 *   Not used.
 *
 * @return enum allocator_job_result
 *   How the job ended.
 */
static enum allocator_job_result add_matrices(void *context) {
  (void)context;
  const double expected[] = {2.0, 4.0, 6.0, 8.0};
  struct matrix *result = matrix_add(&square, &square);
  return check_matrix(result, expected, 2, 2);
}

/**
 * Subtract a matrix from itself.
 *
 * @param void *context
 *   Not used.
 *
 * @return enum allocator_job_result
 *   How the job ended.
 */
static enum allocator_job_result subtract_matrices(void *context) {
  (void)context;
  const double expected[] = {0.0, 0.0, 0.0, 0.0};
  struct matrix *result = matrix_sub(&square, &square);
  return check_matrix(result, expected, 2, 2);
}

/**
 * Multiply a matrix by itself.
 *
 * @param void *context
 *   Not used.
 *
 * @return enum allocator_job_result
 *   How the job ended.
 */
static enum allocator_job_result multiply_matrices(void *context) {
  (void)context;
  const double expected[] = {7.0, 10.0, 15.0, 22.0};
  struct matrix *result = matrix_mul(&square, &square);
  return check_matrix(result, expected, 2, 2);
}

/**
 * Multiply a matrix by a number.
 *
 * @param void *context
 *   Not used.
 *
 * @return enum allocator_job_result
 *   How the job ended.
 */
static enum allocator_job_result scale_matrix(void *context) {
  (void)context;
  const double expected[] = {2.0, 4.0, 6.0, 8.0};
  struct matrix *result = matrix_scalar_mul(2.0, &square);
  return check_matrix(result, expected, 2, 2);
}

/**
 * Transpose a matrix.
 *
 * @param void *context
 *   Not used.
 *
 * @return enum allocator_job_result
 *   How the job ended.
 */
static enum allocator_job_result transpose_matrix(void *context) {
  (void)context;
  const double expected[] = {1.0, 3.0, 2.0, 4.0};
  struct matrix *result = matrix_transpose(&square);
  return check_matrix(result, expected, 2, 2);
}

/**
 * Make a matrix with one column of a vector.
 *
 * @param void *context
 *   Not used.
 *
 * @return enum allocator_job_result
 *   How the job ended.
 */
static enum allocator_job_result convert_to_matrix(void *context) {
  (void)context;
  const double expected[] = {7.0, 8.0};
  struct matrix *result = vector_to_matrix(&pair);
  return check_matrix(result, expected, 2, 1);
}

/**
 * A job that allocates.
 */
struct memory_case {

  /**
   * The function that it calls.
   *
   * @var const char *name.
   */
  const char *name;

  /**
   * The job.
   *
   * @var allocator_job_function job.
   */
  allocator_job_function job;
};

/**
 * One job for each function that allocates.
 */
static const struct memory_case memory_cases[] = {
  {"vector_create()", create_vector},
  {"vector_create_with_value()", create_with_value},
  {"vector_create_random()", create_random_vector},
  {"vector_clone()", clone_vector},
  {"vector_concatenate()", concatenate},
  {"vector_add()", add_vectors},
  {"vector_sub()", subtract_vectors},
  {"vector_hadamard_product()", multiply_items},
  {"vector_scalar_mul()", scale_vector},
  {"vector_scalar_sub()", subtract_from_number},
  {"matrix_mul_vector()", multiply_by_vector},
  {"matrix_to_vector()", convert_to_vector},
  {"matrix_create()", create_matrix},
  {"matrix_create_random()", create_random_matrix},
  {"matrix_from_array()", create_from_array},
  {"matrix_add()", add_matrices},
  {"matrix_sub()", subtract_matrices},
  {"matrix_mul()", multiply_matrices},
  {"matrix_scalar_mul()", scale_matrix},
  {"matrix_transpose()", transpose_matrix},
  {"vector_to_matrix()", convert_to_matrix},
};

/**
 * Let each request for memory of each job fail, once alone and once with all requests after it:
 * the function returns NULL then, and leaves no block.
 *
 * @return int
 *   The number of failures.
 */
static int check_missing_memory(void) {
  struct allocator_counter *counter = allocator_counter_of_program();
  int failure_count = 0;
  for (size_t i = 0; i < sizeof(memory_cases) / sizeof(memory_cases[0]); i++) {
    const struct memory_case *test = &memory_cases[i];
    char text[ALLOCATOR_COUNTER_TEXT_SIZE];
    struct allocator_counter_report report = allocator_counter_fail_each(counter, test->job, NULL, MOST_ROUNDS);
    int is_right = allocator_counter_describe(&report, REQUEST_COUNT, text, sizeof(text));
    failure_count += unit_test_report(test->name, is_right, text);

    char name[NAME_SIZE];
    (void)snprintf(name, sizeof(name), "%s, with no memory after that", test->name);  // The room is enough for each name.
    report = allocator_counter_fail_from_each(counter, test->job, NULL, MOST_ROUNDS);
    is_right = allocator_counter_describe(&report, REQUEST_COUNT, text, sizeof(text));
    failure_count += unit_test_report(name, is_right, text);
  }
  return failure_count;
}

/**
 * Count the requests for memory of a new matrix. All of them fail, so that also
 * the largest matrix needs no memory here.
 *
 * @param int rows
 *   Its rows.
 * @param int columns
 *   Its columns.
 *
 * @return size_t
 *   The number of requests: 0 when the size was refused before.
 */
static size_t count_matrix_requests(int rows, int columns) {
  struct allocator_counter *counter = allocator_counter_of_program();
  size_t earlier_count = allocator_counter_calls(counter);
  allocator_counter_fail_from(counter, 1);
  struct matrix *matrix = matrix_create(rows, columns);
  allocator_counter_fail_none(counter);
  matrix_destroy(matrix);
  return allocator_counter_calls(counter) - earlier_count;
}

/**
 * A size of a matrix, and how often it asks for memory when each request fails.
 */
struct size_case {

  /**
   * The number of rows.
   *
   * @var int rows.
   */
  int rows;

  /**
   * The number of columns.
   *
   * @var int columns.
   */
  int columns;

  /**
   * 1 for a size that is allowed, otherwise 0: it is refused before.
   *
   * @var size_t request_count.
   */
  size_t request_count;
};

/**
 * The sizes on both sides of each limit. A matrix has at most INT_MAX values:
 * 46340 * 46340 is below it, and 46341 * 46341 above.
 */
static const struct size_case size_cases[] = {
  {1, 1, 1},
  {1, INT_MAX, 1},
  {INT_MAX, 1, 1},
  {46340, 46340, 1},
  {46341, 46341, 0},
  {0, 2, 0},
  {2, 0, 0},
  {-2, 2, 0},
  {2, -2, 0},
  {-2, -2, 0},
};

/**
 * Ask for matrices of each size.
 *
 * @return int
 *   The number of failures.
 */
static int check_matrix_sizes(void) {
  int failure_count = 0;
  for (size_t i = 0; i < sizeof(size_cases) / sizeof(size_cases[0]); i++) {
    const struct size_case *test = &size_cases[i];
    size_t request_count = count_matrix_requests(test->rows, test->columns);
    char name[NAME_SIZE];
    (void)snprintf(name, sizeof(name), "a matrix of %dx%d", test->rows, test->columns);  // The room is enough for two ints.
    failure_count += unit_test_report(name, request_count == test->request_count, (test->request_count == 1) ? "is asked for" : "is refused without a request");
  }
  return failure_count;
}

/**
 * Ask for vectors with 0 and with -1 values.
 *
 * @return int
 *   The number of failures.
 */
static int check_refused_vector_sizes(void) {
  const struct allocator_counter *counter = allocator_counter_of_program();
  size_t earlier_count = allocator_counter_calls(counter);
  struct vector *empty = vector_create(0);
  struct vector *negative = vector_create(-1);
  size_t request_count = allocator_counter_calls(counter) - earlier_count;
  vector_destroy(empty);
  vector_destroy(negative);
  return unit_test_report("vectors with 0 and with -1 values", request_count == 0, "are refused without a request");
}

/**
 * Join two vectors that have INT_MAX values together, the most that an int can
 * count. The memory for them fails.
 *
 * @return int
 *   The number of failures.
 */
static int check_largest_concatenation(void) {
  struct allocator_counter *counter = allocator_counter_of_program();
  const struct vector longer = {.items = pair_values, .count = INT_MAX - 2};
  size_t earlier_count = allocator_counter_calls(counter);
  allocator_counter_fail_from(counter, 1);
  struct vector *result = vector_concatenate(&longer, &pair);
  allocator_counter_fail_none(counter);
  size_t request_count = allocator_counter_calls(counter) - earlier_count;
  vector_destroy(result);
  return unit_test_report("vector_concatenate() to INT_MAX values", request_count == 1, "asks for the memory");
}

/** {@inheritdoc} */
int run_allocation_unit_tests(void) {
  int failure_count = check_missing_memory();
  failure_count += check_matrix_sizes();
  failure_count += check_refused_vector_sizes();
  failure_count += check_largest_concatenation();
  return (failure_count == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}
