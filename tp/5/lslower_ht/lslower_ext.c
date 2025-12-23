#include "lslower_ext.h"

#include "lslower.h"

typedef struct clslower clslower;

struct clslower {
  slower value;
  clslower *next;
};

struct lslower {
  clslower *head;
  clslower *tail;
};


//  lslower_partition_pivot_tail : sans effet si la liste associée à s est vide.
//    Déplace sinon respectivement en queue des listes associées à slth, seq et
//    sgth, les cellules de la liste associée à s dont les valeurs du type
//    « slower » sont strictement inférieures, égales et strictement supérieures
//    à la valeur de type « slower » de la cellule originellement en tête de la
//    liste associée à s (à la terminaison, la liste associée à s est vide).
void lslower_partition_pivot_tail(lslower *s,
    lslower *slth, lslower *seq, lslower *sgth){
        if(lslower_is_empty(s)){
             return ;
        }

        slower pivot = s->head->value ;

        lslower_move_head_tail(s , seq) ;

        while(!lslower_is_empty(s)){
            int k = slower_compar(&(s->head->value) , &pivot) ;
            if(k < 0) {
                lslower_move_head_tail(s , slth) ;
            }else if(k > 0){
                lslower_move_head_tail(s , sgth) ;
            }else{
                lslower_move_head_tail(s , seq) ;
            }
        }
        
}


//  lslower_quicksort_stable : tente de recomposer de manière stable la liste
//    associée à s selon la méthode du tri rapide. Renvoie zéro en cas de
//    succès, une valeur non nulle en cas d'échec.
int lslower_quicksort_stable(lslower *s){
    if(lslower_is_empty(s)){
        return 0 ;
    }

    lslower *sl = lslower_empty() ;
    lslower *sq = lslower_empty() ;
    lslower *sg = lslower_empty() ;

    if(sl == nullptr || sq == nullptr || sg == nullptr){
         lslower_dispose(&sl) ;
         lslower_dispose(&sq) ;
         lslower_dispose(&sg) ;
         return -1 ;
    }

    lslower_partition_pivot_tail(s , sl , sq , sg) ;

    lslower_quicksort_stable(sl) ;
    lslower_quicksort_stable(sg) ;

    lslower_move_all_tail(sl , s) ;
    lslower_move_all_tail(sq , s) ;
    lslower_move_all_tail(sg , s) ;

    lslower_dispose(&sl) ;
    lslower_dispose(&sq) ;
    lslower_dispose(&sg) ;

    return 0 ;
}