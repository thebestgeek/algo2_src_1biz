//  set.c : partie implantation d'un module mutatif polymorphe pour la
//    spécification ENS du TDA Ens(T) ainsi que pour son extension optionnelle
//    ENSMIN.

#include "set.h"

#define SET__CARD_MAX 100

#define nullptr NULL


//  struct set, set : type et nom de type d'un contrôleur regroupant les
//    informations nécessaires pour gérer un ensemble de références d'objets
//    quelconques.
typedef struct set set;

struct set {
    int(*compar)(const void* , const void*) ;
    size_t card ;
    const void *aref[SET__CARD_MAX] ;
} ;

/*
 *  IMPLANTATION DU STANDARD
 */

//  set_empty : tente d'allouer les ressources nécessaires pour gérer un nouvel
//    ensemble initialement vide. La fonction de comparaison des objets via
//    leurs références est pointée par compar. Renvoie un pointeur nul en cas de
//    dépassement de capacité. Renvoie sinon un pointeur vers le contrôleur
//    associé à l'ensemble.
set *set_empty(int (*compar)(const void *, const void *)){
    set *s = malloc(sizeof *s) ;
    if(s == nullptr){
        return nullptr ;
    }

    s->card = 0 ;
    s->compar = compar ;

    return s ;
}

//  set_dispose : sans effet si *sptr est un pointeur nul. Libère sinon les
//    ressources allouées à la gestion de l'ensemble associé à *sptr puis
//    affecte un pointeur nul à *sptr.
void set_dispose(set **sptr){
    if(*sptr == nullptr){
        return ;
    }
    free(*sptr) ;
    *sptr = nullptr ;
}

static const void **set_search_ref(set *s , const void *ref){
    for(const void **pp = (const void **)s->aref ; pp < (const void **)s->aref + s->card  ; ++pp){
        if(s->compar(*pp , ref) == 0){
            return pp ;
        }
    }

    return nullptr ;
}

//  set_add : renvoie un pointeur nul si ref est un pointeur nul. Recherche
//    sinon dans l'ensemble associé à s la référence d'un objet égal à celui de
//    référence ref au sens de la fonction de comparaison. Si la recherche est
//    positive, renvoie la référence trouvée. Tente sinon d'ajouter ref à
//    l'ensemble ; renvoie un pointeur nul en cas de dépassement de capacité ;
//    renvoie sinon ref.
void *set_add(set *s, const void *ref){
    if(ref == nullptr){
        return nullptr ;
    }
    const void **pp = set_search_ref(s , ref) ;
    if(pp != nullptr){
        return (void*) *pp ;
    }

    if(s->card == SET__CARD_MAX){ // Important toujours verifier
        return nullptr ;
    }
    
    s->aref[s->card] = ref ; // tres important l'ordre
    s->card += 1 ;   // 2eme always

    return (void *) ref ;
}

//  set_remove : recherche dans l'ensemble associé à s la référence d'un objet
//    égal à celui de référence ref au sens de la fonction de comparaison. Si la
//    recherche est négative, renvoie un pointeur nul. Retire sinon la référence
//    trouvée de l'ensemble et renvoie la référence trouvée.
void *set_remove(set *s, const void *ref){
     if(ref == nullptr){
         return nullptr ;
     }
     const void **pp = set_search_ref(s , ref) ;
     if(pp == nullptr){
        return nullptr ;
     }
     
     const void *r = *pp ;
     *pp = s->aref[s->card - 1] ;
     s->card -=1 ;

     return (void *) r ;
}

//  set_pick : renvoie un pointeur nul si l'ensemble associé à s est vide.
//    Renvoie sinon l'une des références appartenant à l'ensemble.
void *set_pick(set *s){
    return (s == nullptr || s->card == 0) ? nullptr : (void *)s->aref[s->card - 1] ;
}

//  set_get : recherche dans l'ensemble associé à s la référence d'un objet égal
//    à celui de référence ref au sens de la fonction de comparaison. Si la
//    recherche est négative, renvoie un pointeur nul. Renvoie sinon la
//    référence trouvée.
void *set_get(set *s, const void *ref){
     if(s == nullptr || s->card == 0 || ref == nullptr){
        return nullptr ;
     }
     const void **pp = set_search_ref(s , ref) ;
     if(pp == nullptr){
         return nullptr ;
     }

     return (void *) *pp ;
}

//  set_is_empty : renvoie true ou false selon que l'ensemble associé à s est
//    vide ou non.
bool set_is_empty(set *s){
    return s == nullptr || s->card == 0 ;
}

//  set_card : renvoie le cardinal de l'ensemble associé à s.
size_t set_card(set *s){
    return s == nullptr ? 0 : s->card ;
}

#if defined SET_EXT && defined WANT_SET_EXT

/*
 *  IMPLANTATION DE L'EXTENSION OPTIONNELLE
 */

//  set_min : renvoie un pointeur nul si l'ensemble associé à s est vide.
//    Recherche sinon dans l'ensemble la référence d'un objet minimal au sens de
//    la fonction de comparaison. Renvoie la référence trouvée.
void *set_min(set *s){
    if(set_is_empty(s)){
        return nullptr ;
    }
    const void *m = s->aref[0] ;
    for(const void **pp = (const void **)s->aref + 1 ; pp < (const void**)s->aref + s->card ; ++pp){
        if(s->compar(m , *pp) > 0){
            m = *pp ;
        }
    }

    return (void *) m ;
}

#endif
