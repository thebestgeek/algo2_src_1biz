#include "natop.h"

nat sum(nat x, nat y) {
  if (is_undef(x) || is_undef(y)) {
    return undef();
  }
  if (is_infty(x)) {
    return infty();
  }
  if (is_zero(x) || is_infty(y)) {
    return y;
  }
  return sum(pred(x), succ(y));
}
//  dist : si l'un des deux arguments représente une valeur non définie, renvoie
//    un objet représentant une valeur non définie. Sinon, si l'un des deux
//    arguments représente l'infini, renvoie un objet représentant l'infini.
//    Sinon, renvoie un objet représentant la distance des entiers naturels
//    associés aux deux arguments.
nat dist(nat x, nat y){
  if(is_undef(x) || is_undef(y)){
    return undef() ;
  }
  if(is_infty(x) || is_infty(y)){
    return infty() ;
  }
  if(is_zero(x)){
    return y ;
  }
  if(is_zero(y)){
    return x ;
  }
  return dist(pred(x) , pred(y)) ;
}

//  min : si l'un des deux arguments représente une valeur non définie, renvoie
//    un objet représentant une valeur non définie. Sinon, si l'un des deux
//    arguments représente l'infini, renvoie l'autre. Sinon, renvoie un objet
//    représentant le minimum des entiers naturels associés aux deux arguments.
nat min(nat x, nat y){
  if(is_undef(x) || is_undef(y)){
    return undef() ;
  }
  if(is_infty(x)){
    return y ;
  }
  if(is_infty(y)){
    return x ;
  }
  if(is_zero(x)){
    return x ;
  }
  if(is_zero(y)){
    return y ;
  }
  return succ(min(pred(x) , pred(y))) ;
}

//  max : si l'un des deux arguments représente une valeur non définie, renvoie
//    un objet représentant une valeur non définie. Sinon, si l'un des deux
//    arguments représente l'infini, renvoie un objet représentant l'infini.
//    Sinon, renvoie un objet représentant le maximum des entiers naturels
//    associés aux deux arguments.
nat max(nat x, nat y){
  if(is_undef(x) || is_undef(y)){
    return undef() ;
  }
  if(is_infty(x)){
    return x ;
  }
  if(is_infty(y)){
    return y ;
  }
  if(is_zero(x)){
    return y ;
  }
  if(is_zero(y)){
    return x ;
  }
  return succ(max(pred(x) , pred(y))) ;
}

//  is_eq, is_neq, is_leq, is_lth, is_geq, is_gth : si l'un des deux arguments
//    représente une valeur non définie, renvoient false. Sinon, renvoient true
//    ou false selon que la valeur représentée par le premier argument est
//    égale, différente, inférieure ou égale, strictement inférieure, supérieure
//    ou égale, strictement supérieure, à la valeur représentée par le second ou
//    non, ces valeurs pouvant être un entier naturel ou l'infini.

// ==
bool is_eq(nat x, nat y){
   if(is_undef(x) || is_undef(y)){
     return false ;
   }
   if(is_infty(x)){
      return is_infty(y) ;
   }
   if(is_infty(y)){
      return false ;
   }
   if(is_zero(x)){
      return is_zero(y) ;
   }
   if(is_zero(y)){
      return false ;
   }
   return is_eq(pred(x) , pred(y)) ;
}
// !=
bool is_neq(nat x, nat y){
   if(is_undef(x) || is_undef(y)){
     return undef() ;
   }
   if(is_infty(x)){
     return is_infty(y) ? false : true ;
   }
   if(is_infty(y)){
     return true ;
   }
   if(is_zero(x)){
    return is_zero(y) ? false : true ;
   }
   if(is_zero(y)){
     return true ;
   }
   return is_neq(pred(x) , pred(y)) ;
}
// <=
bool is_leq(nat x, nat y){
   if(is_undef(x) || is_undef(y)){
     return false ;
   }
   if(is_infty(x)){
      return is_infty(y) ;
   }
   if(is_infty(y)){
      return true ;
   }
   if(is_zero(x)){
      return true ;
   }
   if(is_zero(y)){
     return false ;
   }
   return is_leq(pred(x) , pred(y)) ;
}
// <
bool is_lth(nat x, nat y){
   if(is_undef(x) || is_undef(y)){
      return false ;
   }
   if(is_infty(x)){
      return false ;
   }
   if(is_infty(y)){
     return true ;
   }
   if(is_zero(x)){
     return is_zero(y) ? false : true ;
   }
   if(is_zero(y)){
      return false ;
   }
   return is_lth(pred(x) , pred(y)) ;
}
// >=
bool is_geq(nat x, nat y){
   if(is_undef(x) || is_undef(y)){
      return false ;
   }
   if(is_infty(x)){
      return true ;
   }
   if(is_infty(y)){
      return is_infty(x) ;
   }
   if(is_zero(x)){
     return is_zero(y) ;
   }
   if(is_zero(y)){
     return true ;
   }
   return is_geq(pred(x) , pred(y)) ;
}
// >
bool is_gth(nat x, nat y){
   if(is_undef(x) || is_undef(y)){
      return false ;
   }
   if(is_infty(x)){
      return is_infty(y) ? false : true ;
   }
   if(is_infty(y)){
      return false ;
   }
   if(is_zero(x)){
      return false ;
   }
   if(is_zero(y)){
      return true ;
   }
   return is_gth(pred(x) , pred(y)) ;
}

//  quot : si l'un des deux arguments représente une valeur non définie, renvoie
//    un objet représentant une valeur non définie. Sinon, si les arguments
//    représentent tous les deux l'infini ou tous les deux zéro, renvoie un
//    objet représentant une valeur non définie. Sinon, si le premier argument
//    représente l'infini ou que le second représente zéro, renvoie un objet
//    représentant l'infini. Sinon, si le second argument représente l'infini,
//    renvoie un objet représentant zéro. Sinon, renvoie un objet représentant
//    le quotient de la division euclidienne du premier argument par le second.
nat quot(nat x, nat y){
   if(is_undef(x) || is_undef(y)){
      return undef() ;
   }
   else if((is_infty(x) && is_infty(y)) || (is_zero(x) && is_zero(y))){
      return undef() ;
   }
   else if(is_infty(x) || is_zero(y)){
      return infty() ;
   }else if(is_infty(y)){
      return zero() ;
   }
   if(is_lth(x, y)){
      return zero() ; // if x < y alors retourne x (exple : si_lth(3 , 7) retourne 0)
   }
   return succ(quot(dist(x ,y) , y)) ;
}

//  rem : si l'un des deux arguments représente une valeur non définie, renvoie
//    un objet représentant une valeur non définie. Sinon, si le premier
//    argument représente l'infini ou que le second représente zéro, renvoie un
//    objet représentant une valeur non définie. Sinon, si le second argument
//    représente l'infini, renvoie le premier. Sinon, renvoie un objet
//    représentant le reste de la division euclidienne du premier argument par
//    le second.
nat rem(nat x, nat y){
  if(is_undef(x) || is_undef(y)){
    return undef() ;
  }else if(is_infty(x) || is_zero(y)){
    return undef() ;
  }else if(is_infty(y)){
    return x ;
  }
  if(is_lth(x, y)){ // if x < y alors retourne x (exple : si_lth(3 , 7) retourne 3)
      return x ;
   }
  return rem(dist(x,y) , y) ;
}
