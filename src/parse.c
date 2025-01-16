/**
 * @file parse.c
 * @author Muhammad Ammar Lukman Hakim <muhammad-ammar.lukman-hakim@grenoble-inp.fr>
 * @brief Parse.
 *
 * Parse.
 */

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <assert.h>

#include <pyas/parse.h>

int parse_pys (list_t *lexems) {
  while( 0 == parse_eol(lexems));
  if(-1 == parse_prologue(lexems)){
    return -1;
  }
  if(-1 == parse_code(lexems)){
    return -1;
  }

  lexem_advance(lexems);   // Supprimer les commentaires "Disassembled ...."

  return 0;
}

int parse_prologue (list_t *lexems){
  printf ("Parsing prologue\n" ) ;

  if ( -1 == parse_set_directives(lexems) ) {
    return -1;
  }
  if ( -1 == parse_interned_strings(lexems) ) {
    return -1;
  }
  if ( -1 == parse_constants(lexems) ) {
    return -1;
  }

  parse_names(lexems);
  parse_varnames(lexems);
  parse_freevars(lexems);
  parse_cellvars(lexems);

  return 0;
}

int parse_set_directives (list_t *lexems){
  printf ("Parsing set-directives\n" ) ;

  if ( -1 == parse_set_version_pyvm(lexems) ) {
    return -1;
  }
  if ( -1 == parse_set_flags(lexems) ) {
    return -1;
  }
  if ( -1 == parse_set_filename(lexems) ) {
    return -1;
  }
  if ( -1 == parse_set_name(lexems) ) {
    return -1;
  }
  if ( -1 == parse_set_stack_size(lexems) ) {
    return -1;
  }
  parse_set_arg_count(lexems);

  return 0;
}

int parse_set_version_pyvm (list_t *lexems) {
  printf ( "Parsing set_version-pyvm \n" );
  
  if ( next_lexem_is(lexems, "dir::set")) {
    lexem_t l = lexem_advance(lexems);
    lexem_delete(l);
    if ( next_lexem_is(lexems, "symbol") && !strcmp( lexem_get_regexp( lexem_peek(lexems)), "version_pyvm")){
      l = lexem_advance(lexems);
      lexem_delete(l);
      if ( next_lexem_is(lexems, "integer::dec")) {
        printf(" * Found set-version-pyvm ");
        lexem_print(lexem_peek(lexems));
        printf("\n");
        l = lexem_advance(lexems);
        lexem_delete(l);
        if(-1 == parse_eol(lexems)){
          print_parse_error( "Missing one newline", lexems);
          return -1;
      	}
      	return 0;
      }
      print_parse_error("Missing decimal integer", lexems);
      return -1;
    }
     print_parse_error("Missing version_pyvm", lexems);
    return -1;
  }
  print_parse_error("Missing dir::set", lexems);
  return -1;
}   

int parse_set_flags (list_t *lexems){
  printf ("Parsing set-flags \n" );

  if ( next_lexem_is ( lexems , "dir::set" ) ) {
    lexem_t l = lexem_advance( lexems );
    lexem_delete( l );
    if ( next_lexem_is ( lexems , "symbol" ) && !strcmp( lexem_get_regexp( lexem_peek(lexems)), "flags") ) {
      l = lexem_advance( lexems );
      lexem_delete( l );
      if ( next_lexem_is ( lexems , "integer::hex" ) ) {
        printf ( " * Found set-flags " );
        lexem_print ( lexem_peek ( lexems ) );
        printf("\n");
        l = lexem_advance( lexems );
        lexem_delete( l );
        if(-1 == parse_eol(lexems)){
          print_parse_error( "Missing one newline", lexems);
          return -1;
        }
        return 0;
      }
      print_parse_error( "Missing hexadecimal integer", lexems );
      return -1;
    }
    print_parse_error( "Missing flags", lexems );
    return -1;
  }
  print_parse_error( "Missing dir::set", lexems );
  return -1;   
}

int parse_set_filename (list_t *lexems){
  printf ("Parsing set-filename \n" );

  if ( next_lexem_is ( lexems , "dir::set" ) ) {
    lexem_t l = lexem_advance( lexems );
    lexem_delete( l );
    if ( next_lexem_is ( lexems , "symbol" ) && !strcmp( lexem_get_regexp( lexem_peek(lexems)), "filename") ) {
      l = lexem_advance( lexems );
      lexem_delete( l );
      if ( next_lexem_is ( lexems , "string" ) ) {
        printf ( " * Found set-filename " );
        lexem_print ( lexem_peek ( lexems ) );
        printf("\n");
        l = lexem_advance( lexems );
        lexem_delete( l );
        if(-1 == parse_eol(lexems)){
          print_parse_error( "Missing one newline", lexems);
          return -1;
        }
        return 0;
      }
      print_parse_error( "Missing string", lexems );
      return -1;
    }
    print_parse_error( "Missing filename", lexems );
    return -1;
  }
  print_parse_error( "Missing dir::set", lexems );
  return -1;   
}

int parse_set_name (list_t *lexems){
  printf ("Parsing set-name \n" );

  if ( next_lexem_is ( lexems , "dir::set" ) ) {
    lexem_t l = lexem_advance( lexems );
    lexem_delete( l );
    if ( next_lexem_is ( lexems , "symbol" ) && !strcmp( lexem_get_regexp( lexem_peek(lexems)), "name") ) {
      l = lexem_advance( lexems );
      lexem_delete( l );
      if ( next_lexem_is ( lexems , "string" ) ) {
        printf ( " * Found set-name " );
        lexem_print ( lexem_peek ( lexems ) );
        printf("\n");
        l = lexem_advance( lexems );
        lexem_delete( l );
        if(-1 == parse_eol(lexems)){
          print_parse_error( "Missing one newline", lexems);
          return -1;
        }
        return 0;
      }
      print_parse_error( "Missing string", lexems );
      return -1;
    }
    print_parse_error( "Missing name", lexems );
    return -1;
  }
  print_parse_error( "Missing dir::set", lexems );
  return -1;   
}

int parse_set_stack_size (list_t *lexems){
printf ("Parsing set-stack-size \n" );

  if ( next_lexem_is ( lexems , "dir::set" ) ) {
    lexem_t l = lexem_advance( lexems );
    lexem_delete( l );
    if ( next_lexem_is ( lexems , "symbol" )  && !strcmp( lexem_get_regexp( lexem_peek(lexems)), "stack_size")) {
      l = lexem_advance( lexems );
      lexem_delete( l );
      if ( next_lexem_is ( lexems , "integer::dec" ) ) {
        printf ( " * Found set-stack-size " );
        lexem_print ( lexem_peek ( lexems ) );
        printf("\n");
        l = lexem_advance( lexems );
        lexem_delete( l );
        if(-1 == parse_eol(lexems)){
          print_parse_error( "Missing one newline", lexems);
          return -1;
        }
        return 0;
      }
      print_parse_error( "Missing decimal integer", lexems );
      return -1;
    }
    print_parse_error( "Missing stack_size", lexems );
    return -1;
  }
  print_parse_error( "Missing dir::set", lexems );
  return -1;   
}

/* Directive specific to Python 3.x
int parse_set_source_size (list_t *lexems){
  printf ("Parsing set-source-size \n" ) ;
  if ( next_lexem_is ( lexems , "dir::set" ) ) {
    lexem_t l = lexem_advance( lexems );
    lexem_delete( l );
    if ( next_lexem_is ( lexems , "symbol" ) && !strcmp( lexem_get_regexp( lexem_peek(lexems)), "source_size") ) {
      lexem_t l = lexem_advance( lexems );
    lexem_delete( l );
      if ( next_lexem_is ( lexems , "integer::dec" )) {
        printf ( " * Found set-source-size " );
        lexem_print ( lexem_peek ( lexems ) );
        printf("\n");
        lexem_t l = lexem_advance( lexems );
    lexem_delete( l );
        if(-1 == parse_eol(lexems)){
          print_parse_error( "Missing one newline", lexems);
          return -1;
        }
        return 0;
      }
      print_parse_error( "Missing decimal integer", lexems );
      return -1;
    }
    print_parse_error( "Missing source_size", lexems );
    return -1;
  }
  print_parse_error( "Unexpected input", lexems );
  return -1;   
} */

int parse_set_arg_count (list_t *lexems) {
  printf ( "Parsing set_arg_count \n" ) ;
  
  if ( next_lexem_is(lexems, "dir::set")) {
    lexem_t l = lexem_advance(lexems);
    lexem_delete(l);
    if ( next_lexem_is(lexems, "symbol") && !strcmp(lexem_get_regexp(lexem_peek(lexems)), "arg_count" )) {
      l = lexem_advance(lexems);
      lexem_delete(l);
      if ( next_lexem_is(lexems, "integer::dec")) {
        printf ( " * Found set-arg-count " );
        lexem_print ( lexem_peek ( lexems ) );
        printf("\n");
        l = lexem_advance(lexems);
        lexem_delete(l);
        if(-1 == parse_eol(lexems)) {
          print_parse_error( "Missing one newline", lexems);
          return -1;
      	}
      	return 0;
      }
      print_parse_error("Missing decimal integer", lexems);
      return -1;
    }
     print_parse_error("Missing arg_count", lexems);
    return -1;
  }
  // print_parse_error("Missing dir::set", lexems);
  return -1;
}

/* Directive specific to Python 3.x
int parse_set_kwonly_arg_count (list_t *lexems){
  printf ("Parsing set-kwonly-arg-count \n" ) ;

  if ( next_lexem_is ( lexems , "dir::set" ) ) {
    lexem_t l = lexem_advance( lexems );
    lexem_delete( l );
    if ( next_lexem_is ( lexems , "kwonly_arg_count" ) ) {
    lexem_t l = lexem_advance( lexems );
    lexem_delete( l );
      if ( next_lexem_is ( lexems , "integer::dec" ) ) {
        printf ( " * Found set-kwonly-arg-count " );
        lexem_print ( lexem_peek ( lexems ) );
        printf("\n");
        lexem_t l = lexem_advance( lexems );
    lexem_delete( l );
        if(-1 == parse_eol(lexems)){
          print_parse_error( "Missing one newline", lexems);
          return -1;
        }
        return 0;
      }
      print_parse_error( "Missing decimal integer", lexems );
      return -1;
    }
    print_parse_error( "Missing kwonly_arg_count", lexems );
    return -1;
  }
  print_parse_error( "Unexpected input", lexems );
  return -1;   
}

int parse_set_posonly_arg_count (list_t *lexems) {
  printf ( "Parsing set_posonly_arg_count \n" ) ;
    
  if ( next_lexem_is(lexems, "dir::set")) {
    lexem_advance(lexems);
    if ( next_lexem_is(lexems, "posonly_arg_count")){
      lexem_advance(lexems);
      if ( next_lexem_is(lexems, "integer::dec")){
         printf ( " * Found set-posonly-arg-count " );
        lexem_print ( lexem_peek ( lexems ) );
        printf("\n");
        lexem_advance(lexems);
        if(-1 == parse_eol(lexems)){
          print_parse_error( "Missing one newline", lexems);
          return -1;
        }
        return 0;
      }
      print_parse_error("Missing decimal integer", lexems);
      return -1;
    }
    print_parse_error("Missing posonly_arg_count", lexems);
    return -1;
  }
  print_parse_error("Unexpected input", lexems);
  return -1;
} */

int parse_interned_strings (list_t *lexems) {
  printf ( "Parsing interned-strings \n" ) ;

  if ( next_lexem_is ( lexems , "dir::interned" ) ) {
    lexem_t l = lexem_advance( lexems );
    lexem_delete( l );
    if ( -1 == parse_eol ( lexems ) ) {
      print_parse_error( "Missing one newline", lexems);
      return -1;
    }

    while (next_lexem_is(lexems,"string")){
      printf(" * Found interned-strings ");
      lexem_print(lexem_peek(lexems));
      printf("\n");
      lexem_t l = lexem_advance ( lexems );
      lexem_delete ( l );
      if ( -1 == parse_eol ( lexems ) ) {
        print_parse_error( "Missing one newline", lexems); 
        return -1;
      }
    }
    return 0;
  }
  print_parse_error ( "Missing dir::interned", lexems ) ;
  return -1;
}

int parse_constants (list_t *lexems){
  printf( "Parsing constants \n" );

  if ( next_lexem_is(lexems, "dir::consts")) {
    lexem_t l = lexem_advance(lexems);
    lexem_delete(l);
    if (-1 == parse_eol(lexems)) {
      print_parse_error( "Missing one newline", lexems);
      return -1;
    }

    while(0 == parse_constant(lexems)) {
      if(-1 == parse_eol(lexems)){
        print_parse_error( "Missing one newline", lexems);
        return -1;
      }
    }
    return 0;
  }
  print_parse_error("Missing dir::consts", lexems);
  return -1;
}

int parse_constant (list_t *lexems){
  printf( "Parsing constant \n" );

  if ( next_lexem_is(lexems, "integer") || next_lexem_is(lexems, "float") || next_lexem_is(lexems, "string") || next_lexem_is(lexems, "pycst") ) {
    printf ( " * Found constant " );
    lexem_print ( lexem_peek ( lexems ) );
    printf("\n");    
    lexem_t l = lexem_advance(lexems);
    lexem_delete(l);
    return 0;
  } else  if ( 0 == parse_tuple(lexems) || 0 == parse_list(lexems) ) {
    return 0;
  }
  // print_parse_error("Unexpected input", lexems);
  return -1;
}

int parse_list (list_t *lexems){
  printf( "Parsing list \n" );

  if ( next_lexem_is(lexems, "brack::left")) {
    lexem_t l = lexem_advance(lexems);
    lexem_delete(l);
    while(0 == parse_constant(lexems));
    
    if (next_lexem_is(lexems, "brack::right")) {
      l = lexem_advance(lexems);
      lexem_delete(l);
      return 0;
    }
    print_parse_error("Missing brack::right", lexems);
    return -1;
  }
  // print_parse_error("Unexpected input", lexems);
  return -1;
}

int parse_tuple (list_t *lexems){
  printf( "Parsing tuple \n" );

  if ( next_lexem_is(lexems, "paren::left")) {
    lexem_t l = lexem_advance(lexems);
    lexem_delete(l);
    while(0 == parse_constant(lexems));   

    if (next_lexem_is(lexems, "paren::right")) {
      l = lexem_advance(lexems);
      lexem_delete(l);
      return 0;
    }
    print_parse_error("Missing paren::right", lexems);
    return -1;
  }
  // print_parse_error("Unexpected input", lexems);
  return -1;
}

int parse_names (list_t *lexems) {
  printf( "Parsing names \n" );
  
  if ( next_lexem_is(lexems, "dir::names")) {
    lexem_t l = lexem_advance(lexems);
    lexem_delete(l);
    if (-1 == parse_eol(lexems)) {
      print_parse_error( "Missing one newline", lexems);
      return -1;
    }
    while(next_lexem_is(lexems, "string")) {
      printf(" * Found names ");
      lexem_print(lexem_peek(lexems));
      printf("\n");
      l = lexem_advance(lexems);
      lexem_delete(l);
      if(-1 == parse_eol(lexems)){
        print_parse_error( "Missing one newline", lexems);
        return -1;
      }
    }
    return 0;
  }
  // print_parse_error("Unexpected input", lexems);
  return -1; 
}

int parse_varnames (list_t *lexems) {
  printf( "Parsing varnames \n" );
  
  if ( next_lexem_is(lexems, "dir::varnames")) {
    lexem_t l = lexem_advance(lexems);
    lexem_delete(l);
    if (-1 == parse_eol(lexems)) {
      print_parse_error( "Missing one newline", lexems);
      return -1;
    }
    while(next_lexem_is(lexems, "string")) {
      printf(" * Found varnames ");
      lexem_print(lexem_peek(lexems));
      printf("\n");
      l = lexem_advance(lexems);
      lexem_delete(l);
      if(-1 == parse_eol(lexems)){
        print_parse_error( "Missing one newline", lexems);
        return -1;
      }
    }
    return 0;
  }
  // print_parse_error("Unexpected input", lexems);
  return -1; 
}

int parse_freevars (list_t *lexems) {
  printf( "Parsing freevars \n" );
  
  if ( next_lexem_is(lexems, "dir::freevars")) {
    lexem_t l = lexem_advance(lexems);
    lexem_delete(l);
    if (-1 == parse_eol(lexems)) {
      print_parse_error( "Missing one newline", lexems);
      return -1;
    }
    while(next_lexem_is(lexems, "string")) {
      printf(" * Found freevars ");
      lexem_print(lexem_peek(lexems));
      printf("\n");
      l = lexem_advance(lexems);
      lexem_delete(l);
      if(-1 == parse_eol(lexems)){
        print_parse_error( "Missing one newline", lexems);
        return -1;
      }
    }
    return 0;
  }
  // print_parse_error("Unexpected input", lexems);
  return -1;
}

int parse_cellvars (list_t *lexems) {
  printf( "Parsing cellvars \n" );
  
  if ( next_lexem_is(lexems, "dir::cellvars")) {
    lexem_t l = lexem_advance(lexems);
    lexem_delete(l);
    if (-1 == parse_eol(lexems)) {
      print_parse_error( "Missing one newline", lexems);
      return -1;
    }
    while(next_lexem_is(lexems, "string")) {
      printf(" * Found cellvars ");
      lexem_print(lexem_peek(lexems));
      printf("\n");
      l = lexem_advance(lexems);
      lexem_delete(l);
      if(-1 == parse_eol(lexems)){
        print_parse_error( "Missing one newline", lexems);
        return -1;
      }
    }
    return 0;
  }
  // print_parse_error("Unexpected input", lexems);
  return -1;
}

int parse_code (list_t *lexems) {
  printf( "Parsing code \n" );
  int s=0;
  
  if ( next_lexem_is(lexems, "dir::text")) {
    lexem_t l = lexem_advance(lexems);
    lexem_delete(l);
    if (-1 == parse_eol(lexems)) {
      print_parse_error( "Missing one newline", lexems);
      return -1;
    }
    while (s==0){
      switch (parse_assembly_line(lexems)) {
        case -1 :
          s=-1;
          break; // sort du switch et du while et renvoie 0, car on a fini la boucle: (<assembly_line><eol>)*
        case 1 :
          s=1;
          return -1; // erreur, car le 1 traduit un <eol> mais sans <assembly-code>: c'est érroné au vu de la définition (<assembly_line><eol>)*
        case 0 :
          if(-1 == parse_eol(lexems)){
            print_parse_error( "Missing one newline", lexems);
            return -1; // erreur, dans ce cas on a <assembly-code> mais sans <eol>: c'est érroné au vu de la définition (<assembly_line><eol>)*
          }
          break; // existence d'un (<assembly_line><eol>), on repart dans la boucle while pour vérifier s'il y en a d'autres (car *)
      }
    }
    return 0;
  }
  // print_parse_error("Missing dir::text", lexems);
  return -1;
}

int parse_assembly_line (list_t *lexems) {
  printf( "Parsing assembly-line \n" );

  // Afin de garantir le bon fonctionnement du parsing du code, on a distingué 2 cas d'erreurs:
  // -1: erreur car il n'y a pas le type attendu dans le lexeme utile en argument du parsing
  // 1: erreur car il y a le bon type de lexeme, mais mal utilisé (grammaire invalide)
  // Et 0 lorsque c'est le bon type de lexeme dans le parsing, avec une grammaire correcte

  switch (parse_insn(lexems)) {
    case 0 :
      return 0;
    case 1 :
      return 1;
    case -1 :
      break;
  }
  switch (parse_source_line_no(lexems)) {
    case 0 :
      return 0;
    case 1 :
      return 1;
    case -1 :
      break;
  }
  switch (parse_label(lexems)) {
    case 0 :
      return 0;
    case 1 :
      return 1;
    case -1 :
      break;
  }
  // print_parse_error("Unexpected input", lexems);
  return -1;
}

int parse_label (list_t *lexems) {
  printf ( "Parsing label \n" ) ;

  if ( next_lexem_is ( lexems , "symbol" ) ) {
    lexem_t l = lexem_advance( lexems );
    if ( next_lexem_is ( lexems , "colon" ) ) {
      printf ( " * Found label " );
      lexem_print( l );
      printf("\n");
      lexem_delete( l );
      l = lexem_advance( lexems );
      lexem_delete( l );
      return 0;
    }
    lexem_delete( l );
    print_parse_error( "Missing colon", lexems );
    return 1;
  }
  // print_parse_error( "Unexpected input",lexems ) ;
  return -1;
}

int parse_source_line_no (list_t *lexems) {
  printf ("Parsing source-line-no \n" ) ;

  if ( next_lexem_is ( lexems , "dir::line" ) ) {
    lexem_t l = lexem_advance( lexems );
    lexem_delete( l );

    if ( next_lexem_is ( lexems , "integer::dec" ) ) {
      printf ( " * Found source-line-no " );
      lexem_print ( lexem_peek ( lexems ) );
      printf("\n");
      l = lexem_advance( lexems );
      lexem_delete( l );
      return 0;
    }
    print_parse_error( "Missing decimal integer", lexems );
    return 1;
  }
  // print_parse_error( "Unexpected input", lexems );
  return -1;
}

int parse_insn (list_t *lexems) {
  printf ( "Parsing insn \n" );

  if( next_lexem_is( lexems , "insn::0" ) ) {
    printf( " * Found insn::0 \n" );
    lexem_t l = lexem_advance( lexems );
    lexem_delete( l );
    return 0;
  }
  
  if( next_lexem_is( lexems , "insn::1" ) ) {
    lexem_t l = lexem_advance( lexems );
    lexem_delete( l );
    if ( next_lexem_is( lexems , "integer::dec" ) || next_lexem_is ( lexems , "symbol" ) ) {
      printf(" * Found insn::1 ");
      lexem_print( lexem_peek( lexems ) );
      printf("\n");
      l = lexem_advance( lexems );
      lexem_delete( l );
      return 0;
    }
    print_parse_error( "Missing one argument", lexems );
    return 1;
  }
  // print_parse_error( "Unexpected input", lexems );
  return -1;   
}

int parse_eol (list_t *lexems) {
	printf( "Parsing eol\n" );

  if(next_lexem_is( lexems, "newline" )) {
    // printf( " * Found eol " );
    // lexem_print( lexem_peek( lexems ) );
    lexem_t l = lexem_advance( lexems );
    lexem_delete( l );
  	while( next_lexem_is( lexems, "newline" ) ) {
      l = lexem_advance( lexems );
      lexem_delete( l );
    }
    return 0;
  }
  return -1;
}

// pyobj_t parse (list_t *lexems) {     // OBSOLETE
//   if(list_is_empty(*lexems)) {
//     return NULL;
//   }
//   return NULL;
// }