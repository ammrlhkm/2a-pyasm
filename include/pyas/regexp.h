/**
 * @file regexp.h
 * @author François Cayre <francois.cayre@grenoble-inp.fr>
 * @brief General include for regexp
 *
 * General include for regexp, as in the project's pdf document
 */

#ifndef _REGEXP_H_
#define _REGEXP_H_

#include <pyas/all.h>

#ifdef __cplusplus
extern "C" {
#endif

  // retourne 1 si la chaine source matche la regexp regexp, 0 sinon
  // si end non NULL, *end pointe sur la fin de la chaine source
  //  - len est la longueur de la chaine source, essentiel pour
  //    différencier la fin de regexp et de regexp invalide
  int re_match( list_t regexp , char *source , char **end, int len);
  
  // retourne une liste contenant des chargroup_t représentant la regexp regexp_str
  // ou NULL si erreur (refexp invalide)
  //PRECONDITION : regexp_str non NULL
  list_t re_read (char* regexp_str);

  //affiche une expression régulière encodé sous la forme d'une liste de chargroup_t
  // PRECONDITION regexp non vide
  void re_print(list_t regexp);

#ifdef __cplusplus
}
#endif

#endif /* _ALL_H_ */
