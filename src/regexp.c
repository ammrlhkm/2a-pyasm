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


static int re_match_zero_or_more( chargroup_t cg, list_t regexp, char *source , char **end, int len) {
  char *t = source;

  while ( '\0' != *t && chargroup_has_char(cg,*t) ) t++;

  do {
    if ( re_match( regexp, t, end, len) ) return 1;
  } while ( t-- > source );

  if ( end ) *end = source;
  return 0;
}

static int re_match_zero_or_one(chargroup_t cg, list_t regexp, char *source , char **end, int len){
  char *t = source;

  if ('\0' != *source && chargroup_has_char(cg,*t)) t++;

  return re_match( regexp, t, end, len);
}

static int re_match_one_or_more(chargroup_t cg, list_t regexp, char *source , char **end, int len){
  char *t = source;

  if (!chargroup_has_char(cg, *t)){
    if ( end ) *end = source;
    return 0;
  }

  t = source + 1;
  
  if (re_match_zero_or_more(cg, regexp, t, end, len)) return 1;
  
  if ( end ) *end = source;
  return 0; 
}

int re_match( list_t regexp, char *source, char **end, int len ) {
  if ( ( NULL == regexp && len == 0 ) || NULL == source ) {                     // Case : invalid regexp and empty source
    if ( end ) *end = source;
    return 0;
  }

  if ( list_is_empty(regexp) ||                                                 // Case : empty regexp                
       ( chargroup_has_char(list_first(regexp), '\0') && 
       !chargroup_has_all_char(list_first(regexp)) && 
       !chargroup_has_operator_chapeau(list_first(regexp)) ) ) {
    if ( end ) *end = source;
    return 1;
  }

  chargroup_t cg = list_first(regexp);

  if ( chargroup_has_operator_star(cg) ) {                                      // Case : * operator    
    return re_match_zero_or_more(cg, list_next(regexp), source, end, len);
  }

  if ( chargroup_has_operator_plus(cg) ) {                                      // Case : + operator                  
    return re_match_one_or_more(cg, list_next(regexp), source, end, len);
  }

  if ( chargroup_has_operator_question(cg) ) {                                  // Case : ? operator
    return re_match_zero_or_one(cg, list_next(regexp), source, end, len);
  }

  if ( source[0] == '\\' ) {
    if ( source[1] == 'n' && chargroup_has_char(cg, '\n') ) {                   // Case : special character
      return re_match( list_next(regexp), source+2, end, len);
    }
    if ( source[1] == 't' && chargroup_has_char(cg, '\t') ) {                   // Case : special character
      return re_match( list_next(regexp), source+2, end, len);
    }
  }

  if ( '\0' != *source  &&  chargroup_has_char(cg, *source) ) {                 // Case : normal character
    return re_match( list_next(regexp), source+1, end, len);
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
  switch(*regexp_str) {
    case '*':                                               // Cas erreur : (regexp invalide) 
    case '+':                                               // Aucun caractère avant l'opérateur
    case '?':                                               // ex. *a, +, ]ad -> erreur
    case ']':
    case '-':
    case '\0':
      *end = regexp_str;
      chargroup_delete(cg);
      return NULL;
    case '\\':                                              // Cas d'échappement : on ajoute le caractère suivant
      if(regexp_str[1] == 'n') {                        // Cas exception : retour à la ligne
        chargroup_add_char(cg, '\n');
      } else if (regexp_str[1] == 't') {                // Cas exception : tabulation
        chargroup_add_char(cg, '\t');
      } else if (regexp_str[1] == '.' ||                // Cas caractère spécial
                 regexp_str[1] == '*' || 
                 regexp_str[1] == '+' || 
                 regexp_str[1] == '-' ||
                 regexp_str[1] == '?' || 
                 regexp_str[1] == '[' || 
                 regexp_str[1] == ']' || 
                 regexp_str[1] == '^' || 
                 regexp_str[1] == '\\') {
        chargroup_add_char(cg, regexp_str[1]);
      } else {                                          // Cas erreur : (regexp invalide)
        *end = regexp_str;                              // ex. \z ne signifierait rien
        chargroup_delete(cg);
        return NULL;
      }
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
        if ( cg == NULL ) {          // Cas erreur : (regexp invalide)
          *end = regexp_str;        // ex. [a, [a*, [a+ -> erreur
          return NULL;
        }
        if ( !chargroup_has_operator_none(cg) ) {   // Cas erreur : (regexp invalide)
          *end = regexp_str;                        // ex. [a+], [a-z+] -> erreur
          chargroup_delete(cg);
          return NULL;
        }
      }
      *end = regexp_str + 1;
      break;
    default:                                                // Cas général : on ajoute le caractère                    
      chargroup_add_char(cg, regexp_str[0]);
      if(regexp_str[1] == '-' ) {                   // Cas intervalle : on ajoute les caractères entre les deux bornes
        if(chargroup_has_brackets(cg)) {            // à condition d'être entre crochets
          cg = re_read_bracket_intervalle(regexp_str[0], regexp_str[2], cg);
          *end = regexp_str + 3;
        } else {                  // Cas erreur : (regexp invalide)
          *end = regexp_str;      // ex. a-, a-b, a-*, a-+ -> erreur
          chargroup_delete(cg);
          return NULL;
        }
      } else *end = regexp_str + 1;       // Cas général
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