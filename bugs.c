#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <stdint.h>   // needed for intptr_t

// In c, types are really just an indication of how large a data type is.

struct Storage {
  intptr_t num_bugs_on_mars;
  const char* scary_bug;

  // The sentence array was only size 6 and did NOT have space for a NULL at the end.
  // echo() expects a NULL-terminated array, so it kept reading into random memory
  // I increased this to 7 and will put NULL at the endso echo() knows when to stop.
  char* sentence[7]; // grew array to allow NULL termination

  const char* colorful_bug; 
  intptr_t num_bugs_on_earth;
  intptr_t num_bugs_on_venus;
  char* useless_bug;
};

// Print a **NULL terminated** array of strings to standard out
void echo(char** strs) {
  if (*strs != NULL) {
    printf("%s ", *strs);
    fflush(stdout);
    echo(strs + 1);
  }
}

// Print forward and backward (This was broken)
void echoohce(char** strs) {
  char** iter;
  char** stop_beginning = strs - 1;

  // This was printing the POINTER ADDRESS instead of the actual string.
  // It was doing printf("%s", iter) instead of printf("%s", *iter).
  for (iter = strs; *iter != NULL; ++iter)
    printf("%s ", *iter);

  fflush(stdout);

  --iter;

  // The reverse loop condition was wrong and would go out of bounds.
  // I changed the stopping condition so it correctly stops before going
  // past the beginning of the array. This original was looking for NULL again,
  for (; iter != stop_beginning; --iter)
    printf("%s ", *iter);

  printf("\n");
  fflush(stdout);
}

int main(int argc, char** argv) {
  struct Storage bug_info;

  // num_bugs_on_mars was being printed before being initialized.
  // That caused random values to appear.
  // I moved initialization before printing so it always prints 0.
  bug_info.num_bugs_on_mars = 0;

  bug_info.num_bugs_on_earth = 7400000000LL * 200000000LL;
  bug_info.num_bugs_on_venus = 0;
  bug_info.colorful_bug = "butterfly";
  bug_info.useless_bug = "mosquito";
  bug_info.scary_bug = "~~~~~~~~ SPIDER!!! ~~~~~~~~";

  // Setup sentence (now NULL terminated)
  bug_info.sentence[0] = strdup("The");
  bug_info.sentence[1] = strdup("most");
  bug_info.sentence[2] = strdup("useless");
  bug_info.sentence[3] = strdup("bug");
  bug_info.sentence[4] = strdup("is");
  bug_info.sentence[5] = strdup("a");

  // This NULL is important.
  // Without this, echo() would keep reading into memory it shouldn't, which caused the segmentation fault.
  bug_info.sentence[6] = NULL;

  printf("The current bug population of Earth is about: %zu\n",
         bug_info.num_bugs_on_earth);
  printf("The current bug population of Mars is about: %zu\n",
         bug_info.num_bugs_on_mars);
  printf("The current bug population of Venus is about: %zu\n",
         bug_info.num_bugs_on_venus);

  printf("The total bug population of the solar system is: %zu\n",
         bug_info.num_bugs_on_mars +
         bug_info.num_bugs_on_venus +
         bug_info.num_bugs_on_earth);

  echo(bug_info.sentence);
  printf("%s\n", bug_info.useless_bug);

  // When changing the adjective, the old "useless" string was never freed.
  // That caused a memory leak. I free the old string first before assigning the new one.
  free(bug_info.sentence[2]);
  bug_info.sentence[2] = strdup("colorful");

  echo(bug_info.sentence);
  printf("%s\n", bug_info.colorful_bug);

  echoohce(bug_info.sentence);

  free(bug_info.sentence[0]);
  free(bug_info.sentence[1]);
  free(bug_info.sentence[2]);
  free(bug_info.sentence[3]);
  free(bug_info.sentence[4]);
  free(bug_info.sentence[5]);

  // After freeing the memory, sentence[2] was still pointing to freed memory.
  // Printing freed memory is undefined behavior.
  // I explicitly set it to NULL so printf prints (null) safely.
  bug_info.sentence[2] = NULL;

  printf("The current bug adjective is: %s\n", bug_info.sentence[2]);

  printf("Bugs didn't cause me to crash!\n\n");

  return EXIT_SUCCESS;
}
