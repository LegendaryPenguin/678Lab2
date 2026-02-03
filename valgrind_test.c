/* valgrind_test.c
 *
 * This is a test program for use with Valgrind. It demonstrates a few of the
 * error cases Valgrind catches.
 *
 *   Author: Jamie Robinson
 *
 *   Compile with:  make valgrind-test-build
 *       Run with:  valgrind ./valgrind-test
 */

#include <stdlib.h>

void* still_reachable;
void* possibly_lost;

int main() {

  // This variable used to start with a random value (because it was never set).
  // That made the loop behave randomly and Valgrind had a result about "uninitialized value used".
  // I set it to 0 so the loop starts in a predictable way.
  int uninitialized_variable = 0;

  for (; uninitialized_variable < 100; uninitialized_variable++) {

    // We create a pointer on the heap (definitely_lost) that will itself point to another heap block.
    // Originally, this pointer was never freed, so Valgrind called it "definitely lost".
    void** definitely_lost = (void**) malloc(sizeof(void*));

    if (definitely_lost == NULL) {
      return 1;
    }

    // This allocates a second heap block and stores its address inside definitely_lost.
    // Originally, this inner heap block was also never freed, so Valgrind called it "indirectly lost"
    // (because the only way to reach it was through definitely_lost).
    *definitely_lost = (void*) malloc(7);

    if (*definitely_lost == NULL) {
      free(definitely_lost);
      return 1;
    }

    // Originally, both allocations leaked because we never freed them.
    // Step 1: free the inside allocation FIRST (the one that definitely_lost points to),
    // so Valgrind no longer reports "indirectly lost".
    free(*definitely_lost);
    *definitely_lost = NULL;

    // Step 2: now free the outer pointer itself,
    // so Valgrind no longer reports "definitely lost".
    free(definitely_lost);
    definitely_lost = NULL;
  }

  // This memory block was originally never freed, but since a global variable pointed to it,
  // Valgrind called it "still reachable" (not freed, but still accessible at program end).
  still_reachable = malloc(42);
  if (still_reachable == NULL) {
    return 1;
  }

  // To fix that, I free it before exiting so there is nothing left allocated at the end.
  free(still_reachable);
  still_reachable = NULL;

  // Originally, the code did malloc(10) and then moved the pointer forward by 4 bytes.
  // That made us lose the original start address of the allocation, so Valgrind called it possibly lost.
  // To fix this, I kept a separate variable (original) that still points to the beginning so we can free correctly.
  char* original = (char*) malloc(10);
  if (original == NULL) {
    return 1;
  }

  // We still demonstrate the "weird pointer points into the middle" idea,
  // but we do NOT lose the original base pointer anymore.
  possibly_lost = original + 4; // points into the block (for demonstration)

  // Free MUST be called on the original base pointer (the start of the allocation).
  // If you free the shifted pointer, it's invalid. If you lose the base pointer, it's a leak.
  free(original);
  possibly_lost = NULL;

  return 0;
}
