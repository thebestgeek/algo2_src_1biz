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

//  lslower_empty : tente d'allouer les ressources nécessaires pour gérer une
//    nouvelle liste initialement vide. Renvoie un pointeur nul en cas de
//    dépassement de capacité. Renvoie sinon un pointeur vers le contrôleur
//    associé à la liste.
lslower *lslower_empty(){
     lslower *s = malloc(sizeof *s) ;
     if(s == nullptr){
        return nullptr ;
     }

     s->head = nullptr ;
     s->tail = nullptr ;

     return s ;
}

//  lslower_is_empty : renvoie true ou false selon que la liste associée à s est
//    vide ou non.
bool lslower_is_empty(const lslower *s){
    return s->head == nullptr ;
}

//  lslower_length : renvoie le longueur de la liste associée à s.
size_t lslower_length(const lslower *s){
      if(lslower_is_empty(s)){
          return 0 ;
      }
      size_t k = 0 ;
      clslower *p = s->head ;
      while(p != nullptr){
          k++ ;
          p = p->next ;
      }

      return k ;
}

//  lslower_dispose : sans effet si *sptr est un pointeur nul. Libère sinon les
//    ressources allouées à la gestion de la liste associée à *sptr puis affecte
//    un pointeur nul à *sptr.
void lslower_dispose(lslower **sptr){
    if(*sptr == nullptr){
        return ;
    }
    clslower *p = (*sptr)->head ;
    while(p != nullptr){
        clslower *t = p ;
        p = t->next ;
        free(t) ;
    }
    free(*sptr) ;
    *sptr = nullptr ;
}

//  lslower_fput : tente d'écrire sur le flot contrôlé par l'objet pointé par
//    stream les valeurs de type « slower » mémorisées dans les cellules de la
//    liste associée à s. Le délimiteur gauche de la liste des valeurs produites
//    est vide, son séparateur, l'espace, son délimiteur droit, la fin de ligne.
//    Renvoie zéro en cas de succès, EOF en cas d'échec.
int lslower_fput(const lslower *s, FILE *stream){
    if(lslower_is_empty(s)) {
        return 0 ;
    }
    clslower *p = s->head ;
    while(p != nullptr){
       if(slower_fput(&(p->value) , stream) == EOF){
           return EOF ;
       }

       if(p->next != nullptr){
          if(fputs(" " , stream) == EOF){
             return EOF ;
          }
       }
       p = p->next ;
    }
    if(fputc('\n' , stream) == EOF){
        return EOF ;
    }

    return 0 ;
}

//  lslower_insert_head, lslower_insert_tail : tente d'allouer une cellule
//    contenant une copie de *ptr. Renvoie une valeur non nulle en cas de
//    dépassement de capacité. Insère sinon la cellule allouée en tête (head),
//    en queue (tail) de la liste et renvoie zéro.
int lslower_insert_head(lslower *s, const slower *ptr){
     if(ptr == nullptr){
        return -1 ;
     }
     clslower *p = malloc(sizeof *p) ;
     if(p == nullptr){
        return -1;
     }
     p->value = *ptr ;
     if(lslower_is_empty(s)){
        p->next = s->head  ;
        s->head = p ;
        s->tail = p ;
        
        return 0 ;
     }
     p->next = s->head ;
     s->head = p ;

     return 0 ;
}

int lslower_insert_tail(lslower *s, const slower *ptr){
    if(ptr == nullptr){
        return -1 ;
    }
    clslower *p = malloc(sizeof *p) ;
     if(p == nullptr){
        return -1;
     }
     p->value = *ptr ;
     p->next = nullptr ;
     if(lslower_is_empty(s)){
        // A coder
        s->head = p ;
        s->tail = p ;

        return 0 ;
     }
     s->tail->next = p ;
     s->tail = p ;

     return 0 ;
}

//  lslower_head_value, lslower_tail_value : renvoie une valeur non nulle si la
//    liste associée à s est vide. Affecte sinon à *ptr la valeur de type
//    « slower » mémorisée dans la cellule de tête (head), de queue (tail) de la
//    liste et renvoie zéro.
int lslower_head_value(const lslower *s, slower *ptr){
   if(lslower_is_empty(s)){
      return -1 ;
   }
   
   *ptr = s->head->value ;

   return 0 ;
}

int lslower_tail_value(const lslower *s, slower *ptr){
  if(lslower_is_empty(s)){
      return -1 ;
   }
   
   *ptr = s->tail->value ;

   return 0 ;
}

//  lslower_move_head_head, lslower_move_head_tail : renvoie une valeur non
//    nulle si la liste associée à src est vide. Déplace sinon la cellule de
//    tête de la liste associée à src en tête (head_head), en queue (head_tail)
//    de la liste associée à dest et renvoie zéro.
int lslower_move_head_head(lslower *src, lslower *dest){
    if(lslower_is_empty(src)){
       return -1 ;
    }

    clslower *p = src->head ;
    src->head = p->next ; 
    //Cas ou src contient qu'une seule cellule
    if(p->next == nullptr){  // tres important ces 
        src->tail = nullptr ; // deux lignes
    }
    p->next = dest->head ;
    dest->head = p ;
    if(p->next == nullptr){
        dest->tail = p ;
    }
   
    return 0 ;

}

int lslower_move_head_tail(lslower *src, lslower *dest){
    if(lslower_is_empty(src)){
        return -1 ;
    }
    clslower *p = src->head ;
    src->head = p->next ;

    if(src->head == nullptr){ // tres important
        src->tail = nullptr ; // ces deux lignes
    }

    p->next= nullptr ;

    if(lslower_is_empty(dest)) {
        dest->head = p ;
        dest->tail = p ;

        return 0 ;
    }
    dest->tail->next = p ;
    dest->tail = p ;
    

    return 0 ;
}


//  lslower_move_all_head, lslower_move_all_tail : renvoie une valeur non nulle
//    si src et dest désignent le même objet (autrement dit si « src == dest »).
//    Déplace sinon en tête (all_head), en queue (all_tail) de la liste associée
//    à dest la suite des cellules de la liste associée à src et renvoie zéro (à
//    la terminaison, la liste associée à src est vide et la liste associée à
//    dest est la concaténation des listes originelles associées à src et dest).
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
        dest->tail = src->tail ;
        src->tail = nullptr ;
    }else{
        clslower *p = dest->head ;
        dest->head = src->head ;
        src->head = nullptr ;
        src->tail->next = p ;
        src->tail = nullptr ;
    }

    return 0 ;
}


int lslower_move_all_tail(lslower *src, lslower *dest){
    if(src == dest){
        return -1 ;
    }
    if(lslower_is_empty(src)){
        return 0 ;
    }

    if(lslower_is_empty(dest)){
        dest->head = src->head ;
        src->head = nullptr ;
        dest->tail = src->tail ;
        src->tail = nullptr ;  
    }else{
        dest->tail->next = src->head ;
        src->head = nullptr ;
        dest->tail = src->tail ;
        src->tail = nullptr ;
    }


    return 0 ;
}