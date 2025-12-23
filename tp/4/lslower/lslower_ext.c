#include "lslower_ext.h"
#include "lslower.h"

typedef struct clslower clslower;

struct clslower {
  slower value;
  clslower *next;
};

struct lslower {
  clslower *head;
};


//  lslower_move_all_head : renvoie une valeur non nulle si src et dest
//    désignent le même objet (autrement dit si « src == dest ») ou en cas de
//    dépassement de capacité. Déplace sinon en tête de la liste associée à dest
//    la suite des cellules de la liste associée à src et renvoie zéro (à la
//    terminaison, la liste associée à src est vide et la liste associée à dest
//    est la concaténation des listes originelles associées à src et dest).
int lslower_move_all_head(lslower *src, lslower *dest){
    if(src == dest){
        return -1 ;
    }
    if(lslower_is_empty(src)){
        return 0 ;
    }
    if(lslower_is_empty(dest)){
        dest->head = src->head ;
        src->head = nullptr ;
        return 0 ;
    }

    clslower *q = src->head ;
    while(q->next != nullptr){
       q = q->next ;
    }
    q->next = dest->head ; // tres interessent.
    dest->head = src->head ;
    src->head = nullptr ;
    
    return 0 ;  
}

//  lslower_partition_pivot : sans effet si la liste associée à s est vide.
//    Déplace sinon respectivement dans les listes associées à slth, seq et
//    sgth, les cellules de la liste associée à s dont les valeurs du type
//    « slower » sont strictement inférieures, égales et strictement supérieures
//    à la valeur de type « slower » de la cellule originellement en tête de la
//    liste associée à s (à la terminaison, la liste associée à s est vide).
void lslower_partition_pivot(lslower *s,
    lslower *slth, lslower *seq, lslower *sgth){
        if(lslower_is_empty(s) || s->head == nullptr){
            return ;
        }

        slower pivot = s->head->value ;

        lslower_move_head_head(s , seq) ; // tres interessent deplacer le pivot en 1er et commencer la comparaison a partir de la cellule suivante.

        while(!lslower_is_empty(s)){
            slower val_current = s->head->value ;
            int k = slower_compar(&val_current , &pivot) ;

            if(k < 0){
                lslower_move_head_head(s , slth) ;
            }else if(k > 0){
                lslower_move_head_head(s , sgth) ;
            }else{
                lslower_move_head_head(s , seq) ;
            }
        }  
}

//  lslower_quicksort : tente de recomposer la liste associée à s selon la
//    méthode du tri rapide. Renvoie zéro en cas de succès, une valeur non nulle
//    en cas d'échec.
int lslower_quicksort(lslower *s){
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

    lslower_partition_pivot(s , sl , sq , sg) ;

    lslower_quicksort(sl) ;
    lslower_quicksort(sg) ;

    lslower_move_all_head(sg , s) ;
    lslower_move_all_head(sq , s) ;
    lslower_move_all_head(sl , s) ;
    
    // tres important il faut toujours disposer
    lslower_dispose(&sl) ; 
    lslower_dispose(&sq) ;
    lslower_dispose(&sg) ;


    return 0 ;
}
