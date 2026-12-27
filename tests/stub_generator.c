/**
 * @file stub_generator.c
 * @brief A generator for the tests that always gives the same numbers.
 */

#include <stddef.h>
#include "stub_generator.h"

/** {@inheritdoc} */
double stub_uniform(void *state) {
  static const double numbers[] = {0.0, 0.25, 0.5, 0.75};
  struct stub_generator_state *generator_state = state;
  size_t position = (size_t)generator_state->index % (sizeof(numbers) / sizeof(numbers[0]));
  generator_state->index++;
  return numbers[position];
}
