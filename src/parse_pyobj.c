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

  lexem_advance(lexems);   // Supprimer les commentaires "Disassembled ...."

  return pyobj; // return 0;
}

int parse_pyobj_prologue (list_t *lexems, pyobj_t *pyobj){
  printf ("Parsing prologue\n" ) ;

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
  printf ("Parsing set-directives\n" ) ;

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
  printf ( "Parsing interned-strings \n" ) ;

  if ( next_lexem_is ( lexems , "dir::interned" ) ) {
    lexem_t l = lexem_advance( lexems );
    lexem_delete( l );
    if ( -1 == parse_pyobj_eol(lexems, NULL) ) {
      print_parse_error( "Missing one newline", lexems);
      return -1;
    }
    
    pyobj_t pyobj_list = pyobj_new(PYOBJ_LIST);
    pyobj_t pyobj_element = NULL;
    while (next_lexem_is(lexems,"string")){
      printf(" * Found interned-strings ");
      lexem_print(lexem_peek(lexems));
      printf("\n");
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
  printf( "Parsing constants \n" );

  if ( next_lexem_is(lexems, "dir::consts")) {
    lexem_t l = lexem_advance(lexems);
    lexem_delete(l);
    if (-1 == parse_pyobj_eol(lexems, NULL)) {
      print_parse_error( "Missing one newline", lexems);
      return -1;
    }

    pyobj_t pyobj_list = pyobj_new(PYOBJ_LIST);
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
  printf( "Parsing constant \n" );

  pyobj_t pyobj = NULL;
  if ( next_lexem_is(lexems, "integer") || next_lexem_is(lexems, "number::float") || next_lexem_is(lexems, "string") || next_lexem_is(lexems, "pycst") ) {
    printf ( " * Found constant " );
    lexem_print ( lexem_peek ( lexems ) );
    printf("\n");    
    lexem_t l = lexem_advance(lexems);
    if(lexem_type(l, "integer")) {
      pyobj = pyobj_integer(l);
    } else if (lexem_type(l, "number::float")) {
      pyobj = pyobj_real(l);
    } else if (lexem_type(l, "string")) {
      pyobj = pyobj_string(l);
    } else if (lexem_type(l, "pycst")) {
      pyobj = pyobj_string(l);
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
  printf( "Parsing list \n" );

  if ( next_lexem_is(lexems, "brack::left")) {
    lexem_t l = lexem_advance(lexems);
    lexem_delete(l);

    pyobj_t pyobj_list = pyobj_new(PYOBJ_LIST);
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
  printf( "Parsing tuple \n" );

  if ( next_lexem_is(lexems, "paren::left")) {
    lexem_t l = lexem_advance(lexems);
    lexem_delete(l);

    pyobj_t pyobj_list = pyobj_new(PYOBJ_LIST);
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
  printf( "Parsing names \n" );
  
  if ( next_lexem_is(lexems, "dir::names")) {
    lexem_t l = lexem_advance(lexems);
    lexem_delete(l);
    if (-1 == parse_pyobj_eol(lexems, NULL)) {
      print_parse_error( "Missing one newline", lexems);
      return -1;
    }

    pyobj_t pyobj_list = pyobj_new(PYOBJ_LIST);
    pyobj_t pyobj_element = NULL;
    while(next_lexem_is(lexems, "string")) {
      printf(" * Found names ");
      lexem_print(lexem_peek(lexems));
      printf("\n");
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
  printf( "Parsing varnames \n" );
  
  if ( next_lexem_is(lexems, "dir::varnames")) {
    lexem_t l = lexem_advance(lexems);
    lexem_delete(l);
    if (-1 == parse_pyobj_eol(lexems, NULL)) {
      print_parse_error( "Missing one newline", lexems);
      return -1;
    }

    pyobj_t pyobj_list = pyobj_new(PYOBJ_LIST);
    pyobj_t pyobj_element = NULL;
    while(next_lexem_is(lexems, "string")) {
      printf(" * Found varnames ");
      lexem_print(lexem_peek(lexems));
      printf("\n");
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
  // print_parse_error("Unexpected input", lexems);
  return -1; 
}

int parse_pyobj_freevars (list_t *lexems, pyobj_t *pyobj) {
  printf( "Parsing freevars \n" );
  
  if ( next_lexem_is(lexems, "dir::freevars")) {
    lexem_t l = lexem_advance(lexems);
    lexem_delete(l);
    if (-1 == parse_pyobj_eol(lexems, NULL)) {
      print_parse_error( "Missing one newline", lexems);
      return -1;
    }

    pyobj_t pyobj_list = pyobj_new(PYOBJ_LIST);
    pyobj_t pyobj_element = NULL;
    while(next_lexem_is(lexems, "string")) {
      printf(" * Found freevars ");
      lexem_print(lexem_peek(lexems));
      printf("\n");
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
  // print_parse_error("Unexpected input", lexems);
  return -1;
}

int parse_pyobj_cellvars (list_t *lexems, pyobj_t *pyobj) {
  printf( "Parsing cellvars \n" );
  
  if ( next_lexem_is(lexems, "dir::cellvars")) {
    lexem_t l = lexem_advance(lexems);
    lexem_delete(l);
    if (-1 == parse_pyobj_eol(lexems, NULL)) {
      print_parse_error( "Missing one newline", lexems);
      return -1;
    }

    pyobj_t pyobj_list = pyobj_new(PYOBJ_LIST);
    pyobj_t pyobj_element = NULL;
    while(next_lexem_is(lexems, "string")) {
      printf(" * Found cellvars ");
      lexem_print(lexem_peek(lexems));
      printf("\n");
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
  // print_parse_error("Unexpected input", lexems);
  return -1;
}

int parse_pyobj_code (list_t *lexems, pyobj_t *pyobj) {
  printf( "Parsing code \n" );
  
  queue_t list_lexem = list_new();
  if ( next_lexem_is(lexems, "dir::text")) {
    lexem_t l = lexem_advance(lexems);
    list_lexem = enqueue(list_lexem, l);
    // lexem_delete(l);
    if (-1 == parse_pyobj_eol(lexems, &list_lexem)) {
      print_parse_error( "Missing one newline", lexems);
      return -1;
    }

    while(0 == parse_pyobj_assembly_line(lexems, &list_lexem)) {
      if(-1 == parse_pyobj_eol(lexems, &list_lexem)){
        print_parse_error( "Missing one newline", lexems);
        list_delete(queue_to_list(list_lexem), lexem_delete);
        return -1;
      }
    }
    if((*pyobj)->type == PYOBJ_CODE) {
      (*pyobj)->py.codeblock->binary.content.bytecode = pyobj_lexem(queue_to_list(list_lexem));
    }
    return 0;
  }
  print_parse_error("Missing dir::text", lexems);
  return -1;
}

int parse_pyobj_assembly_line (list_t *lexems, queue_t *list_lexem) {
  printf( "Parsing assembly-line \n" );

  if ( 0 == parse_pyobj_insn(lexems, list_lexem) ) {
    return 0;
  } else if ( 0 == parse_pyobj_source_line_no(lexems, list_lexem) ) {
    return 0;
  } else  if ( 0 == parse_pyobj_label(lexems, list_lexem) ) {
    return 0;
  }
  // print_parse_error("Unexpected input", lexems);
  return -1;
}

int parse_pyobj_label (list_t *lexems, queue_t *list_lexem) {
  printf ( "Parsing label \n" ) ;

  if ( next_lexem_is ( lexems , "symbol" ) ) {
    lexem_t l = lexem_advance( lexems );
    *list_lexem = enqueue(*list_lexem, l);

    if ( next_lexem_is ( lexems , "colon" ) ) {
      printf ( " * Found label " );
      lexem_print( l );
      printf("\n");
      // lexem_delete( l );
      l = lexem_advance( lexems );
      // *list_lexem = enqueue(*list_lexem, l);
      lexem_delete( l );
      return 0;
    }
    lexem_delete( l );
    print_parse_error( "Missing colon", lexems );
    return -1;
  }
  // print_parse_error( "Unexpected input",lexems ) ;
  return -1;
}

int parse_pyobj_source_line_no (list_t *lexems, queue_t *list_lexem) {
  printf ("Parsing source-line-no \n" ) ;

  if ( next_lexem_is ( lexems , "dir::line" ) ) {
    lexem_t l = lexem_advance( lexems );
    *list_lexem = enqueue(*list_lexem, l);
    // lexem_delete( l );

    if ( next_lexem_is ( lexems , "integer::dec" ) ) {
      printf ( " * Found source-line-no " );
      lexem_print ( lexem_peek ( lexems ) );
      printf("\n");
      l = lexem_advance( lexems );
      *list_lexem = enqueue(*list_lexem, l);
      // lexem_delete( l );
      return 0;
    }
    print_parse_error( "Missing decimal integer", lexems );
    return -1;
  }
  // print_parse_error( "Unexpected input", lexems );
  return -1;
}

int parse_pyobj_insn (list_t *lexems, queue_t *list_lexem) {
  printf ( "Parsing insn \n" );

  if( next_lexem_is( lexems , "insn::0" ) ) {
    printf( " * Found insn::0 \n" );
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
      printf(" * Found insn::1 ");
      lexem_print( lexem_peek( lexems ) );
      printf("\n");
      l = lexem_advance( lexems );
      *list_lexem = enqueue(*list_lexem, l);
      // lexem_delete( l );
      return 0;
    }
    print_parse_error( "Missing one argument", lexems );
    return -1;
  }
  // print_parse_error( "Unexpected input", lexems );
  return -1;   
}

int parse_pyobj_eol (list_t *lexems, list_t *list_lexem) {
	printf( "Parsing eol\n" );

  if(next_lexem_is( lexems, "newline" )) {
    printf( " * Found eol " );
    lexem_print( lexem_peek( lexems ) );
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

void print_code(py_codeblock* code) {

    printf("Version VM Python:%d\n",code->version_pyvm);
    printf("Header:\n");
    printf("Nombre d'arguments: %d\n",code->header.arg_count);
    printf("Nombre de variables locales: %d\n",code->header.local_count);
    printf("Taille de la pile: %d\n",code->header.stack_size);
    printf("Drapeaux: %d\n",code->header.flags);
    printf("Content:\n");
    printf("Chaînes internées:\n");
    print_pys_file(code->binary.content.interned);
    printf("Code source:\n");
    print_pys_file(code->binary.content.bytecode);
    printf("Constantes:\n");
    print_pys_file(code->binary.content.consts);
    printf("Noms:\n");
    print_pys_file(code->binary.content.names);
    printf("Noms de variables:\n");
    print_pys_file(code->binary.content.varnames);
    printf("Variables libres:\n");
    print_pys_file(code->binary.content.freevars);
    printf("Variables locales:\n");
    print_pys_file(code->binary.content.cellvars);
    printf("Trailer:\n");
    printf("Nom du fichier:\n");
    print_pys_file(code->binary.trailer.filename);
    printf("Nom de la fonction:\n");
    print_pys_file(code->binary.trailer.name);
    printf("Numéro de la premiere ligne: %d\n",code->binary.trailer.firstlineno);
    printf("lnotab:\n");
    print_pys_file(code->binary.trailer.lnotab);

    return;
}

void print_pys_file (pyobj_t file_pys) {
  
    assert(file_pys != NULL);
    printf("|_%s",file_pys->type);
    int i=0;

    switch(file_pys->type) {
            case PYOBJ_NULL :
                printf(": NULL\n");
                break;
            case PYOBJ_NONE :
                printf(": None\n");
                break;
            case PYOBJ_FALSE :
                printf(": False\n");
                break;
            case PYOBJ_TRUE :
                printf(": True\n");
                break;
            case PYOBJ_INT :
                printf(": %d\n",file_pys->py.number.integer);
                break;
            case PYOBJ_INT64 :
                printf(": %d\n",file_pys->py.number.integer64);
                break;
            case PYOBJ_FLOAT :
                printf(": %f\n",file_pys->py.number.real);
                break;
            case PYOBJ_BINARY_FLOAT :
                printf("\n");
                break;
            case PYOBJ_COMPLEX :
                printf(": %f + i(%f)\n",file_pys->py.number.complex.real,file_pys->py.number.complex.imag);
                break;
            case PYOBJ_BINARY_COMPLEX :
                break;
            case PYOBJ_STRING :
                printf(": \"%s\" (%d characters)\n",file_pys->py.string.buffer,file_pys->py.string.length);
                break;
            case PYOBJ_STRINGREF :
                printf("\n");
                break;
            case PYOBJ_TUPLE :
                printf(": (\n");
                while(i<(file_pys->py.list.size)){
                    printf("\t");
                    print_pys_file(file_pys->py.list.value[i]);
                    i++;
                }
                printf(")\n");
                break;
            case PYOBJ_LIST :
                printf(": [");
                while(i<(file_pys->py.list.size)){
                    print_pys_file(file_pys->py.list.value[i]);
                    i++;
                }
                printf("]\n");
                break;
            case PYOBJ_DICT :
                printf(": {");
                while(i<(file_pys->py.list.size)){
                    print_pys_file(file_pys->py.list.value[i]);
                    i++;
                }
                printf("}\n");
                break;
            case PYOBJ_SET :
                printf(": <");
                while(i<(file_pys->py.list.size)){
                    print_pys_file(file_pys->py.list.value[i]);
                    i++;
                }
                printf(">\n");
                break;
            case PYOBJ_STOP_ITER :
                printf("\n");
                break;
            case PYOBJ_ELLIPSIS :
                printf("\n");
                break;
            case PYOBJ_LONG :
                printf("\n");
                break;
            case PYOBJ_UNICODE :
                printf("\n");
                break;
            case PTOBJ_INTERNED :
                printf("\n");
                break;
            case PYOBJ_UNKNOWN :
                list_print(file_pys->py.lexem,lexem_print);
                printf("\n");
                break;
            case PYOBJ_FROZENSET :
                printf("\n");
                break;
            case PYOBJ_CODE :
                print_code(file_pys->py.codeblock);
                break;
    }
    return;
}