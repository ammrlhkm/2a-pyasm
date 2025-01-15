/**
 * @file lexem.c
 * @author François Cayre <francois.cayre@grenoble-inp.fr>
 * @brief Lexems.
 *
 * Lexems.
 */

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <assert.h>

#include <pyas/lexem.h>

struct lexem {
  char *type;
  char *value;
  int   line;    /* Start at line 1   */
  int   column;  /* Start at column 0 */
};

/*
  Constructor and callbacks for lists/queues of lexems:
 */
lexem_t lexem_new( char *type, char *value, int line, int column ) {
  lexem_t lex = calloc( 1, sizeof( *lex ) );

  assert( lex );

  if ( type  && *type  ) lex->type  = strdup( type );
  if ( value && *value ) lex->value = strdup( value );

  lex->line   = line;
  lex->column = column;

  return lex;
}

int lexem_type_strict( lexem_t lex, char *type ) {
  return !strcmp( lex->type, type );
}

char* lexem_get_type( lexem_t lex ) {
  return lex->type;
}

char* lexem_get_regexp( lexem_t lex ) {
  return lex->value;
}

int lexem_get_line( lexem_t lex ) {
  return lex->line;
}

int lexem_get_column( lexem_t lex ) {
  return lex->column;
}

int lexem_type ( lexem_t lex, char *type ) {
  return lex->type == strstr( lex->type, type );
}

int     lexem_print( void *_lex ) {
  lexem_t lex = _lex; /* Start by casting to actual type */

  return printf( "[%d:%d:%s] %s",
         lex->line,
         lex->column,
         lex->type,
         lex->value );
}

int     lexem_delete( void *_lex ) {
  lexem_t lex = _lex;

  if ( lex ) {
    free( lex->type );
    free( lex->value );
  }

  free( lex );

  return 0;
}

lexem_t lexem_peek(list_t *lexems){
  if(list_is_empty(*lexems)){
    return NULL;
  }
  list_t current = *lexems; //Début de la liste des lexems

  while(current){
    //Si blanc ou commentaire on filtre = ignorés
    if(strcmp(lexem_get_type(list_first(current)),"blank")==0 || strcmp(lexem_get_type(list_first(current)),"comment")==0){
      current = list_next(current); // passe au lexeme suivant, car l'actuel est inutile
    }
    else{
      return list_first(current); // Si le lexeme est utile on le retourne
    }
  }

  return NULL; // Si aucun lexeme utile trouvé
}

lexem_t lexem_advance(list_t *lexems){
  if(list_is_empty(*lexems)){
    return NULL;
  }
  // Trouver le prochain lexeme utile
  lexem_t current = lexem_peek(lexems);

  if(current == NULL){  // Aucun lexeme utile trouvé
    // Supprimer tous les lexemes inutiles
    while(!list_is_empty(*lexems)){
      *lexems = list_del_first(*lexems,lexem_delete);
    }
    return NULL;
  }

  // Supprime le lexeme utile de la liste
  while(strcmp(lexem_get_type(list_first(*lexems)),lexem_get_type(current))!=0){
    *lexems = list_del_first(*lexems,lexem_delete);
  }
  lexem_t utile=lexem_new(lexem_get_type(current),lexem_get_regexp(current),lexem_get_line(current),lexem_get_column(current));
  *lexems = list_del_first(*lexems,lexem_delete);

  return utile; // Retourne le lexeme utile
}

 int next_lexem_is(list_t *lexems, char *type){
  if(list_is_empty(*lexems)){
    return 0;
  }
  // Trouver le prochain lexeme utile
  lexem_t current = lexem_peek(lexems);
  if (current == NULL){
    return 0; // Pas de lexeme utile
  }
  // Vérificatin du type de lexeme
  return lexem_type(current,type);
 }

void print_parse_error(char *msg, list_t *lexems){
  // Trouver le prochain lexeme utile
  lexem_t current = lexem_peek(lexems);

  if(current){
    //Affiche message d'erreur ainsi que les coordonnées du lexeme
    fprintf(stderr, "%s à la ligne %d et à la colonne %d. \n",msg,current->line,current->column);
  }else{
    // Si aucun lexeme trouvé
    fprintf(stderr, "%s : Aucun lexème trouvé. \n",msg);
  }

}