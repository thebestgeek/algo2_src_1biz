#include "string_rec.h"

#define nullptr NULL

char *str_chr(const char *s, int c){
     if(*s == (char)c){
        return (char *)s ;
     }
     if(*s == '\0'){
        return nullptr ;
     }

     return str_chr(s + 1 , c) ;
}

char *str_pbrk(const char *s1, const char *s2){
     if(*s1 == '\0'){
        return nullptr ;
     }
     if(str_chr(s2 , *s1) != nullptr){
        return (char *) s1 ;
     }
     return str_pbrk(s1 + 1 , s2) ;
}
//str_rchr_aux
static char *str_rchr_aux(const char *s, int c , char **last_occ){
    if(*s == (char)c){
        *last_occ = (char *)s ;
    }
    if(*s == '\0'){
        return *last_occ ;
    }
    return str_rchr_aux(s+1 , c , last_occ) ;
}

char *str_rchr(const char *s , int c){
     char *res = nullptr ; // tres important passer l'adresse d'un pointeur nul pas le pointeur nul en question
     return str_rchr_aux(s , c , &res) ;
}

//
static size_t str_spn_aux(const char *s1, const char *s2 , size_t n){
    if(*s1 == '\0' || str_chr(s2 , *s1) == nullptr){
        return n ;
    }
    return str_spn_aux(s1 + 1 , s2 , n+1) ;
}

size_t str_spn(const char *s1, const char *s2){
    return str_spn_aux(s1 , s2 , 0) ;
}