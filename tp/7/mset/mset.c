//  mset.c : partie implantation d'un module mutatif polymorphe pour la
//    spécification MENS du TDA MEns(T) ainsi que pour son extension optionnelle
//    MENSMIN.

#include "mset.h"

#define nullptr NULL

// #define WANT_MSET_EXT 
#define MSET_EXT

typedef struct mset mset ;

typedef struct cmset cmset ;

struct mset {
    cmset *head ;
    size_t card ;
    int(*compar)(const void* , const void*) ;
    cmset *tail ;
} ;


#if 0


struct cmset {
    const void * ref ;
    size_t occ ;
    cmset *next ;
} ;

//  mset_empty : tente d'allouer les ressources nécessaires pour gérer un
//    nouveau multi-ensemble initialement vide. La fonction de comparaison des
//    objets via leurs références est pointée par compar. Renvoie un pointeur
//    nul en cas de dépassement de capacité. Renvoie sinon un pointeur vers le
//    contrôleur associé au multi-ensemble.
mset *mset_empty(int (*compar)(const void *, const void *)){
    mset *ms = malloc (sizeof *ms) ;
    if(ms == nullptr){
         return nullptr ;
    }

    ms->head = nullptr ;
    ms->card = 0 ;
    ms->compar = compar ;

    return ms ;
}

//  mset_dispose : sans effet si *msptr est un pointeur nul. Libère sinon les
//    ressources allouées à la gestion du multi-ensemble associé à *msptr puis
//    affecte un pointeur nul à *msptr.
void mset_dispose(mset **msptr){
     if(*msptr == nullptr){
         return ;
     }
     cmset *p = (*msptr)->head ;
     while(p != nullptr){
        cmset *t = p ;
        p = t->next ;
        free((void *)t->ref) ;
        free(t) ;
     }
     free(*msptr) ;
     *msptr = nullptr ;
}

//  mset_card : renvoie le cardinal du multi-ensemble associé à ms.
size_t mset_card(mset *ms){
    return ms == nullptr || ms->head == nullptr ? 0 : ms->card ;
}

static cmset ** mset_search_ref(mset *ms , const void *ref){
     if(ms->card == 0 || ref == nullptr){
         return nullptr ;
     }
     cmset **pp = &(ms->head) ;
     while(*pp != nullptr){
         if(ms->compar((*pp)->ref , ref) == 0){
             return pp ;
         }
         pp = &(*pp)->next ;
     }
     return nullptr ;
}


//  mset_add : renvoie un pointeur nul si ref est un pointeur nul. Tente sinon
//    d'ajouter ref au multi-ensemble associé à ms. Renvoie un pointeur nul en
//    cas de dépassement de capacité ; renvoie sinon ref.
void *mset_add(mset *ms, const void *ref){
     if(ref == nullptr){
         return nullptr ;
     }
     cmset **pp = mset_search_ref(ms , ref) ;
     if(pp != nullptr){
         (*pp)->occ ++ ;
     }else{
        cmset *p = malloc(sizeof *p) ;
        if(p == nullptr){
            return nullptr ;
        }
        p->ref = ref ;
        p->occ = 1 ;
        p->next = ms->head ;
        ms->head = p ;
     }

     ms->card ++ ;
     return  (void *)ref ;
}

//  mset_is_empty : renvoie true ou false selon que le multi-ensemble associé à
//    ms est vide ou non.
bool mset_is_empty(mset *ms){
    return mset_card(ms) == 0 ;
}


//  mset_pick : renvoie un pointeur nul si le multi-ensemble associé à ms est
//    vide. Renvoie sinon l'une des références appartenant au multi-ensemble.
void *mset_pick(mset *ms){
    return mset_card(ms) == 0 ? nullptr : (void *)ms->head->ref ;
}

//  mset_count : renvoie la multiplicité des objets dont la référence appartient
//    au multi-ensemble associé à ms et qui sont égaux à celui de référence ref
//    au sens de la fonction de comparaison.
size_t mset_count(mset *ms, const void *ref){
     if(mset_is_empty(ms)){
         return 0 ;
     }
     cmset **pp = mset_search_ref(ms , ref) ;
     if(pp != nullptr){
        return (*pp)->occ ;
     }

     return 0 ;
}


//  mset_remove : recherche dans le multi-ensemble associé à ms la référence
//    d'un objet égal à celui de référence ref au sens de la fonction de
//    comparaison. Si la recherche est négative, renvoie un pointeur nul. Retire
//    sinon la référence trouvée du multi-ensemble et renvoie la référence
//    trouvée.
void *mset_remove(mset *ms, const void *ref){
     if(ref == nullptr || mset_is_empty(ms)){
         return nullptr ;
     }
     cmset **pp = mset_search_ref(ms , ref) ;
     if(pp == nullptr){
         return nullptr ;
     }
     const void *r = (*pp)->ref ;
     if((*pp)->occ > 1){
         (*pp)->occ-- ; 
     }else{
        (*pp)->occ -- ;
        cmset *t = *pp ;
        *pp = t->next ;
        free((void*)t->ref) ;
        free(t) ;
     }
     
     ms->card -- ;
     return (void *) r ;
}

//  mset_get : recherche dans le multi-ensemble associé à ms la référence d'un
//    objet égal à celui de référence ref au sens de la fonction de comparaison.
//    Si la recherche est négative, renvoie un pointeur nul. Renvoie sinon la
//    référence trouvée.
void *mset_get(mset *ms, const void *ref){
    if(ref == nullptr || mset_is_empty(ms)){
        return nullptr ;
    }
    cmset **pp = mset_search_ref(ms , ref) ;

    if(pp == nullptr){
        return nullptr ;
    }

    return (void *)(*pp)->ref ;
}

//  mset_remove_all : retire du multi-ensemble associé à ms toutes les
//    références d'objets égaux à celui de référence ref au sens de la fonction
//    de comparaison. Renvoie un pointeur nul si aucune référence de la sorte
//    n'existe. Renvoie sinon l'une des références retirées.
void *mset_remove_all(mset *ms, const void *ref){
     if(ref == nullptr || mset_is_empty(ms)){
         return nullptr ;
     }
     cmset **pp = mset_search_ref(ms , ref) ;
     if(pp == nullptr) {
         return nullptr ;
     }
     const void *r = (*pp)->ref ;
     ms->card -= (*pp)->occ ;
     cmset *t = *pp ;
     *pp = t->next ;

     free((void *)t->ref) ;
     free(t) ;

     return (void *) r ;
}



#if defined MSET_EXT && defined WANT_MSET_EXT

/*
 *  IMPLANTATION DE L'EXTENSION OPTIONNELLE
 */

//  mset_min : renvoie un pointeur nul si le multi-ensemble associé à ms est
//    vide. Recherche sinon dans le multi-ensemble la référence d'un objet
//    minimal au sens de la fonction de comparaison. Renvoie la référence
//    trouvée.
void *mset_min(mset *ms){
     if(mset_is_empty(ms)){
         return nullptr ;
     }
     const void *m = ms->head->ref ;
     cmset *p = ms->head ;
     while(p != nullptr){
         if(ms->compar(m , p->ref) > 0){
              m = p->ref ;
         }
         p = p->next ;
     }

     return (void *) m ;
}

#endif


#else 

typedef struct set set ;

struct set {
    const void *ref ;
    set *next ;
} ;


struct cmset {
    set *back_liste ;
    size_t occ ;
    cmset *next ;
} ;

//  mset_empty : tente d'allouer les ressources nécessaires pour gérer un
//    nouveau multi-ensemble initialement vide. La fonction de comparaison des
//    objets via leurs références est pointée par compar. Renvoie un pointeur
//    nul en cas de dépassement de capacité. Renvoie sinon un pointeur vers le
//    contrôleur associé au multi-ensemble.
mset *mset_empty(int (*compar)(const void *, const void *)){
     mset *ms = malloc(sizeof *ms) ;
     if(ms == nullptr){
         return nullptr ;
     }

     ms->head = nullptr ;
     ms->card = 0 ;
     ms->compar = compar ;

     return ms ;
}

static void mset_dispose_back_liste(set **sptr) {
     if(*sptr == nullptr){
         return ;
     }
     set *p = (*sptr);
     while(p != nullptr){
         set *t = p ;
         p = t->next ;
         free((void *)t->ref) ;
         free(t) ;
     }
     *sptr = nullptr ;
}

//  mset_dispose : sans effet si *msptr est un pointeur nul. Libère sinon les
//    ressources allouées à la gestion du multi-ensemble associé à *msptr puis
//    affecte un pointeur nul à *msptr.
void mset_dispose(mset **msptr){
    if(*msptr == nullptr){
         return ;
    }

    cmset *p = (*msptr)->head ;
    while(p != nullptr){
        cmset *t = p ;
        p = t->next ;
        mset_dispose_back_liste(&(t->back_liste)) ;
        free(t) ;
    }
    free(*msptr) ;
    *msptr = nullptr ;
}

//  mset_card : renvoie le cardinal du multi-ensemble associé à ms.
size_t mset_card(mset *ms){
     return (ms == nullptr || ms->head == nullptr) ? 0 : ms->card ;
}

static cmset **mset_search_ref(mset *ms , const void *ref){
     if(ms == nullptr || ref == nullptr){
         return nullptr ;
     }
     cmset **pp = &(ms->head) ;
     while(*pp != nullptr){
         if(ms->compar((*pp)->back_liste->ref , ref) == 0){
              return pp ;
         }
         pp = &(*pp)->next ;
     }

     return nullptr ;
}

//  mset_add : renvoie un pointeur nul si ref est un pointeur nul. Tente sinon
//    d'ajouter ref au multi-ensemble associé à ms. Renvoie un pointeur nul en
//    cas de dépassement de capacité ; renvoie sinon ref.
void *mset_add(mset *ms, const void *ref){
    if(ref == nullptr || ms == nullptr){
         return nullptr ;
    }
    cmset **pp = mset_search_ref(ms , ref) ;
    set *t = malloc(sizeof *t) ;
    if(t == nullptr){
        return nullptr ;
    }
    t->ref = ref ;
    t->next = nullptr ;

    if(pp != nullptr){
         t->next = (*pp)->back_liste ;
         (*pp)->back_liste = t ;
         (*pp)->occ ++ ;
    }else{
         cmset *p = malloc(sizeof *p) ;
         if(p == nullptr){
             free(t) ; // tres interessent
             return nullptr ;
         }
         p->occ = 1 ;
         p->back_liste = t ;
         p->next = ms->head ;
         ms->head = p ;
    }

    ms->card += 1 ;
    return (void *)ref ;
}


//  mset_is_empty : renvoie true ou false selon que le multi-ensemble associé à
//    ms est vide ou non.
bool mset_is_empty(mset *ms){
     return ms == nullptr || ms->card == 0 ;
}


//  mset_pick : renvoie un pointeur nul si le multi-ensemble associé à ms est
//    vide. Renvoie sinon l'une des références appartenant au multi-ensemble.
void *mset_pick(mset *ms){
     return mset_is_empty(ms) ? nullptr : (void *) ms->head->back_liste->ref ;
}

//  mset_count : renvoie la multiplicité des objets dont la référence appartient
//    au multi-ensemble associé à ms et qui sont égaux à celui de référence ref
//    au sens de la fonction de comparaison.
size_t mset_count(mset *ms, const void *ref){
    if(mset_is_empty(ms) || ref == nullptr){
         return 0 ;
    }
    cmset **pp = mset_search_ref(ms , ref) ;
    if(pp != nullptr){
        return (*pp)->occ ;
    }

    return 0 ;
}

//  mset_remove : recherche dans le multi-ensemble associé à ms la référence
//    d'un objet égal à celui de référence ref au sens de la fonction de
//    comparaison. Si la recherche est négative, renvoie un pointeur nul. Retire
//    sinon la référence trouvée du multi-ensemble et renvoie la référence
//    trouvée.
void *mset_remove(mset *ms, const void *ref){
     if(mset_is_empty(ms) || ref == nullptr){
          return nullptr ;
     }
     cmset **pp = mset_search_ref(ms , ref) ;
     if(pp == nullptr){
         return nullptr ;
     }
     const void *r = (*pp)->back_liste->ref ;
     set *t = (*pp)->back_liste ;
     if(t->next == nullptr){ // ou (*pp)->occ == 1
         (*pp)->back_liste = nullptr ;
         cmset *p = *pp ;
         *pp = p->next ;
         free((void *)t->ref) ;
         free(t) ;
         free(p) ;
     }else{
         (*pp)->back_liste = t->next ;
         (*pp)->occ -- ;  
         free(t) ;
     }

     ms->card -- ;
     return (void *) r ;
    
}

//  mset_get : recherche dans le multi-ensemble associé à ms la référence d'un
//    objet égal à celui de référence ref au sens de la fonction de comparaison.
//    Si la recherche est négative, renvoie un pointeur nul. Renvoie sinon la
//    référence trouvée.
void *mset_get(mset *ms, const void *ref){
     if(mset_is_empty(ms) || ref == nullptr){
         return nullptr ;
     }

     cmset **pp = mset_search_ref(ms , ref) ;
     if(pp == nullptr){
         return nullptr ;
     }

     return (void *) (*pp)->back_liste->ref ;
}


//  mset_remove_all : retire du multi-ensemble associé à ms toutes les
//    références d'objets égaux à celui de référence ref au sens de la fonction
//    de comparaison. Renvoie un pointeur nul si aucune référence de la sorte
//    n'existe. Renvoie sinon l'une des références retirées.
void *mset_remove_all(mset *ms, const void *ref){
     if(mset_is_empty(ms) || ref == nullptr){
         return nullptr ;
     }
     cmset **pp = mset_search_ref(ms , ref) ;
     if(pp == nullptr){
         return nullptr ;
     }
     
     const void *r = (*pp)->back_liste->ref ;
     ms->card -= (*pp)->occ ;
     mset_dispose_back_liste(&(*pp)->back_liste) ;
     cmset *q = *pp ;
     *pp = q->next ;
     free(q) ;
     
     return (void *) r ;

}


//  mset_min : renvoie un pointeur nul si le multi-ensemble associé à ms est
//    vide. Recherche sinon dans le multi-ensemble la référence d'un objet
//    minimal au sens de la fonction de comparaison. Renvoie la référence
//    trouvée.
void *mset_min(mset *ms){
    if(mset_is_empty(ms)){
         return nullptr ;
    }
    const void *rm = ms->head->back_liste->ref ;
    cmset *p = ms->head->next ;
    while(p != nullptr){
         if(ms->compar(rm , p->back_liste->ref) > 0){
              rm = p->back_liste->ref ;
         }
         p = p->next ;
    }

    return (void *) rm;
}

#endif 
