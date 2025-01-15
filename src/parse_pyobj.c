/**
 * @file parse_pyobj.c
 * @author Muhammad Ammar Lukman Hakim <muhammad-ammar.lukman-hakim@grenoble-inp.fr>
 * @brief Parse Pyobj.
 *
 * Parse Pyobj.
 */

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <assert.h>

#include <pyas/parse_pyobj.h>

pyobj_t parse_pyobj_pys (list_t *lexems) {
  while( NULL != parse_pyobj_eol(lexems));
  if(NULL == parse_pyobj_prologue(lexems)){
    return NULL; // return -1;
  }
  if(NULL == parse_pyobj_code(lexems)){
    return NULL; // return -1;
  }

  lexem_advance(lexems);   // Supprimer les commentaires "Disassembled ...."

  return NULL; // return 0;
}

pyobj_t parse_pyobj_prologue (list_t *lexems){
  printf ("Parsing prologue\n" ) ;

  if ( NULL == parse_pyobj_set_directives(lexems) ) {
    return NULL; // return -1;
  }
  if ( NULL == parse_pyobj_interned_strings(lexems) ) {
    return NULL; // return -1;
  }
  if ( NULL == parse_pyobj_constants(lexems) ) {
    return NULL; // return -1;
  }

  parse_pyobj_names(lexems);
  parse_pyobj_varnames(lexems);
  parse_pyobj_freevars(lexems);
  parse_pyobj_cellvars(lexems);

  return NULL; // return 0;
}

pyobj_t parse_pyobj_set_directives (list_t *lexems){
  printf ("Parsing set-directives\n" ) ;

  if ( NULL == parse_pyobj_set_version_pyvm(lexems) ) {
    return NULL; // return -1;
  }
  if ( NULL == parse_pyobj_set_flags(lexems) ) {
    return NULL; // return -1;
  }
  if ( NULL == parse_pyobj_set_filename(lexems) ) {
    return NULL; // return -1;
  }
  if ( NULL == parse_pyobj_set_name(lexems) ) {
    return NULL; // return -1;
  }
  if ( NULL == parse_pyobj_set_stack_size(lexems) ) {
    return NULL; // return -1;
  }
  parse_pyobj_set_arg_count(lexems);

  return NULL; // return 0;
}

pyobj_t parse_pyobj_set_version_pyvm (list_t *lexems) {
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
        if(NULL == parse_pyobj_eol(lexems)){
          print_parse_error( "Missing one newline", lexems);
          return NULL; // return -1;
      	}
      	return NULL; // return 0;
      }
      print_parse_error("Missing decimal integer", lexems);
      return NULL; // return -1;
    }
     print_parse_error("Missing version_pyvm", lexems);
    return NULL; // return -1;
  }
  print_parse_error("Missing dir::set", lexems);
  return NULL; // return -1;
}   

pyobj_t parse_pyobj_set_flags (list_t *lexems){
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
        if(NULL == parse_pyobj_eol(lexems)){
          print_parse_error( "Missing one newline", lexems);
          return NULL; // return -1;
        }
        return NULL; // return 0;
      }
      print_parse_error( "Missing hexadecimal integer", lexems );
      return NULL; // return -1;
    }
    print_parse_error( "Missing flags", lexems );
    return NULL; // return -1;
  }
  print_parse_error( "Missing dir::set", lexems );
  return NULL; // return -1;   
}

pyobj_t parse_pyobj_set_filename (list_t *lexems){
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
        if(NULL == parse_pyobj_eol(lexems)){
          print_parse_error( "Missing one newline", lexems);
          return NULL; // return -1;
        }
        return NULL; // return 0;
      }
      print_parse_error( "Missing string", lexems );
      return NULL; // return -1;
    }
    print_parse_error( "Missing filename", lexems );
    return NULL; // return -1;
  }
  print_parse_error( "Missing dir::set", lexems );
  return NULL; // return -1;   
}

pyobj_t parse_pyobj_set_name (list_t *lexems){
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
        if(NULL == parse_pyobj_eol(lexems)){
          print_parse_error( "Missing one newline", lexems);
          return NULL; // return -1;
        }
        return NULL; // return 0;
      }
      print_parse_error( "Missing string", lexems );
      return NULL; // return -1;
    }
    print_parse_error( "Missing name", lexems );
    return NULL; // return -1;
  }
  print_parse_error( "Missing dir::set", lexems );
  return NULL; // return -1;   
}

pyobj_t parse_pyobj_set_stack_size (list_t *lexems){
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
        if(NULL == parse_pyobj_eol(lexems)){
          print_parse_error( "Missing one newline", lexems);
          return NULL; // return -1;
        }
        return NULL; // return 0;
      }
      print_parse_error( "Missing decimal integer", lexems );
      return NULL; // return -1;
    }
    print_parse_error( "Missing stack_size", lexems );
    return NULL; // return -1;
  }
  print_parse_error( "Missing dir::set", lexems );
  return NULL; // return -1;   
}

/* Directive specific to Python 3.x
pyobj_t parse_pyobj_set_source_size (list_t *lexems){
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
        if(NULL == parse_pyobj_eol(lexems)){
          print_parse_error( "Missing one newline", lexems);
          return NULL; // return -1;
        }
        return NULL; // return 0;
      }
      print_parse_error( "Missing decimal integer", lexems );
      return NULL; // return -1;
    }
    print_parse_error( "Missing source_size", lexems );
    return NULL; // return -1;
  }
  print_parse_error( "Unexpected input", lexems );
  return NULL; // return -1;   
} */

pyobj_t parse_pyobj_set_arg_count (list_t *lexems) {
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
        if(NULL == parse_pyobj_eol(lexems)) {
          print_parse_error( "Missing one newline", lexems);
          return NULL; // return -1;
      	}
      	return NULL; // return 0;
      }
      print_parse_error("Missing decimal integer", lexems);
      return NULL; // return -1;
    }
     print_parse_error("Missing arg_count", lexems);
    return NULL; // return -1;
  }
  // print_parse_error("Missing dir::set", lexems);
  return NULL; // return -1;
}

/* Directive specific to Python 3.x
pyobj_t parse_pyobj_set_kwonly_arg_count (list_t *lexems){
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
        if(NULL == parse_pyobj_eol(lexems)){
          print_parse_error( "Missing one newline", lexems);
          return NULL; // return -1;
        }
        return NULL; // return 0;
      }
      print_parse_error( "Missing decimal integer", lexems );
      return NULL; // return -1;
    }
    print_parse_error( "Missing kwonly_arg_count", lexems );
    return NULL; // return -1;
  }
  print_parse_error( "Unexpected input", lexems );
  return NULL; // return -1;   
}

pyobj_t parse_pyobj_set_posonly_arg_count (list_t *lexems) {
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
        if(NULL == parse_pyobj_eol(lexems)){
          print_parse_error( "Missing one newline", lexems);
          return NULL; // return -1;
        }
        return NULL; // return 0;
      }
      print_parse_error("Missing decimal integer", lexems);
      return NULL; // return -1;
    }
    print_parse_error("Missing posonly_arg_count", lexems);
    return NULL; // return -1;
  }
  print_parse_error("Unexpected input", lexems);
  return NULL; // return -1;
} */

pyobj_t parse_pyobj_interned_strings (list_t *lexems) {
  printf ( "Parsing interned-strings \n" ) ;

  if ( next_lexem_is ( lexems , "dir::interned" ) ) {
    lexem_t l = lexem_advance( lexems );
    lexem_delete( l );
    if ( NULL == parse_pyobj_eol ( lexems ) ) {
      print_parse_error( "Missing one newline", lexems);
      return NULL; // return -1;
    }

    while (next_lexem_is(lexems,"string")){
      printf(" * Found interned-strings ");
      lexem_print(lexem_peek(lexems));
      printf("\n");
      lexem_t l = lexem_advance ( lexems );
      lexem_delete ( l );
      if ( NULL == parse_pyobj_eol ( lexems ) ) {
        print_parse_error( "Missing one newline", lexems); 
        return NULL; // return -1;
      }
    }
    return NULL; // return 0;
  }
  print_parse_error ( "Missing dir::interned", lexems ) ;
  return NULL; // return -1;
}

pyobj_t parse_pyobj_constants (list_t *lexems){
  printf( "Parsing constants \n" );

  if ( next_lexem_is(lexems, "dir::consts")) {
    lexem_t l = lexem_advance(lexems);
    lexem_delete(l);
    if (NULL == parse_pyobj_eol(lexems)) {
      print_parse_error( "Missing one newline", lexems);
      return NULL; // return -1;
    }

    while(NULL != parse_pyobj_constant(lexems)) {
      if(NULL == parse_pyobj_eol(lexems)){
        print_parse_error( "Missing one newline", lexems);
        return NULL; // return -1;
      }
    }
    return NULL; // return 0;
  }
  print_parse_error("Missing dir::consts", lexems);
  return NULL; // return -1;
}

pyobj_t parse_pyobj_constant (list_t *lexems){
  printf( "Parsing constant \n" );

  if ( next_lexem_is(lexems, "integer") || next_lexem_is(lexems, "float") || next_lexem_is(lexems, "string") || next_lexem_is(lexems, "pycst") ) {
    printf ( " * Found constant " );
    lexem_print ( lexem_peek ( lexems ) );
    printf("\n");    
    lexem_t l = lexem_advance(lexems);
    lexem_delete(l);
    return NULL; // return 0;
  } else  if ( NULL != parse_pyobj_tuple(lexems) || NULL != parse_pyobj_list(lexems) ) {
    return NULL; // return 0;
  }
  // print_parse_error("Unexpected input", lexems);
  return NULL; // return -1;
}

pyobj_t parse_pyobj_list (list_t *lexems){
  printf( "Parsing list \n" );

  if ( next_lexem_is(lexems, "brack::left")) {
    lexem_t l = lexem_advance(lexems);
    lexem_delete(l);
    while(NULL != parse_pyobj_constant(lexems));
    
    if (next_lexem_is(lexems, "brack::right")) {
      l = lexem_advance(lexems);
      lexem_delete(l);
      return NULL; // return 0;
    }
    print_parse_error("Missing brack::right", lexems);
    return NULL; // return -1;
  }
  // print_parse_error("Unexpected input", lexems);
  return NULL; // return -1;
}

pyobj_t parse_pyobj_tuple (list_t *lexems){
  printf( "Parsing tuple \n" );

  if ( next_lexem_is(lexems, "paren::left")) {
    lexem_t l = lexem_advance(lexems);
    lexem_delete(l);
    while(NULL != parse_pyobj_constant(lexems));   

    if (next_lexem_is(lexems, "paren::right")) {
      l = lexem_advance(lexems);
      lexem_delete(l);
      return NULL; // return 0;
    }
    print_parse_error("Missing paren::right", lexems);
    return NULL; // return -1;
  }
  // print_parse_error("Unexpected input", lexems);
  return NULL; // return -1;
}

pyobj_t parse_pyobj_names (list_t *lexems) {
  printf( "Parsing names \n" );
  
  if ( next_lexem_is(lexems, "dir::names")) {
    lexem_t l = lexem_advance(lexems);
    lexem_delete(l);
    if (NULL == parse_pyobj_eol(lexems)) {
      print_parse_error( "Missing one newline", lexems);
      return NULL; // return -1;
    }
    while(next_lexem_is(lexems, "string")) {
      printf(" * Found names ");
      lexem_print(lexem_peek(lexems));
      printf("\n");
      l = lexem_advance(lexems);
      lexem_delete(l);
      if(NULL == parse_pyobj_eol(lexems)){
        print_parse_error( "Missing one newline", lexems);
        return NULL; // return -1;
      }
    }
    return NULL; // return 0;
  }
  // print_parse_error("Unexpected input", lexems);
  return NULL; // return -1; 
}

pyobj_t parse_pyobj_varnames (list_t *lexems) {
  printf( "Parsing varnames \n" );
  
  if ( next_lexem_is(lexems, "dir::varnames")) {
    lexem_t l = lexem_advance(lexems);
    lexem_delete(l);
    if (NULL == parse_pyobj_eol(lexems)) {
      print_parse_error( "Missing one newline", lexems);
      return NULL; // return -1;
    }
    while(next_lexem_is(lexems, "string")) {
      printf(" * Found varnames ");
      lexem_print(lexem_peek(lexems));
      printf("\n");
      l = lexem_advance(lexems);
      lexem_delete(l);
      if(NULL == parse_pyobj_eol(lexems)){
        print_parse_error( "Missing one newline", lexems);
        return NULL; // return -1;
      }
    }
    return NULL; // return 0;
  }
  // print_parse_error("Unexpected input", lexems);
  return NULL; // return -1; 
}

pyobj_t parse_pyobj_freevars (list_t *lexems) {
  printf( "Parsing freevars \n" );
  
  if ( next_lexem_is(lexems, "dir::freevars")) {
    lexem_t l = lexem_advance(lexems);
    lexem_delete(l);
    if (NULL == parse_pyobj_eol(lexems)) {
      print_parse_error( "Missing one newline", lexems);
      return NULL; // return -1;
    }
    while(next_lexem_is(lexems, "string")) {
      printf(" * Found freevars ");
      lexem_print(lexem_peek(lexems));
      printf("\n");
      l = lexem_advance(lexems);
      lexem_delete(l);
      if(NULL == parse_pyobj_eol(lexems)){
        print_parse_error( "Missing one newline", lexems);
        return NULL; // return -1;
      }
    }
    return NULL; // return 0;
  }
  // print_parse_error("Unexpected input", lexems);
  return NULL; // return -1;
}

pyobj_t parse_pyobj_cellvars (list_t *lexems) {
  printf( "Parsing cellvars \n" );
  
  if ( next_lexem_is(lexems, "dir::cellvars")) {
    lexem_t l = lexem_advance(lexems);
    lexem_delete(l);
    if (NULL == parse_pyobj_eol(lexems)) {
      print_parse_error( "Missing one newline", lexems);
      return NULL; // return -1;
    }
    while(next_lexem_is(lexems, "string")) {
      printf(" * Found cellvars ");
      lexem_print(lexem_peek(lexems));
      printf("\n");
      l = lexem_advance(lexems);
      lexem_delete(l);
      if(NULL == parse_pyobj_eol(lexems)){
        print_parse_error( "Missing one newline", lexems);
        return NULL; // return -1;
      }
    }
    return NULL; // return 0;
  }
  // print_parse_error("Unexpected input", lexems);
  return NULL; // return -1;
}

pyobj_t parse_pyobj_code (list_t *lexems) {
  printf( "Parsing code \n" );
  
  if ( next_lexem_is(lexems, "dir::text")) {
    lexem_t l = lexem_advance(lexems);
    lexem_delete(l);
    if (NULL == parse_pyobj_eol(lexems)) {
      print_parse_error( "Missing one newline", lexems);
      return NULL; // return -1;
    }
    while(NULL != parse_pyobj_assembly_line(lexems)) {
      if(NULL == parse_pyobj_eol(lexems)){
        print_parse_error( "Missing one newline", lexems);
        return NULL; // return -1;
      }
    }
    return NULL; // return 0;
  }
  print_parse_error("Missing dir::text", lexems);
  return NULL; // return -1;
}

pyobj_t parse_pyobj_assembly_line (list_t *lexems) {
  printf( "Parsing assembly-line \n" );

  if ( NULL != parse_pyobj_insn(lexems) ) {
    return NULL; // return 0;
  } else if ( NULL != parse_pyobj_source_line_no(lexems) ) {
    return NULL; // return 0;
  } else  if ( NULL != parse_pyobj_label(lexems) ) {
    return NULL; // return 0;
  }
  // print_parse_error("Unexpected input", lexems);
  return NULL; // return -1;
}

pyobj_t parse_pyobj_label (list_t *lexems) {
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
      return NULL; // return 0;
    }
    lexem_delete( l );
    print_parse_error( "Missing colon", lexems );
    return NULL; // return -1;
  }
  // print_parse_error( "Unexpected input",lexems ) ;
  return NULL; // return -1;
}

pyobj_t parse_pyobj_source_line_no (list_t *lexems) {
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
      return NULL; // return 0;
    }
    print_parse_error( "Missing decimal integer", lexems );
    return NULL; // return -1;
  }
  // print_parse_error( "Unexpected input", lexems );
  return NULL; // return -1;
}

pyobj_t parse_pyobj_insn (list_t *lexems) {
  printf ( "Parsing insn \n" );

  if( next_lexem_is( lexems , "insn::0" ) ) {
    printf( " * Found insn::0 \n" );
    lexem_t l = lexem_advance( lexems );
    lexem_delete( l );
    return NULL; // return 0;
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
      return NULL; // return 0;
    }
    print_parse_error( "Missing one argument", lexems );
    return NULL; // return -1;
  }
  // print_parse_error( "Unexpected input", lexems );
  return NULL; // return -1;   
}

pyobj_t parse_pyobj_eol (list_t *lexems) {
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
    return NULL; // return 0;
  }
  return NULL; // return -1;
}

pyobj_t parse_pyobj (list_t *lexems) {
  if(list_is_empty(*lexems)) {
    return NULL;
  }
  return NULL;
}