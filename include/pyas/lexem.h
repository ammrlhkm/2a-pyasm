/**
 * @file lexem.h
 * @author François Cayre <francois.cayre@grenoble-inp.fr>
 * @brief Lexems.
 *
 * Lexems.
 */

#include <pyas/all.h>

#ifndef _LEXEM_H_
#define _LEXEM_H_

#ifdef __cplusplus
extern "C" {
#endif

  /*
    This is called a 'forward declaration': the actual definition of  a
    'struct lexem' is in lexem.c:16, and we only manipulate pointers to
    such lexem structures (observe the star in the typedef). This makes
    the definition of functions using this type legit, because pointers
    have all the same size.
  */
  typedef struct lexem *lexem_t;

  /*
    The end goal is to hide the definition to the user, so as to force
    him/her to use the functions below and s/he cannot tamper with the
    structure contents directly.

    This technique is called setting up an 'opaque type'.

    This is the exactly the same technique that is used in the Standard
    Library with the FILE* type: you do not want to know what's inside,
    you only need using fopen, fclose and friends to manipulate files.
  */

  /* Constructor */
  // lexem_new: create a new lexem
  // @param type: <lextype>
  // @param value: <regexp>
  lexem_t lexem_new( char *type, char *value, int line, int column );

  char* lexem_get_type( lexem_t lex );

  char* lexem_get_regexp( lexem_t lex );

  int lexem_get_line( lexem_t lex );

  int lexem_get_column( lexem_t lex );

  int lexem_type_strict ( lexem_t lex, char *type );

  int lexem_type ( lexem_t lex, char *type );

  /* Callbacks */
  int     lexem_print( void *_lex );
  int     lexem_delete( void *_lex );

  /* Grammaire: lex-parsing*/

  // renvoi le prochain lexem utile dans la liste de lexemes sans l'enlever de la liste
  lexem_t lexem_peek(list_t *lexems);

  // retourne le premier lexeme utile de la liste
  lexem_t lexem_advance(list_t *lexems);

  // détermine si le prochain lexeme utile est bien du type demandé
  // utilisation de lexem_type_strict ou lexem_type
  int next_lexem_is(list_t *lexems, char *type);

  // affiche le message d'erreur en le situant grâce aux coordonnées du lexeme en tête de la liste
  void print_parse_error(char *msg, list_t *lexems);

#ifdef __cplusplus
}
#endif

#endif /* _LEXEM_H_ */
