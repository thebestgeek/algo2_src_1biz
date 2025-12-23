#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "nat.h"
#include "natio.h"
#include "natop.h"

#define TEST_N(opr, x, y)                                                      \
  {                                                                            \
    printf("%s(", #opr);                                                       \
    output(stdout, x);                                                         \
    printf(", ");                                                              \
    output(stdout, y);                                                         \
    printf(") = ");                                                            \
    output(stdout, opr(x, y));                                                 \
    printf("\n");                                                              \
  }

#define TEST_BOOL(opr, x, y)                                                   \
  {                                                                            \
    printf("%s(", #opr);                                                       \
    output(stdout, x);                                                         \
    printf(", ");                                                              \
    output(stdout, y);                                                         \
    printf(") = %s\n" , opr(x , y) ? "true" : "false");                        \
    printf("\n");                                                              \
  }


int main() {
  nat x;
  nat y;
  while (input(stdin, &x) != EOF && input(stdin, &y) != EOF) {
    // TEST_N(sum, x, y);
    // TEST_N(dist, x ,y) ;
    // TEST_N(min, x , y) ;
    // TEST_N(max, x ,y) ;
    TEST_N(quot, x , y) ;
    TEST_N(rem, x , y) ;
    // TEST_BOOL(is_eq , x ,y) ;
    // TEST_BOOL(is_neq, x ,y) ;
    // TEST_BOOL(is_leq, x ,y) ;
    // TEST_BOOL(is_lth, x ,y) ;
    // TEST_BOOL(is_geq, x , y) ;
    // TEST_BOOL(is_gth, x ,y) ;
  }

  if (!feof(stdin) || ferror(stdout)) {
    fprintf(stderr, "An error occurred on standard input or output\n");
    return EXIT_FAILURE;
  }
  return EXIT_SUCCESS;
}
