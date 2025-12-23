#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#include "stack.h"

// #define UCHAR_MAX 100

#if 0
int main() {
  stack *s = stack_empty() ;
  stack *s2 = stack_empty() ;
  if(s == nullptr){
      goto dispose ;
  }
  if(s2 == nullptr){
      goto dispose ;
  }
  
  unsigned char tab_val [UCHAR_MAX + 1] ;
  int r = EXIT_SUCCESS;
  long int n = 0;
  int c;
  while ((c = getchar()) != EOF) {   
    ++n;
    printf("%ld\t", n);
    while (c != EOF && c != '\n') {
      // putchar(c);
      // c = getchar();
      unsigned char val = (unsigned char ) c ;
      tab_val[val] = val ;
      stack_push(s , &tab_val[val]) ;
      c = getchar() ;
    }
    while(!stack_is_empty(s)){
       if(putchar(*(unsigned char *)stack_pop(s)) == EOF){
           return EOF ;
       }
    }
    putchar('\n');
  }

  dispose :
     stack_dispose(&s) ;
     stack_dispose(&s2) ;

  if (!feof(stdin)) {
    r = EXIT_FAILURE;
  }
  return r;
}

#else

int main() {
  stack *s = stack_empty() ;
  stack *s2 = stack_empty() ;
  if(s == nullptr){
      goto dispose ;
  }
  if(s2 == nullptr){
      goto dispose ;
  }
  
  unsigned char tab_val [UCHAR_MAX + 1] ;
  int r = EXIT_SUCCESS;
  long int n = 0;
  int c;
  while ((c = getchar()) != EOF) {
    ++n;
    printf("%ld\t", n);
    while (c != EOF && c != '\n') {
      // putchar(c);
      // c = getchar();
      if(c == '#'){
          stack_pop(s) ;
      }else if(c == '@'){
             while(!stack_is_empty(s)){
                  stack_pop(s) ;
             }
      }else{
           unsigned char val = (unsigned char ) c ;
           tab_val[val] = val ;
           stack_push(s , &tab_val[val]) ;
      }
      c = getchar() ;
    }
    while(!stack_is_empty(s)){
         stack_push(s2 , stack_pop(s)) ;
    }
    while(!stack_is_empty(s2)){
       if(putchar(*(unsigned char*)stack_pop(s2)) == EOF){
           return EOF ;
       }
    }
    putchar('\n');
  }
  dispose :
     stack_dispose(&s) ;
     stack_dispose(&s2) ;

  if (!feof(stdin)) {
    r = EXIT_FAILURE;
  }
  return r;
}

#endif