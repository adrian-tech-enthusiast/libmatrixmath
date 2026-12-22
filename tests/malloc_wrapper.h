#ifndef MALLOC_WRAPPER_H
#define MALLOC_WRAPPER_H

/**
 * Reset the call counter and disarm the failed call and the block fill.
 *
 * The wrapper (tests/malloc_wrapper.c) counts every malloc and calloc call of
 * the test app since the last reset and fails one of them on request, so a
 * test can run an allocation failure path of a function. It also fills every
 * new malloc block with a nonzero byte on request, so a test can check that an
 * operation initializes what it allocates. These functions exist only in a
 * build that defines MATRIXMATH_TEST_MALLOC_WRAPPER and links the test app
 * with -Wl,--wrap=malloc and -Wl,--wrap=calloc; every other build compiles the
 * wrapper away.
 */
void malloc_wrapper_reset(void);

/**
 * Fail the call_number-th allocation call since the last reset.
 *
 * @param int call_number
 *   The 1-based number of the call to fail; 0 fails no call.
 */
void malloc_wrapper_fail_call_number(int call_number);

/**
 * The number of allocation calls seen since the last reset.
 *
 * @return int
 *   The number of calls the wrapper has seen.
 */
int malloc_wrapper_call_count(void);

/**
 * Fill every new malloc block with a byte, so a missed initialization crashes.
 *
 * From this call on, the wrapper fills every block its malloc calls allocate
 * with fill_byte, so a pointer the code under test did not initialize holds a
 * value no code chose, and reading it crashes instead of passing by luck. The
 * fill does not apply to calloc blocks: calloc zeroes them by contract, and
 * the library's zeroed-storage reads rely on that. A fill_byte of 0 turns the
 * fill off; the fill is off by default, and malloc_wrapper_reset() turns it
 * off again.
 *
 * @param unsigned char fill_byte
 *   The byte every new malloc block gets; 0 turns the fill off.
 */
void malloc_wrapper_fill_blocks(unsigned char fill_byte);

#endif // MALLOC_WRAPPER_H
