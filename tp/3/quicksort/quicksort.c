#include "quicksort.h"

#include <string.h>

#define nullptr NULL

#if 1
static void mem_swap(void *s1 , void *s2 , size_t size){
    if(s1 == s2){
        return ;
    }
    char *a = (char*) s1 ;
    char *b = (char*) s2 ;
    char tmp ;

    for(size_t k = 0 ; k < size ; k++){
        tmp = a[k] ;
        a[k] = b[k] ;
        b[k] = tmp ;
    }

}
#else

static void mem_swap(void *s1 , void *s2 , size_t size){
    if(s1 == s2){
        return ;
    }
    char *a = (char*) s1 ;
    char *b = (char*) s2 ;
    char *tmp = malloc(size + 1) ;
    if(tmp == nullptr){
        return nullptr ;  
    }

    for(size_t k = 0 ; k < size ; k++){
        tmp[k] = a[k] ;
        a[k] = b[k] ;
        b[k] = tmp[k] ;
    }
    free(&(void *)tmp)
}

#endif

//  partition_pivot : partitionne un tableau autour d'un pivot selon une
//    fonction de comparaison. Même sémantique des paramètres que pour la
//    fonction qsort déclarée dans l'en-tête <stdlib.h>. Le pivot est un
//    composant du tableau mais son choix n'est pas précisé dans cette
//    spécification. Renvoie un pointeur nul si le valeur de nmemb est nulle,
//    l'adresse finale du pivot sinon.
void *partition_pivot(void *base, size_t nmemb, size_t size,
    int (*compar)(const void *, const void *)){

    if(nmemb == 0){
        return nullptr ;
    }

    char *pivot = (char *) base + size * (nmemb - 1) ; 
    char *b = (char *)base ;
    if(nmemb < 2){
        return (void *)pivot ;
    }
    size_t j = 0 ; // Tres important
    for(size_t i = 0 ; i < nmemb-1 ; i++){
        int k = compar(b + i * size , pivot) ;
        if(k <= 0){
            if(i != j){ // Interessent
                 mem_swap(b + i * size , b + j * size , size) ;
            }
             
             j++ ; 
      }
    }
    mem_swap(b + j *size , pivot , size) ;

    return (void *) (b + j * size) ;
}


//  quicksort : même spécification que la fonction qsort déclarée dans l'en-tête
//    <stdlib.h> de la bibliothèque standard.
void quicksort(void *base, size_t nmemb, size_t size,
    int (*compar)(const void *, const void *)){
    
    if(nmemb == 0 || nmemb < 2){
        return ;
    }

    char *pivot = partition_pivot(base , nmemb , size , compar); //

    size_t nmemb_left = (size_t) (pivot - (char *)base ) / size ; 

    size_t nmemb_right = nmemb - (nmemb_left + 1) ;

    quicksort(base , nmemb_left , size , compar) ;
    
    quicksort(pivot + size , nmemb_right , size , compar) ;
      
}