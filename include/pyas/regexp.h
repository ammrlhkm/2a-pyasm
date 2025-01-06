/**
 * @file regexp.h
 * @author François Cayre <francois.cayre@grenoble-inp.fr>
 * @brief General include for regexp
 *
 * General include for regexp, as in the project's pdf document
 */

#ifndef _REGEXP_H_
#define _REGEXP_H_

#include <pyas/list.h>
#include <pyas/chargroup.h>

#ifdef __cplusplus
extern "C" {
#endif


  int re_match( char *regexp , char *source , char **end );
  // retourne une liste contenant des chargroup_t représentant la regexp regexp_str
  // ou NULL si erreur (refexp invalide)
  //PRECONDITION : regexp_str non NULL
  list_t re_read (char* regexp_str);
  chargroup_t re_read_charset (char* regexp_str);
  char re_read_postfix(char* regexp_str);
  //affiche une expression régulière encodé sous la forme d'une liste de chargroup_t
  // PRECONDITION regexp non vide
  void re_print(list_t regexp);

#ifdef __cplusplus
}
#endif

#endif /* _ALL_H_ */
