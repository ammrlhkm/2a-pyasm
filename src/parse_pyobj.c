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

  pyobj_t pyobj = pyobj_codeblock();

  while( 0 == parse_pyobj_eol(lexems, NULL));

  if(-1 == parse_pyobj_prologue(lexems, &pyobj)){
    pyobj_free(pyobj);
    return NULL;
  }
  if(-1 == parse_pyobj_code(lexems, &pyobj)){
    pyobj_free(pyobj);
    return NULL;
  }

  pyobj->py.codeblock->binary.trailer.firstlineno = 1;
  pyobj->py.codeblock->binary.header.magic = 0x0a0d;
  lexem_advance(lexems);   // Supprimer les commentaires "Disassembled ...."

  return pyobj; // return 0;
}

int parse_pyobj_prologue (list_t *lexems, pyobj_t *pyobj){
  // printf ("Parsing prologue\n" ) ;

  if ( -1 == parse_pyobj_set_directives(lexems, pyobj) ) {
    return -1;
  }
  if ( -1 == parse_pyobj_interned_strings(lexems, pyobj) ) {
    return -1;
  }
  if ( -1 == parse_pyobj_constants(lexems, pyobj) ) {
    return -1;
  }

  parse_pyobj_names(lexems, pyobj);
  parse_pyobj_varnames(lexems, pyobj);
  parse_pyobj_freevars(lexems, pyobj);
  parse_pyobj_cellvars(lexems, pyobj);

  return 0;
}

int parse_pyobj_set_directives (list_t *lexems, pyobj_t *pyobj){
  // printf ("Parsing set-directives\n" ) ;

  if ( -1 == parse_pyobj_set_version_pyvm(lexems, pyobj) ) {
    return -1;
  }
  if ( -1 == parse_pyobj_set_flags(lexems, pyobj) ) {
    return -1;
  }
  if ( -1 == parse_pyobj_set_filename(lexems, pyobj) ) {
    return -1;
  }
  if ( -1 == parse_pyobj_set_name(lexems, pyobj) ) {
    return -1;
  }
  if ( -1 == parse_pyobj_set_stack_size(lexems, pyobj) ) {
    return -1;
  }
  parse_pyobj_set_arg_count(lexems, pyobj);

  return 0;
}

int parse_pyobj_set_version_pyvm (list_t *lexems, pyobj_t *pyobj) {
  // printf ( "Parsing set_version-pyvm \n" );
  
  if ( next_lexem_is(lexems, "dir::set")) {
    lexem_t l = lexem_advance(lexems);
    lexem_delete(l);
    if ( next_lexem_is(lexems, "symbol") && !strcmp( lexem_get_regexp( lexem_peek(lexems)), "version_pyvm")){
      l = lexem_advance(lexems);
      lexem_delete(l);
      if ( next_lexem_is(lexems, "integer::dec")) {
        // printf(" * Found set-version-pyvm ");
        // lexem_print(lexem_peek(lexems));
        // printf("\n");
        l = lexem_advance(lexems);
        if((*pyobj)->type == PYOBJ_CODE) {
          (*pyobj)->py.codeblock->version_pyvm = (int)strtol(lexem_get_regexp(l), NULL, 0);
        }
        lexem_delete(l);
        if(-1 == parse_pyobj_eol(lexems, NULL)){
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

int parse_pyobj_set_flags (list_t *lexems, pyobj_t *pyobj){
  // printf ("Parsing set-flags \n" );

  if ( next_lexem_is ( lexems , "dir::set" ) ) {
    lexem_t l = lexem_advance( lexems );
    lexem_delete( l );
    if ( next_lexem_is ( lexems , "symbol" ) && !strcmp( lexem_get_regexp( lexem_peek(lexems)), "flags") ) {
      l = lexem_advance( lexems );
      lexem_delete( l );
      if ( next_lexem_is ( lexems , "integer::hex" ) ) {
        // printf ( " * Found set-flags " );
        // lexem_print ( lexem_peek ( lexems ) );
        // printf("\n");
        l = lexem_advance( lexems );
        if((*pyobj)->type == PYOBJ_CODE) {
          (*pyobj)->py.codeblock->header.flags = (int)strtol(lexem_get_regexp(l), NULL, 16);
        }
        lexem_delete( l );
        if(-1 == parse_pyobj_eol(lexems, NULL)){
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

int parse_pyobj_set_filename (list_t *lexems, pyobj_t *pyobj){
  // printf ("Parsing set-filename \n" );

  if ( next_lexem_is ( lexems , "dir::set" ) ) {
    lexem_t l = lexem_advance( lexems );
    lexem_delete( l );
    if ( next_lexem_is ( lexems , "symbol" ) && !strcmp( lexem_get_regexp( lexem_peek(lexems)), "filename") ) {
      l = lexem_advance( lexems );
      lexem_delete( l );
      if ( next_lexem_is ( lexems , "string" ) ) {
        // printf ( " * Found set-filename " );
        // lexem_print ( lexem_peek ( lexems ) );
        // printf("\n");
        l = lexem_advance( lexems );
        if((*pyobj)->type == PYOBJ_CODE) {
          (*pyobj)->py.codeblock->binary.trailer.filename = pyobj_string(l);
        }
        lexem_delete( l );
        if(-1 == parse_pyobj_eol(lexems, NULL)){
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

int parse_pyobj_set_name (list_t *lexems, pyobj_t *pyobj){
  // printf ("Parsing set-name \n" );

  if ( next_lexem_is ( lexems , "dir::set" ) ) {
    lexem_t l = lexem_advance( lexems );
    lexem_delete( l );
    if ( next_lexem_is ( lexems , "symbol" ) && !strcmp( lexem_get_regexp( lexem_peek(lexems)), "name") ) {
      l = lexem_advance( lexems );
      lexem_delete( l );
      if ( next_lexem_is ( lexems , "string" ) ) {
        // printf ( " * Found set-name " );
        // lexem_print ( lexem_peek ( lexems ) );
        // printf("\n");
        l = lexem_advance( lexems );
        if((*pyobj)->type == PYOBJ_CODE) {
          (*pyobj)->py.codeblock->binary.trailer.name = pyobj_string(l);
        }
        lexem_delete( l );
        if(-1 == parse_pyobj_eol(lexems, NULL)){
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

int parse_pyobj_set_stack_size (list_t *lexems, pyobj_t *pyobj){
// printf ("Parsing set-stack-size \n" );

  if ( next_lexem_is ( lexems , "dir::set" ) ) {
    lexem_t l = lexem_advance( lexems );
    lexem_delete( l );
    if ( next_lexem_is ( lexems , "symbol" )  && !strcmp( lexem_get_regexp( lexem_peek(lexems)), "stack_size")) {
      l = lexem_advance( lexems );
      lexem_delete( l );
      if ( next_lexem_is ( lexems , "integer::dec" ) ) {
        // printf ( " * Found set-stack-size " );
        // lexem_print ( lexem_peek ( lexems ) );
        // printf("\n");
        l = lexem_advance( lexems );
        if((*pyobj)->type == PYOBJ_CODE) {
          (*pyobj)->py.codeblock->header.stack_size = (int)strtol(lexem_get_regexp(l), NULL, 0);
        }
        lexem_delete( l );
        if(-1 == parse_pyobj_eol(lexems, NULL)){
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
pyobj_t parse_pyobj_set_source_size (list_t *lexems){
  // printf ("Parsing set-source-size \n" ) ;
  if ( next_lexem_is ( lexems , "dir::set" ) ) {
    lexem_t l = lexem_advance( lexems );
    lexem_delete( l );
    if ( next_lexem_is ( lexems , "symbol" ) && !strcmp( lexem_get_regexp( lexem_peek(lexems)), "source_size") ) {
      lexem_t l = lexem_advance( lexems );
    lexem_delete( l );
      if ( next_lexem_is ( lexems , "integer::dec" )) {
        // printf ( " * Found set-source-size " );
        // lexem_print ( lexem_peek ( lexems ) );
        // printf("\n");
        lexem_t l = lexem_advance( lexems );
    lexem_delete( l );
        if(-1 == parse_pyobj_eol(lexems, NULL)){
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

int parse_pyobj_set_arg_count (list_t *lexems, pyobj_t *pyobj){
  // printf ( "Parsing set_arg_count \n" ) ;
  
  if ( next_lexem_is(lexems, "dir::set")) {
    lexem_t l = lexem_advance(lexems);
    lexem_delete(l);
    if ( next_lexem_is(lexems, "symbol") && !strcmp(lexem_get_regexp(lexem_peek(lexems)), "arg_count" )) {
      l = lexem_advance(lexems);
      lexem_delete(l);
      if ( next_lexem_is(lexems, "integer::dec")) {
        // printf ( " * Found set-arg-count " );
        // lexem_print ( lexem_peek ( lexems ) );
        // printf("\n");
        l = lexem_advance(lexems);
        if((*pyobj)->type == PYOBJ_CODE) {
          (*pyobj)->py.codeblock->header.arg_count = (int)strtol(lexem_get_regexp(l), NULL, 0);
        }
        lexem_delete(l);
        if(-1 == parse_pyobj_eol(lexems, NULL)) {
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
pyobj_t parse_pyobj_set_kwonly_arg_count (list_t *lexems){
  // printf ("Parsing set-kwonly-arg-count \n" ) ;

  if ( next_lexem_is ( lexems , "dir::set" ) ) {
    lexem_t l = lexem_advance( lexems );
    lexem_delete( l );
    if ( next_lexem_is ( lexems , "kwonly_arg_count" ) ) {
    lexem_t l = lexem_advance( lexems );
    lexem_delete( l );
      if ( next_lexem_is ( lexems , "integer::dec" ) ) {
        // printf ( " * Found set-kwonly-arg-count " );
        // lexem_print ( lexem_peek ( lexems ) );
        // printf("\n");
        lexem_t l = lexem_advance( lexems );
    lexem_delete( l );
        if(-1 == parse_pyobj_eol(lexems, NULL)){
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
  // printf ( "Parsing set_posonly_arg_count \n" ) ;
    
  if ( next_lexem_is(lexems, "dir::set")) {
    lexem_advance(lexems);
    if ( next_lexem_is(lexems, "posonly_arg_count")){
      lexem_advance(lexems);
      if ( next_lexem_is(lexems, "integer::dec")){
         // printf ( " * Found set-posonly-arg-count " );
        // lexem_print ( lexem_peek ( lexems ) );
        // printf("\n");
        lexem_advance(lexems);
        if(-1 == parse_pyobj_eol(lexems, NULL)){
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

int parse_pyobj_interned_strings (list_t *lexems, pyobj_t *pyobj) {
  // printf ( "Parsing interned-strings \n" ) ;

  if ( next_lexem_is ( lexems , "dir::interned" ) ) {
    lexem_t l = lexem_advance( lexems );
    lexem_delete( l );
    if ( -1 == parse_pyobj_eol(lexems, NULL) ) {
      print_parse_error( "Missing one newline", lexems);
      return -1;
    }
    
    pyobj_t pyobj_list = pyobj_new(PYOBJ_TUPLE);
    pyobj_t pyobj_element = NULL;
    while (next_lexem_is(lexems,"string")){
      // printf(" * Found interned-strings ");
      // lexem_print(lexem_peek(lexems));
      // printf("\n");
      lexem_t l = lexem_advance ( lexems );
      pyobj_element = pyobj_string(l);
      pyobj_list = pyobj_list_add(pyobj_list, pyobj_element);
      lexem_delete ( l );
      if ( -1 == parse_pyobj_eol(lexems, NULL) ) {
        print_parse_error( "Missing one newline", lexems); 
        return -1;
      }
    }
    if((*pyobj)->type==PYOBJ_CODE) {
      (*pyobj)->py.codeblock->binary.content.interned = pyobj_list;
    }
    return 0;
  }
  print_parse_error ( "Missing dir::interned", lexems ) ;
  return -1;
}

int parse_pyobj_constants (list_t *lexems, pyobj_t *pyobj){
  // printf( "Parsing constants \n" );

  if ( next_lexem_is(lexems, "dir::consts")) {
    lexem_t l = lexem_advance(lexems);
    lexem_delete(l);
    if (-1 == parse_pyobj_eol(lexems, NULL)) {
      print_parse_error( "Missing one newline", lexems);
      return -1;
    }

    pyobj_t pyobj_list = pyobj_new(PYOBJ_TUPLE);
    pyobj_t pyobj_element = NULL;
    while(NULL != (pyobj_element = parse_pyobj_constant(lexems))) {
      pyobj_list = pyobj_list_add(pyobj_list, pyobj_element);
      if(-1 == parse_pyobj_eol(lexems, NULL)){
        print_parse_error( "Missing one newline", lexems);
        return -1;
      }
    }
    if((*pyobj)->type == PYOBJ_CODE) {
      (*pyobj)->py.codeblock->binary.content.consts = pyobj_list;
    }
    return 0;
  }
  print_parse_error("Missing dir::consts", lexems);
  return -1;
}

pyobj_t parse_pyobj_constant (list_t *lexems){
  // printf( "Parsing constant \n" );

  pyobj_t pyobj = NULL;
  if ( next_lexem_is(lexems, "integer") || next_lexem_is(lexems, "number::float") || next_lexem_is(lexems, "string") || next_lexem_is(lexems, "pycst") ) {
    // printf ( " * Found constant " );
    // lexem_print ( lexem_peek ( lexems ) );
    // printf("\n");    
    lexem_t l = lexem_advance(lexems);
    if(lexem_type(l, "integer")) {
      pyobj = pyobj_integer(l);
    } else if (lexem_type(l, "number::float")) {
      pyobj = pyobj_real(l);
    } else if (lexem_type(l, "string")) {
      pyobj = pyobj_string(l);
    } else if (lexem_type(l, "pycst")) {
      pyobj = pyobj_pycst(l);
    }
    lexem_delete(l);
    return pyobj;
  } else  if ( NULL != (pyobj = parse_pyobj_tuple(lexems)) || NULL != (pyobj = parse_pyobj_list(lexems) ) ) {
    return pyobj; // return 0;
  }
  // print_parse_error("Unexpected input", lexems);
  return NULL; // return -1;
}

pyobj_t parse_pyobj_list (list_t *lexems){
  // printf( "Parsing list \n" );

  if ( next_lexem_is(lexems, "brack::left")) {
    lexem_t l = lexem_advance(lexems);
    lexem_delete(l);

    pyobj_t pyobj_list = pyobj_new(PYOBJ_TUPLE);
    pyobj_t pyobj_element = NULL;
    while(NULL != (pyobj_element = parse_pyobj_constant(lexems))) {
      pyobj_list = pyobj_list_add(pyobj_list, pyobj_element);
    }
    
    if (next_lexem_is(lexems, "brack::right")) {
      l = lexem_advance(lexems);
      lexem_delete(l);
      return pyobj_list; // return 0;
    }
    print_parse_error("Missing brack::right", lexems);
    return NULL; // return -1;
  }
  // print_parse_error("Unexpected input", lexems);
  return NULL; // return -1;
}

pyobj_t parse_pyobj_tuple (list_t *lexems){
  // printf( "Parsing tuple \n" );

  if ( next_lexem_is(lexems, "paren::left")) {
    lexem_t l = lexem_advance(lexems);
    lexem_delete(l);

    pyobj_t pyobj_list = pyobj_new(PYOBJ_TUPLE);
    pyobj_t pyobj_element = NULL;
    while(NULL != (pyobj_element = parse_pyobj_constant(lexems))) {
      pyobj_list = pyobj_list_add(pyobj_list, pyobj_element);
    }   

    if (next_lexem_is(lexems, "paren::right")) {
      l = lexem_advance(lexems);
      lexem_delete(l);
      return pyobj_list; // return 0;
    }
    print_parse_error("Missing paren::right", lexems);
    return NULL; // return -1;
  }
  // print_parse_error("Unexpected input", lexems);
  return NULL; // return -1;
}

int parse_pyobj_names (list_t *lexems, pyobj_t *pyobj) {
  // printf( "Parsing names \n" );
  
  if ( next_lexem_is(lexems, "dir::names")) {
    lexem_t l = lexem_advance(lexems);
    lexem_delete(l);
    if (-1 == parse_pyobj_eol(lexems, NULL)) {
      print_parse_error( "Missing one newline", lexems);
      return -1;
    }

    pyobj_t pyobj_list = pyobj_new(PYOBJ_TUPLE);
    pyobj_t pyobj_element = NULL;
    while(next_lexem_is(lexems, "string")) {
      // printf(" * Found names ");
      // lexem_print(lexem_peek(lexems));
      // printf("\n");
      l = lexem_advance(lexems);
      pyobj_element = pyobj_string(l);
      pyobj_list = pyobj_list_add(pyobj_list, pyobj_element);
      lexem_delete(l);
      if(-1 == parse_pyobj_eol(lexems, NULL)){
        print_parse_error( "Missing one newline", lexems);
        return -1;
      }
    }
    if((*pyobj)->type == PYOBJ_CODE) {
      (*pyobj)->py.codeblock->binary.content.names = pyobj_list;
    }
    return 0;
  }
  // print_parse_error("Unexpected input", lexems);
  return -1; 
}

int parse_pyobj_varnames (list_t *lexems, pyobj_t *pyobj) {
  // printf( "Parsing varnames \n" );
  
  if ( next_lexem_is(lexems, "dir::varnames")) {
    lexem_t l = lexem_advance(lexems);
    lexem_delete(l);
    if (-1 == parse_pyobj_eol(lexems, NULL)) {
      print_parse_error( "Missing one newline", lexems);
      return -1;
    }

    pyobj_t pyobj_list = pyobj_new(PYOBJ_TUPLE);
    pyobj_t pyobj_element = NULL;
    while(next_lexem_is(lexems, "string")) {
      // printf(" * Found varnames ");
      // lexem_print(lexem_peek(lexems));
      // printf("\n");
      l = lexem_advance(lexems);
      pyobj_element = pyobj_string(l);
      pyobj_list = pyobj_list_add(pyobj_list, pyobj_element);
      lexem_delete(l);
      if(-1 == parse_pyobj_eol(lexems, NULL)){
        print_parse_error( "Missing one newline", lexems);
        return -1;
      }
    }
    if((*pyobj)->type == PYOBJ_CODE) {
      (*pyobj)->py.codeblock->binary.content.varnames = pyobj_list;
    }
    return 0;
  }
  pyobj_t pyobj_list = pyobj_new(PYOBJ_TUPLE);
  if((*pyobj)->type == PYOBJ_CODE) {
    (*pyobj)->py.codeblock->binary.content.varnames = pyobj_list;
  }  
  // print_parse_error("Unexpected input", lexems);
  return -1; 
}

int parse_pyobj_freevars (list_t *lexems, pyobj_t *pyobj) {
  // printf( "Parsing freevars \n" );
  
  if ( next_lexem_is(lexems, "dir::freevars")) {
    lexem_t l = lexem_advance(lexems);
    lexem_delete(l);
    if (-1 == parse_pyobj_eol(lexems, NULL)) {
      print_parse_error( "Missing one newline", lexems);
      return -1;
    }

    pyobj_t pyobj_list = pyobj_new(PYOBJ_TUPLE);
    pyobj_t pyobj_element = NULL;
    while(next_lexem_is(lexems, "string")) {
      // printf(" * Found freevars ");
      // lexem_print(lexem_peek(lexems));
      // printf("\n");
      l = lexem_advance(lexems);
      pyobj_element = pyobj_string(l);
      pyobj_list = pyobj_list_add(pyobj_list, pyobj_element);
      lexem_delete(l);
      if(-1 == parse_pyobj_eol(lexems, NULL)){
        print_parse_error( "Missing one newline", lexems);
        return -1;
      }
    }
    if((*pyobj)->type == PYOBJ_CODE) {
      (*pyobj)->py.codeblock->binary.content.freevars = pyobj_list;
    }
    return 0;
  }
  pyobj_t pyobj_list = pyobj_new(PYOBJ_TUPLE);
  if((*pyobj)->type == PYOBJ_CODE) {
    (*pyobj)->py.codeblock->binary.content.freevars = pyobj_list;
  }
  // print_parse_error("Unexpected input", lexems);
  return -1;
}

int parse_pyobj_cellvars (list_t *lexems, pyobj_t *pyobj) {
  // printf( "Parsing cellvars \n" );
  
  if ( next_lexem_is(lexems, "dir::cellvars")) {
    lexem_t l = lexem_advance(lexems);
    lexem_delete(l);
    if (-1 == parse_pyobj_eol(lexems, NULL)) {
      print_parse_error( "Missing one newline", lexems);
      return -1;
    }

    pyobj_t pyobj_list = pyobj_new(PYOBJ_TUPLE);
    pyobj_t pyobj_element = NULL;
    while(next_lexem_is(lexems, "string")) {
      // printf(" * Found cellvars ");
      // lexem_print(lexem_peek(lexems));
      // printf("\n");
      l = lexem_advance(lexems);
      pyobj_element = pyobj_string(l);
      pyobj_list = pyobj_list_add(pyobj_list, pyobj_element);
      lexem_delete(l);
      if(-1 == parse_pyobj_eol(lexems, NULL)){
        print_parse_error( "Missing one newline", lexems);
        return -1;
      }
    }
    if((*pyobj)->type == PYOBJ_CODE) {
      (*pyobj)->py.codeblock->binary.content.cellvars = pyobj_list;
    }
    return 0;
  }
  pyobj_t pyobj_list = pyobj_new(PYOBJ_TUPLE);
  if((*pyobj)->type == PYOBJ_CODE) {
    (*pyobj)->py.codeblock->binary.content.cellvars = pyobj_list;
  }
  // print_parse_error("Unexpected input", lexems);
  return -1;
}

int parse_pyobj_code (list_t *lexems, pyobj_t *pyobj) {
  // printf( "Parsing code \n" );
  
  int s = 0;
  queue_t list_lexem = list_new();
  if ( next_lexem_is(lexems, "dir::text")) {
    lexem_t l = lexem_advance(lexems);
    list_lexem = enqueue(list_lexem, l);
    // lexem_delete(l);
    if (-1 == parse_pyobj_eol(lexems, &list_lexem)) {
      print_parse_error( "Missing one newline", lexems);
      return -1;
    }

    while (s == 0){
      switch (parse_pyobj_assembly_line(lexems, &list_lexem)) {
        case -1 :
          s=-1;
          break; // sort du switch et du while et renvoie 0, car on a fini la boucle: (<assembly_line><eol>)*
        case 1 :
          s=1;
          list_delete(queue_to_list(list_lexem), lexem_delete);
          return -1; // erreur, car le 1 traduit un <eol> mais sans <assembly-code>: c'est érroné au vu de la définition (<assembly_line><eol>)*
        case 0 :
          if(-1 == parse_pyobj_eol(lexems, &list_lexem)){
            print_parse_error( "Missing one newline", lexems);
            list_delete(queue_to_list(list_lexem), lexem_delete);
            return -1; // erreur, dans ce cas on a <assembly-code> mais sans <eol>: c'est érroné au vu de la définition (<assembly_line><eol>)*
          }
          break; // existence d'un (<assembly_line><eol>), on repart dans la boucle while pour vérifier s'il y en a d'autres (car *)
      }
    }
    if((*pyobj)->type == PYOBJ_CODE) {
      list_t list_lexem_pyobj = queue_to_list(list_lexem);
      pyobj_t pyobj_new = pyobj_lexem(list_lexem_pyobj);
      (*pyobj)->py.codeblock->binary.trailer.lnotab = pyobj_new; 
      pyobj_new->refcount++;
      (*pyobj)->py.codeblock->binary.content.bytecode = pyobj_new;
    }
    return 0;
  }
  print_parse_error("Missing dir::text", lexems);
  return -1;
}

int parse_pyobj_assembly_line (list_t *lexems, queue_t *list_lexem) {
  // printf( "Parsing assembly-line \n" );

  // Afin de garantir le bon fonctionnement du parsing du code, on a distingué 2 cas d'erreurs:
  // -1: erreur car il n'y a pas le type attendu dans le lexeme utile en argument du parsing
  // 1: erreur car il y a le bon type de lexeme, mais mal utilisé (grammaire invalide)
  // Et 0 lorsque c'est le bon type de lexeme dans le parsing, avec une grammaire correcte

  switch ( parse_pyobj_insn(lexems, list_lexem) ) {
    case 0 :
      return 0;
    case 1 :
      return 1;
    case -1 :
      break;
  }
  switch ( parse_pyobj_source_line_no(lexems, list_lexem) ) {
    case 0 :
      return 0;
    case 1 :
      return 1;
    case -1 :
      break;
  }
  switch ( parse_pyobj_label(lexems, list_lexem) ) {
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

int parse_pyobj_label (list_t *lexems, queue_t *list_lexem) {
  // printf ( "Parsing label \n" ) ;

  if ( next_lexem_is ( lexems , "symbol" ) ) {
    lexem_t l = lexem_advance( lexems );
    *list_lexem = enqueue(*list_lexem, l);

    if ( next_lexem_is ( lexems , "colon" ) ) {
      // printf ( " * Found label " );
      // lexem_print( l );
      // printf("\n");
      // lexem_delete( l );
      l = lexem_advance( lexems );
      // *list_lexem = enqueue(*list_lexem, l);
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

int parse_pyobj_source_line_no (list_t *lexems, queue_t *list_lexem) {
  // printf ("Parsing source-line-no \n" ) ;

  if ( next_lexem_is ( lexems , "dir::line" ) ) {
    lexem_t l = lexem_advance( lexems );
    *list_lexem = enqueue(*list_lexem, l);
    // lexem_delete( l );

    if ( next_lexem_is ( lexems , "integer::dec" ) ) {
      // printf ( " * Found source-line-no " );
      // lexem_print ( lexem_peek ( lexems ) );
      // printf("\n");
      l = lexem_advance( lexems );
      *list_lexem = enqueue(*list_lexem, l);
      // lexem_delete( l );
      return 0;
    }
    print_parse_error( "Missing decimal integer", lexems );
    return 1;
  }
  // print_parse_error( "Unexpected input", lexems );
  return -1;
}

int parse_pyobj_insn (list_t *lexems, queue_t *list_lexem) {
  // printf ( "Parsing insn \n" );

  if( next_lexem_is( lexems , "insn::0" ) ) {
    // printf( " * Found insn::0 \n" );
    lexem_t l = lexem_advance( lexems );
    *list_lexem = enqueue(*list_lexem, l);
    // lexem_delete( l );
    return 0;
  }
  
  if( next_lexem_is( lexems , "insn::1" ) ) {
    lexem_t l = lexem_advance( lexems );
    *list_lexem = enqueue(*list_lexem, l);
    // lexem_delete( l );
    if ( next_lexem_is( lexems , "integer::dec" ) || next_lexem_is ( lexems , "symbol" ) ) {
      // printf(" * Found insn::1 ");
      // lexem_print( lexem_peek( lexems ) );
      // printf("\n");
      l = lexem_advance( lexems );
      *list_lexem = enqueue(*list_lexem, l);
      // lexem_delete( l );
      return 0;
    }
    print_parse_error( "Missing one argument", lexems );
    return 1;
  }
  // print_parse_error( "Unexpected input", lexems );
  return -1;   
}

int parse_pyobj_eol (list_t *lexems, queue_t *list_lexem) {
	// printf( "Parsing eol\n" );

  if(next_lexem_is( lexems, "newline" )) {
    // printf( " * Found eol " );
    // lexem_print( lexem_peek( lexems ) );
    lexem_t l = lexem_advance( lexems );
    if(NULL != list_lexem) *list_lexem = enqueue(*list_lexem, l);
    else lexem_delete( l );
  	while( next_lexem_is( lexems, "newline" ) ) {
      l = lexem_advance( lexems );
      if(NULL != list_lexem) *list_lexem = enqueue(*list_lexem, l);
      else lexem_delete( l );
    }
    return 0;
  }
  return -1;
}

pyobj_t parse (list_t *lexems) {
  if(list_is_empty(*lexems)) {
    return NULL;
  }
  pyobj_t pyobj = parse_pyobj_pys(lexems);
  if(NULL == pyobj) {
    print_parse_error("Error while parsing pyobj", lexems);
  }
  return pyobj;
}