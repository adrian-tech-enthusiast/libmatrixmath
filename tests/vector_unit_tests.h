#ifndef VECTOR_UNIT_TESTS_H
#define VECTOR_UNIT_TESTS_H

/**
 * Vectors tests function.
 *
 * @return int
 *   EXIT_SUCCESS when every check passes, otherwise EXIT_FAILURE.
 */
int vector_tests(void);

/**
 * The vector_print output capture test: it redirects standard output into a
 * temporary file, checks the text vector_print writes and removes the file.
 *
 * It must run last in the test program: standard C11 cannot restore the
 * original standard output after the redirect, so every other suite must have
 * printed its reports before it; its own check reports on standard error.
 *
 * @return int
 *   EXIT_SUCCESS when the check passes, otherwise EXIT_FAILURE.
 */
int vector_tests_output_capture(void);

#endif // VECTOR_UNIT_TESTS_H
