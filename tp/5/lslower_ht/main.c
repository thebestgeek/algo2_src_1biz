#include <stdio.h>
#include <stdlib.h>
#include "lslower.h"
#include "lslower_ext.h"

//  stop : affiche sur la sortie standard une invite de commande. Lit ensuite
//    des caractères sur l'entrée standard jusqu'à détecter la fin de l'entrée
//    ou obtenir 'q', 'Q' ou '\n'. Renvoie zéro si '\n' est obtenu. Provoque
//    sinon la terminaison normale du programme en signifiant à l’environnement
//    d’exécution un succès.
int stop();

#define ON_ERROR_GOTO(expr, cause, label)                                      \
  if ((expr) != 0) {                                                           \
    fprintf(stderr, "*** Error line: %d test: %s cause: %s\n",                 \
      __LINE__, #expr, cause);                                                 \
    goto label;                                                                \
  }

#define NMEMB 12
#define NMEMB_R NMEMB/3

int main() {
  fputs(
      "--- Tests on lslower module\n"
      "--- Type ctrl-d or enter 'q' or 'Q' to exit\n\n", stdout);
  srand(0);
  do {
    lslower *s = lslower_empty() ;
    lslower *s2 = lslower_empty() ;
    lslower *sl = lslower_empty() ;
    lslower *sq = lslower_empty() ;
    lslower *sg = lslower_empty() ;
  

    ON_ERROR_GOTO(s == nullptr , "Heap overflow " , dispose) ;
    ON_ERROR_GOTO(s2 == nullptr , "Heap overflow " , dispose) ;
    ON_ERROR_GOTO(sl == nullptr , "Heap overflow " , dispose) ;
    ON_ERROR_GOTO(sq == nullptr , "Heap overflow " , dispose) ;
    ON_ERROR_GOTO(sg == nullptr , "Heap overflow " , dispose) ;

    for (int k = 0; k < NMEMB; ++k) {
      slower x;
      slower_rand(&x);
      if (k != 0) {
        fputc(' ', stdout);
      }
      slower_fput(&x, stdout);
      ON_ERROR_GOTO(lslower_insert_head(s, &x) != 0, "Heap overflow", dispose);
      // ON_ERROR_GOTO(lslower_insert_tail(s, &x) != 0, "Heap overflow", dispose);
    }
    fputc('\n', stdout);
    fputs("s : " , stdout) ;
    lslower_fput(s, stdout);
    // {
    //   slower x;
    //   ON_ERROR_GOTO(lslower_head_value(s, &x) != 0, "Internal error", dispose);
    //   slower_fput(&x, stdout);
    //   fputc('\n', stdout);
    // }
    // while (lslower_move_head_head(s, s2) == 0) {
    //       lslower_fput(s, stdout);
    //       lslower_fput(s2, stdout);
    // }

    // while (lslower_move_head_tail(s, s2) == 0) {
    //       lslower_fput(s, stdout);
    //       lslower_fput(s2, stdout);
    // }

    //
     //REDUIRE S ET LE METTRE DANS S2
    // for (int k = 0; k < NMEMB_R; ++k) {
    //    ON_ERROR_GOTO(lslower_move_head_head(s, s2) != 0, "Heap overflow", dispose);
    // }
    // //
    // fputs("reste de s : " , stdout) ;
    // lslower_fput(s , stdout) ;
    // fputs("s2 : " , stdout) ;
    // lslower_fput(s2 , stdout) ;

    //
     
    // ON_ERROR_GOTO(lslower_move_all_tail(s2, s) != 0, "Heap overflow", dispose);
    // //
    
    // fputs("s final : ", stdout) ;
    // lslower_fput(s , stdout) ;

    // //
    lslower_partition_pivot_tail(s , sl , sq , sg) ;


    fputs("sl : ", stdout) ;
    lslower_fput(sl , stdout) ;
    fputs("sq : ", stdout) ;
    lslower_fput(sq , stdout) ;
    fputs("sg : ", stdout) ;
    lslower_fput(sg , stdout) ;
    fputs("s apres partition_pivot : " , stdout) ;
    lslower_fput(s , stdout) ;

    fputc('\n' , stdout) ;

    //
    // for (int k = 0; k < NMEMB; ++k) {
    //   slower x;
    //   slower_rand(&x);
    //   if (k != 0) {
    //     fputc(' ', stdout);
    //   }
    //   slower_fput(&x, stdout);
    //   ON_ERROR_GOTO(lslower_insert_head(s, &x) != 0, "Heap overflow", dispose);
    //   // ON_ERROR_GOTO(lslower_insert_tail(s, &x) != 0, "Heap overflow", dispose);
    // }


    fputc('\n', stdout);
    // fputs("s : " , stdout) ;
    // lslower_fput(s, stdout);

    // lslower_quicksort_stable(s) ;

    // fputs("s bien ranger : " , stdout) ;
    // lslower_fput(s , stdout) ;
    // fputc('\n', stdout) ;

    dispose :
       lslower_dispose(&s) ;
       lslower_dispose(&s2) ;
       lslower_dispose(&sl) ;
       lslower_dispose(&sq) ;
       lslower_dispose(&sg) ;

  } while (!stop());
}

#define PROMPT "> "

int stop() {
  fputs(PROMPT, stdout);
  while (1) {
    int c = getchar();
    if (c == EOF || c == 'q' || c == 'Q') {
      fputc('\n', stdout);
      exit(EXIT_SUCCESS);
    }
    if (c == '\n') {
      return 0;
    }
  }
}
