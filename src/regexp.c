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

chargroup_t re_read_chargroup(char * re, char ** end)

list_t re_read (char* regexp_str){
 
 // Precondition regexp_str non NULL
  assert (regexp_str != NULL);
// Créer une liste
  list_t liste;
  liste = list_new();

  int i=0;
  while (regexp_str[i] != '\0'){
    list_add_first(re_read_charset(regexp_str+i),liste);
    if(chargroup_has_char(re_read_charset(regexp_str+i),'\\')!=0){
      if(re_read_postfix(regexp_str+i+2)!=NULL){
        chargroup_t cg = (chargoup_t) list_first(liste);
        chargoup_set_star_operator(cg) cg->has_star_operator=1;
      }
    }
    if(re_read_postfix(regexp_str+i+1)!=NULL){
      list_first(liste)->contents->has_star_operator=1;
    }
  }
  return liste;
  
}

chargroup_t re_read_charset (char* regexp_str){
  chargroup_t cg=chargroup_new();
  switch(regexp_str[0]){
    case '\\':
      chargroup_add_char(cg,regexp_str[0]);
      chargroup_add_char(cg,regexp_str[1]);
      break;
    default:
      chargroup_add_char(cg,regexp_str[0]);
  }
  return cg;
}

char* re_read_postfix(char* regexp_str){
  char* c=NULL;
  switch(regexp_str[0]){
    case '*':
      *c='*';
      return c;
      break;
    default:
      return c;
  }
}


void re_print(list_t regexp){
// Precondition regexp non vide
assert (! list_is_empty(regexp));

  }