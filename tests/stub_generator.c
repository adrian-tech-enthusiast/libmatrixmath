#include <stddef.h>
#include "stub_generator.h"

/**
 * The fixed sequence the stub generator returns, all values in [0, 1).
 */
static const double stub_uniform_values[] = {0.0, 0.25, 0.5, 0.75};

/**
 * The number of values in the fixed sequence.
 */
static const size_t stub_uniform_value_count = sizeof(stub_uniform_values) / sizeof(stub_uniform_values[0]);

/**
 * {@inheritdoc}
 */
double stub_uniform(void *state) {
  struct stub_generator_state *generator_state = state;
  // The position cycles through the fixed sequence.
  size_t position = ((size_t)generator_state->index) % stub_uniform_value_count;
  double value = stub_uniform_values[position];
  // Advance the position for the next call.
  generator_state->index = generator_state->index + 1;
  // Return the value at the position.
  return value;
}
