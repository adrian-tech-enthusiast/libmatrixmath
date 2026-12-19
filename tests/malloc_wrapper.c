#include <stddef.h>
#include "malloc_wrapper.h"

// The wrapper serves the build that links the test app with -Wl,--wrap=malloc
// and defines MATRIXMATH_TEST_MALLOC_WRAPPER (the canonical test build,
// .github/build.sh); every other build compiles it away.
#ifdef MATRIXMATH_TEST_MALLOC_WRAPPER

// The real allocator: with -Wl,--wrap=malloc, every allocation call in the
// app is redirected to __wrap_malloc below, and __real_malloc resolves to the
// libc function itself.
void *__real_malloc(size_t size);

// The entry point the linker redirects the app's allocation calls to.
void *__wrap_malloc(size_t size);

// The number of calls since the last reset, the number of the call to fail
// (0 fails none), and the byte to fill every new block with (0 fills none).
// The tests are single-threaded, so plain globals need no lock.
static int call_count = 0;
static int fail_call_number = 0;
static unsigned char block_fill_byte = 0;

/**
 * {@inheritdoc}
 */
void malloc_wrapper_reset(void) {
  call_count = 0;
  fail_call_number = 0;
  block_fill_byte = 0;
}

/**
 * {@inheritdoc}
 */
void malloc_wrapper_fail_call_number(int call_number) {
  fail_call_number = call_number;
}

/**
 * {@inheritdoc}
 */
int malloc_wrapper_call_count(void) {
  return call_count;
}

/**
 * {@inheritdoc}
 */
void malloc_wrapper_fill_blocks(unsigned char fill_byte) {
  block_fill_byte = fill_byte;
}

/**
 * Fill one allocated block with the fill byte.
 *
 * The wrapper calls this for every new block while the block fill is on, so a
 * pointer the code under test did not initialize holds the fill byte instead
 * of NULL, and reading it crashes instead of passing by luck.
 *
 * @param void *block
 *   The allocated block to fill.
 * @param size_t size
 *   The number of bytes of the block.
 */
static void malloc_wrapper_fill_block(void *block, size_t size) {
  unsigned char *bytes = block;
  for (size_t i = 0; i < size; i++) {
    bytes[i] = block_fill_byte;
  }
}

/**
 * Serve one malloc call of the test app.
 *
 * The linker redirects every malloc call in the app here
 * (-Wl,--wrap=malloc). It counts the call and either fails it, when the test
 * asked for this call number to fail, or serves it from the real allocator,
 * filling the new block with the fill byte when the test asked for one.
 *
 * @param size_t size
 *   The number of bytes to allocate.
 *
 * @return void*
 *   The allocated block, or NULL for the call number the test asked to fail.
 */
void *__wrap_malloc(size_t size) {
  // Count the call.
  call_count = call_count + 1;
  // Fail the call the test asked for, and only that one.
  if (fail_call_number != 0 && call_count == fail_call_number) {
    return NULL;
  }
  // Serve the call from the real allocator.
  void *block = __real_malloc(size);
  // Fill the new block when the test asked for a fill.
  if (block != NULL && block_fill_byte != 0) {
    malloc_wrapper_fill_block(block, size);
  }
  // Return the allocated block.
  return block;
}

#endif /* MATRIXMATH_TEST_MALLOC_WRAPPER */
