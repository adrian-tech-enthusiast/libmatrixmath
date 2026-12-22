#include <stddef.h>
#include <string.h>
#include "malloc_wrapper.h"

/**
 * The wrapper serves the build that links the test app with -Wl,--wrap=malloc
 * and -Wl,--wrap=calloc and defines MATRIXMATH_TEST_MALLOC_WRAPPER (the
 * canonical test build, .github/build.sh); every other build compiles it away.
 */
#ifdef MATRIXMATH_TEST_MALLOC_WRAPPER

/**
 * The C library's malloc(): the linker gives it this name when it redirects
 * every call of the app to __wrap_malloc().
 *
 * @param size_t size
 *   The number of bytes to allocate.
 *
 * @return void*
 *   The new block; otherwise NULL.
 */
void *__real_malloc(size_t size);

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
void *__wrap_malloc(size_t size);

/**
 * The C library's calloc(): the linker gives it this name when it redirects
 * every call of the app to __wrap_calloc().
 *
 * @param size_t count
 *   The number of items to allocate.
 * @param size_t size
 *   The size in bytes of each item.
 *
 * @return void*
 *   The new block, filled with zeros; otherwise NULL.
 */
void *__real_calloc(size_t count, size_t size);

/**
 * Serve one calloc call of the test app.
 *
 * The linker redirects every zeroing allocation call in the app here
 * (-Wl,--wrap=calloc). It counts the call and either fails it, when the test
 * asked for this call number to fail, or serves it from the real allocator.
 * The fill byte does not apply to a calloc block: calloc zeroes the block by
 * contract, and the library's zeroed-storage reads rely on that.
 *
 * @param size_t count
 *   The number of items to allocate.
 * @param size_t size
 *   The size in bytes of each item.
 *
 * @return void*
 *   The zeroed allocated block, or NULL for the call number the test asked to
 *   fail.
 */
void *__wrap_calloc(size_t count, size_t size);

/**
 * The number of calls since the last reset, the number of the call to fail
 * (0 fails none), and the byte to fill every new block with (0 fills none).
 * The tests are single-threaded, so plain globals need no lock.
 */
static int call_count = 0;
static int fail_call_number = 0;
static unsigned char block_fill_byte = 0;

/** {@inheritdoc} */
void malloc_wrapper_reset(void) {
  call_count = 0;
  fail_call_number = 0;
  block_fill_byte = 0;
}

/** {@inheritdoc} */
void malloc_wrapper_fail_call_number(int call_number) {
  fail_call_number = call_number;
}

/** {@inheritdoc} */
int malloc_wrapper_call_count(void) {
  return call_count;
}

/** {@inheritdoc} */
void malloc_wrapper_fill_blocks(unsigned char fill_byte) {
  block_fill_byte = fill_byte;
}

/** {@inheritdoc} */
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
    memset(block, block_fill_byte, size);
  }
  // Return the allocated block.
  return block;
}

/** {@inheritdoc} */
void *__wrap_calloc(size_t count, size_t size) {
  // Count the call.
  call_count = call_count + 1;
  // Fail the call the test asked for, and only that one.
  if (fail_call_number != 0 && call_count == fail_call_number) {
    return NULL;
  }
  // Serve the call from the real allocator; the block comes zeroed.
  void *block = __real_calloc(count, size);
  // Return the allocated block.
  return block;
}

#endif // MATRIXMATH_TEST_MALLOC_WRAPPER
