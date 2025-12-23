#include "lslower.h"

typedef struct clslower clslower;

struct clslower {
  slower value;
  clslower *next;
};

struct lslower {
  clslower *head;
};

lslower *lslower_empty() {
  lslower *s = malloc(sizeof *s);
  if (s == nullptr) {
    return nullptr ;
  }
  s->head = nullptr ;
  return s;
}

bool lslower_is_empty(const lslower *s) {
  return s->head == nullptr ;
}

//  lslower_head_value : renvoie une valeur non nulle si la liste associée à s
//    est vide. Affecte sinon à *ptr la valeur de type « slower » mémorisée
//    dans la cellule de tête de la liste et renvoie zéro.
int lslower_head_value(const lslower *s, slower *ptr){
   if(lslower_is_empty(s)){
      return -1 ;
   }
   *ptr = s->head->value ;

   return 0 ;
}

//  lslower_insert_head : tente d'allouer une cellule contenant une copie de
//    *ptr. Renvoie une valeur non nulle en cas de dépassement de capacité.
//    Insère sinon la cellule allouée en tête de la liste et renvoie zéro.
int lslower_insert_head(lslower *s, const slower *ptr){
   clslower *p = malloc(sizeof *p) ;
   if(p == nullptr){
     return -1 ;
   }
   p->value = *ptr ;
   p->next = s->head ;
   s->head = p ;

   return 0 ;
}

//  lslower_move_head_head : renvoie une valeur non nulle si la liste associée à
//    src est vide. Déplace sinon la cellule de tête de la liste associée à src
//    vers la tête de la liste associée à dest et renvoie zéro.
int lslower_move_head_head(lslower *src, lslower *dest){
   if(lslower_is_empty(src)){
      return -1 ;
   }
  clslower *p = src->head ;
  src->head = p->next ;
  p->next = dest->head ;
  dest->head = p ;

  return 0 ;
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
#if 0
int lslower_fput(const lslower *s, FILE *stream){
    int is_first = 1 ; // vrai
    clslower *p = s->head ;
    while(p != nullptr){
       if(is_first == 1){ // si vrai j'ecris la 1er val1 sinon  " " + val2 .. valn + '\n'
           if(slower_fput(&p->value , stream) == EOF ){
                return -1 ;
           }
       }else{
           if(fputs(" " , stream) == EOF){
              return -1 ;
           }
           if(slower_fput(&p->value , stream) == EOF ){
                return -1 ;
           }
       }
       is_first = 0 ;
       p = p->next ;
    }

    if(fputc('\n' , stream) == EOF){
        return -1 ;
    }

    return 0 ;
}
#else 

int lslower_fput(const lslower *s, FILE *stream){
    clslower *p = s->head ;
    
    // Si la liste est vide, on saute directement à la fin (le \n)
    while(p != NULL){
        
        // 1. On affiche la valeur (Toujours)
        if(slower_fput(&p->value , stream) == EOF ){
             return EOF;
        }

        // 2. LE LOOKAHEAD : Est-ce qu'il y a quelqu'un après moi ?
        if (p->next != NULL) {
            // Oui -> J'affiche le séparateur
            if(fputs(" " , stream) == EOF){
               return EOF;
            }
        }
        // Sinon (c'est le dernier), on ne fait rien (pas d'espace à la fin)

        p = p->next ;
    }

    // 3. Fin de ligne (Hors de la boucle pour gérer la liste vide)
    if(fputc('\n' , stream) == EOF){
        return EOF;
    }

    return 0 ;
}

#endif

