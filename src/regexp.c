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


static int re_match_zero_or_more( char c, char *regexp, char *source , char **end ) {
  char *t = source;

  while ( '\0' != *t && ( *t == c || '.' == c ) ) t++;

  do {
    if ( re_match( regexp, t, end ) ) return 1;
  } while ( t-- > source );

  if ( end ) *end = source;
  return 0;
}

int re_match( char *regexp, char *source, char **end ) {

  if ( NULL == source ) {
    if ( end ) *end = source;
    return 0;
  }

  if ( NULL == regexp || '\0' == regexp[ 0 ] ) {
    if ( end ) *end = source;
    return 1;
  }
  if ( '*' == regexp[ 1 ] ) {
    return re_match_zero_or_more( regexp[ 0 ], regexp+2, source, end);
  }

  if (   '\0' != *source &&
       ( '.'  == regexp[ 0 ] || *source == regexp[ 0 ] ) ) {
    return re_match( regexp+1, source+1, end );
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

chargroup_t re_read_charset (char* regexp_str, char** end, chargroup_t cg) {
  switch(regexp_str[0]) {
    case '\\':
      chargroup_add_char(cg, regexp_str[1]);
      *end = regexp_str + 2;
      break;
    case '.':
      chargroup_add_all_chars(cg);
      *end = regexp_str + 1;
      break;
    case '*':   // On ne peut pas commencer par un opérateur
    case '+':
    case '?':
      *end = regexp_str;
      chargroup_delete(cg);
      return NULL;
    default:
      chargroup_add_char(cg, regexp_str[0]);
      *end = regexp_str + 1;
  }
  cg = re_read_postfix(*end, end, cg);
  return cg;
}

list_t re_read (char* regexp_str){
 
  // Precondition regexp_str non NULL
  assert (regexp_str != NULL);
  // Créer une liste
  queue_t l = queue_new();

  while(*regexp_str != '\0') {
    chargroup_t cg = chargroup_new();
    // On lit un caractère
    cg = re_read_charset(regexp_str, &regexp_str, cg);
    if(cg == NULL) { // Si erreur (regexp invalide)
      // On libère la mémoire
      list_delete(queue_to_list(l), chargroup_delete_cb);
      return NULL;
    }
    // On ajoute le chargroup à la liste
    l = enqueue(l, cg);
  }
  // On retourne la liste
  return queue_to_list(l);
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