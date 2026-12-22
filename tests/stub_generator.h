#ifndef STUB_GENERATOR_H
#define STUB_GENERATOR_H

/**
 * The state of the fixed-sequence stub generator: the position in the sequence.
 */
struct stub_generator_state {

  /**
   * The number of calls made so far; the generator returns the value at this
   * position in the fixed sequence, cycling.
   *
   * @var int index.
   */
  int index;
};

/**
 * The caller's generator for the tests: returns a fixed sequence of values in
 * [0, 1), cycling, so a random fill has known answers.
 *
 * The library takes the caller's generator and keeps no global state; the tests
 * supply this fixed-sequence stub so every random result is known exactly.
 *
 * @param void *state
 *   The stub's state, a struct stub_generator_state whose index advances.
 *
 * @return double
 *   The next value in the fixed sequence, in [0, 1).
 */
double stub_uniform(void *state);

#endif // STUB_GENERATOR_H
