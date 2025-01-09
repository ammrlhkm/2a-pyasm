/**
 * @file regexp.c
 * @author François Cayre <francois.cayre@grenoble-inp.fr>
 * @brief regexp
 *
 * regexp code, as in the project's pdf document
 *
 */

#include <stdio.h>

#include <pyas/regexp.h>


static int re_match_zero_or_more( chargroup_t c, list_t regexp, char *source , char **end ) {
  assert(chargroup_has_operator_star(c));
  char *t = source;

  while ( '\0' != *t && chargroup_has_char(c,*t) ) t++;

  do {
    if ( re_match( regexp, t, end ) ) return 1;
  } while ( t-- > source );

  if ( end ) *end = source;
  return 0;
}

static int re_match_zero_or_one(chargroup_t c, list_t regexp, char *source , char **end ){
  assert(chargroup_has_operator_question(c));  
  char *t = source;

  if (chargroup_has_char(c,*t)) t++;

  if (re_match( regexp, t, end ) ) return 1;

  if ( end ) *end = source;
  return 0;
}

static int re_match_one_or_more(chargroup_t c, list_t regexp, char *source , char **end){
  assert(chargroup_has_operator_plus(c));
  char *t = source;

  if (!chargroup_has_char(c,*t)){
    if ( end ) *end = source;
    return 0;
  }

  t = source + 1;
  
  if (re_match_zero_or_more(c, regexp, t, end)){
    return 1;
  }
  
  if ( end ) *end = source;
  return 0; 
}

static int re_match_neg(chargroup_t c, list_t regexp, char *source, char **end){
  assert(chargroup_has_operator_chapeau(c)); // chapeau nécessaire à la négation
  char *t=source;

  if('\0' != *t ){
    chargroup_negate_char(c);
    if(chargroup_has_operator_star(c)){
      re_match_one_or_more(c,regexp,t,end);
    }
    else if(chargroup_has_operator_plus(c)){
      re_match_one_or_more(c,regexp,t,end);
    }
    else if(chargroup_has_operator_question(c)){
      re_match_zero_or_one(c,regexp,t,end);
    }
    else{
      if(chargroup_has_char(c,*t)){
        t++;
      }
    }
  } // "^." est considéré comme une erreur

do {
if( re_match( regexp, t, end ) ) return 1;
} while ( t-- > source);

if ( end ) *end = source;
return 0;
}


int re_match( list_t regexp, char *source, char **end ) {

  if ( NULL == source ) {
    if ( end ) *end = source;
    return 0;
  }

  if ( list_is_empty(regexp) ) {
    if ( end ) *end = source;
    return 1;
  }
  
  if ( chargroup_has_operator_chapeau(list_first(regexp)) && *source != '\0' ) {
    return re_match_neg( list_first(regexp), regexp, source, end);
  }

  if ( chargroup_has_operator_star(list_first(regexp)) ) {
    return re_match_zero_or_more(list_first(regexp),list_next(regexp),source,end);
  }

  if ( chargroup_has_operator_plus(list_first(regexp)) ) {
    return re_match_one_or_more(list_first(regexp),list_next(regexp),source,end);
  }

  if ( chargroup_has_operator_question(list_first(regexp)) ) {
    return re_match_zero_or_one(list_first(regexp),list_next(regexp),source,end);
  }

  if ( '\0' != *source  &&  chargroup_has_char(list_first(regexp),*source) == 1  ) {
    return re_match( list_next(regexp), source+1, end );
  }

  if ( end ) *end = source;
  return 0;
}

chargroup_t re_read_postfix(char* regexp_str, char** end, chargroup_t cg) {
  switch(regexp_str[0]){
    case '*':
      chargroup_set_operator_star(cg);
      *end = regexp_str+1;
      break;
    case '+':
      chargroup_set_operator_plus(cg);
      *end = regexp_str+1;
      break;
    case '?':
      chargroup_set_operator_question(cg);
      *end = regexp_str+1;
      break;    
    default:
      break;
  }
  return cg;
}

chargroup_t re_read_bracket_intervalle (char a, char b, chargroup_t cg) {
  for(char c = a; c <= b; c++) {
    chargroup_add_char(cg, c);
  }
  return cg;
}

chargroup_t re_read_charset (char* regexp_str, char** end, chargroup_t cg) {
  printf("[%s] %c\n", __func__, *regexp_str);
  switch(*regexp_str) {
    case '*':                                             // Cas erreur : (regexp invalide) 
    case '+':                                             // Aucun caractère avant l'opérateur
    case '?':                                             // ex. *a, +, ]ad -> erreur
    case ']':
    case '\0':
      *end = regexp_str;
      printf("[%s] invalid regexp in case operators\n", __func__);
      chargroup_delete(cg);
      return NULL;
    case '\\':                                              // Cas d'échappement : on ajoute le caractère suivant
      chargroup_add_char(cg, regexp_str[1]);                // ex. \* -> *, \+ -> +, \] -> ], \\ -> '\'
      *end = regexp_str + 2;
      break;
    case '.':                                               // Cas du point : on ajoute tous les caractères
      chargroup_add_all_chars(cg);
      *end = regexp_str + 1;
      break;
    case '^':                                               // Cas négation : on ajoute tous les caractères sauf celui suivant
      regexp_str++;
      chargroup_set_operator_chapeau(cg);
      cg = re_read_charset(regexp_str, &regexp_str, cg);
      if(cg == NULL) {          // Cas erreur : (regexp invalide)
        *end = regexp_str;      // ex. ^, ^*, ^+ -> erreur
        return NULL;
      }
      chargroup_negate_char(cg);
      *end = regexp_str;
      break;
    case '[':                                               // Cas des crochets : on ajoute les caractères entre les crochets
      regexp_str++;
      chargroup_set_brackets(cg);
      while(*regexp_str != ']') {
        cg = re_read_charset(regexp_str, &regexp_str, cg);
        if(cg == NULL) {          // Cas erreur : (regexp invalide)
          *end = regexp_str;      // ex. [a, [a*, [a+ -> erreur
          return NULL;
        }
      }
      *end = regexp_str + 1;
      break;
    default:                                                // Cas général : on ajoute le caractère                    
      chargroup_add_char(cg, regexp_str[0]);
      if(regexp_str[1] == '-' ) {                           // Cas intervalle : on ajoute les caractères entre les deux bornes
        if(chargroup_has_brackets(cg)) {                    // à condition d'être entre crochets
          cg = re_read_bracket_intervalle(regexp_str[0], regexp_str[2], cg);
          *end = regexp_str + 3;
        } else {                  // Cas erreur : (regexp invalide)
          *end = regexp_str;      // ex. a-, a-b, a-*, a-+ -> erreur
          chargroup_delete(cg);
          return NULL;
        }
      } else *end = regexp_str + 1;                         // Cas général
    }
  cg = re_read_postfix(*end, end, cg);                      // On regarde si il y a un opérateur après le caractère
  return cg;
}

list_t re_read (char* regexp_str){

  queue_t l = queue_new();

  if(regexp_str == NULL || *regexp_str == '\0') {               // Case : NULL or empty regexp string
    chargroup_t cg = chargroup_new();
    chargroup_add_char(cg, '\0');
    l = enqueue(l, cg);
  } else {                                                      // Case : regexp string not empty
      while(*regexp_str != '\0') {                           
      chargroup_t cg = chargroup_new();
      cg = re_read_charset(regexp_str, &regexp_str, cg);              // On lit un caractère
      if(cg == NULL) {                                                // Cas erreur : (regexp invalide)
        list_delete(queue_to_list(l), chargroup_delete_cb);
        return NULL;
      }
      l = enqueue(l, cg);                                             
    }
  }
  return queue_to_list(l);                                       // On retourne la liste 
}

void re_print(list_t regexp){
  // Precondition regexp non vide
  assert (! list_is_empty(regexp));
  // On parcourt la liste
  list_t l = regexp;
  while(! list_is_empty(l)){
    chargroup_print(list_first(l));
    l=list_next(l);
  }
}