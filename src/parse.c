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
  while( 0== parse_eol(lexems));
  if(-1 == parse_prologue(lexems)){
    return-1;
  }
  if(-1 == parse_code(lexems)){
    return -1;
  }
  return 0;
}

// ⟨prologue⟩ : := ⟨set-directives⟩ ⟨interned-strings⟩ ⟨constants⟩ [⟨names⟩] [⟨varnames⟩] [⟨freevars⟩] [⟨cellvars⟩]
int parse_prologue (list_t *lexems){
    printf (" Parsing prologue\n " ) ;

    if ( -1 == parse_set_directives(lexems) ) {
        return -1;
    }

    if ( -1 == parse_interned_strings(lexems) ) {
        return -1;
    }

    if ( -1 == parse_constants(lexems) ) {
        return -1;
    }

    if (parse_names(lexems) );
    if (parse_varnames(lexems) );
    if (parse_freevars(lexems) ) ;
    if (parse_cellvars(lexems) );

    return 0;
}


// ⟨set-directives⟩ : := ⟨set-version-pyvm⟩ ⟨set-flags⟩ ⟨set-filename⟩ ⟨set-name⟩ [⟨set-source-size⟩] ⟨set-stack-size⟩ ⟨set-arg-count⟩ [set-kwonly-arg-count] [set-posonly-arg-count]
int parse_set_directives (list_t *lexems){
     printf (" Parsing set-directives\n " ) ;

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
    if ( -1 == parse_set_arg_count(lexems) ) {
        return -1;
    }
    return 0;
}

int parse_set_version_pyvm (list_t *lexems) {
  printf ( " Parsing set_version-pyvm \n " ) ;
  
  if ( next_lexem_is(lexems, "dir::set")) {
    lexem_advance(lexems);
    if ( next_lexem_is(lexems, "symbol") && !strcmp( lexem_get_regexp( lexem_peek(lexems)), "version_pyvm")){
      lexem_advance(lexems);
      if ( next_lexem_is(lexems, "integer::dec")){
        lexem_advance(lexems);
        if(-1 == parse_eol(lexems)){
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
  print_parse_error("Unexpected input", lexems);
  return -1;
}   

// ⟨set-flags⟩ : := {‘dir::set’} {‘blank’} {‘flags’} {‘blank’} {‘integer::hex’} ⟨eol⟩
int parse_set_flags (list_t *lexems){
printf (" Parsing set-flags \n " ) ;

    if ( next_lexem_is ( lexems , "dir::set" ) ) {
        lexem_advance ( lexems );

        if ( next_lexem_is ( lexems , "flags" ) ) {
            lexem_advance ( lexems );

            if ( next_lexem_is ( lexems , "integer::hex" ) && !strcmp( lexem_get_regexp( lexem_peek(lexems)), "flags")) {
                printf ( " * Found set-flags " );
                lexem_print ( lexem_peek ( lexems ) );
                printf("\n");
                lexem_advance ( lexems );
                    if(-1 == parse_eol(lexems)){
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
    print_parse_error( "Unexpected input", lexems );
    return -1;   
}

// ⟨set-filename⟩ : := {‘dir::set’} {‘blank’} {‘filename’} {‘blank’} {‘string’} ⟨eol⟩
int parse_set_filename (list_t *lexems){
    printf (" Parsing set-filename \n " ) ;

    if ( next_lexem_is ( lexems , "dir::set" ) ) {
        lexem_advance ( lexems );

        if ( next_lexem_is ( lexems , "filename" ) ) {
            lexem_advance ( lexems );

            if ( next_lexem_is ( lexems , "string" )&& !strcmp( lexem_get_regexp( lexem_peek(lexems)), "filname") ) {
                printf ( " * Found set-filename " );
                lexem_print ( lexem_peek ( lexems ) );
                printf("\n");
                lexem_advance ( lexems );
                    if(-1 == parse_eol(lexems)){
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
    print_parse_error( "Unexpected input", lexems );
    return -1;   

}
// ⟨set-name⟩ : := {‘dir::set’} {‘blank’} {‘name’} {‘blank’} {‘string’} ⟨eol⟩
int parse_set_name (list_t *lexems){
    printf (" Parsing set-name \n " ) ;

    if ( next_lexem_is ( lexems , "dir::set" ) ) {
        lexem_advance ( lexems );

        if ( next_lexem_is ( lexems , "name" ) ) {
            lexem_advance ( lexems );

            if ( next_lexem_is ( lexems , "string" )&& !strcmp( lexem_get_regexp( lexem_peek(lexems)), "name") ) {
                printf ( " * Found set-name " );
                lexem_print ( lexem_peek ( lexems ) );
                printf("\n");
                lexem_advance ( lexems );
                    if(-1 == parse_eol(lexems)){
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
    print_parse_error( "Unexpected input", lexems );
    return -1;   
}
// ⟨set-source-size⟩ : := {‘dir::set’} {‘blank’} {‘source_size’} {‘blank’} {‘integer::dec’} ⟨eol⟩
int parse_set_source_size (list_t *lexems){
    printf (" Parsing set-source-size \n " ) ;
    if ( next_lexem_is ( lexems , "dir::set" ) ) {
        lexem_advance ( lexems );

        if ( next_lexem_is ( lexems , "source_size" ) ) {
            lexem_advance ( lexems );

            if ( next_lexem_is ( lexems , "integer::dec" ) && !strcmp( lexem_get_regexp( lexem_peek(lexems)), "source_size")) {
                printf ( " * Found set-source-size " );
                lexem_print ( lexem_peek ( lexems ) );
                printf("\n");
                lexem_advance ( lexems );
                    if(-1 == parse_eol(lexems)){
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

}

// ⟨set-stack-size⟩ : := {‘dir::set’} {‘blank’} {‘stack_size’} {‘blank’} {‘integer::dec’} ⟨eol⟩
int parse_set_stack_size (list_t *lexems){
printf (" Parsing set-stack-size \n " ) ;

    if ( next_lexem_is ( lexems , "dir::set" ) ) {
        lexem_advance ( lexems );

        if ( next_lexem_is ( lexems , "stack_size" ) ) {
            lexem_advance ( lexems );

            if ( next_lexem_is ( lexems , "integer::dec" ) && !strcmp( lexem_get_regexp( lexem_peek(lexems)), "stack_size")) {
                printf ( " * Found set-stack-size " );
                lexem_print ( lexem_peek ( lexems ) );
                printf("\n");
                lexem_advance ( lexems );
                    if(-1 == parse_eol(lexems)){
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
    print_parse_error( "Unexpected input", lexems );
    return -1;   
}

/* Directive specific to Python 3.x
int parse_set_source_size (list_t *lexems) {
  return 0;
} */


int parse_set_arg_count (list_t *lexems) {
  printf ( " Parsing set_arg_count \n " ) ;
  
  if ( next_lexem_is(lexems, "dir::set")) {
    lexem_advance(lexems);
    if ( next_lexem_is(lexems, "symbol") && !strcmp(lexem_get_regexp(lexem_peek(lexems)), "arg_count" )) {
      lexem_advance(lexems);
      if ( next_lexem_is(lexems, "integer::dec")) {
        printf ( " * Found set-arg-count " );
        lexem_print ( lexem_peek ( lexems ) );
        printf("\n");
        lexem_advance(lexems);
        if(-1 == parse_eol(lexems)) {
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
  print_parse_error("Unexpected input", lexems);
  return -1;
}

/* Directive specific to Python 3.x
int parse_set_kwonly_arg_count (list_t *lexems){
  printf (" Parsing set-kwonly-arg-count \n " ) ;

  if ( next_lexem_is ( lexems , "dir::set" ) ) {
    lexem_advance ( lexems );
    if ( next_lexem_is ( lexems , "kwonly_arg_count" ) ) {
    lexem_advance ( lexems );
      if ( next_lexem_is ( lexems , "integer::dec" ) ) {
        printf ( " * Found set-kwonly-arg-count " );
        lexem_print ( lexem_peek ( lexems ) );
        printf("\n");
        lexem_advance ( lexems );
        if(-1 == parse_eol(lexems)){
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
  printf ( " Parsing set_posonly_arg_count \n " ) ;
    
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
  printf ( " Parsing interned-strings \n " ) ;

  if ( next_lexem_is ( lexems , "dir::interned" ) ) {
    lexem_advance ( lexems );
    if ( -1 == parse_eol ( lexems ) ) {
      return -1;
    }

    while (next_lexem_is(lexems,"string")){
      lexem_advance ( lexems ) ;
      if ( 1 == parse_eol ( lexems ) ) {
        return -1;
      }
    }
    return 0;
  }
  print_parse_error ( "Unexpected input", lexems ) ;
  return -1;
}

int parse_constants (list_t *lexems){
  printf( " Parsing constants \n " );

  if ( next_lexem_is(lexems, "dir::consts")) {
    lexem_advance(lexems);
    if (-1 == parse_eol(lexems)) {
      return -1;
    }

    while(0 == parse_constant(lexems)) {
      if(-1 == parse_eol(lexems)){
        return -1;
      }
    }
    return 0;
  }
  print_parse_error("Unexpected input", lexems);
  return -1;
}

int parse_constant (list_t *lexems){
  printf( " Parsing constant \n " );

  if ( next_lexem_is(lexems, "integer") ) {
    lexem_advance(lexems);
    return 0;
  } else if ( next_lexem_is(lexems, "float") ) {
    lexem_advance(lexems);
    return 0;
  } else if ( next_lexem_is(lexems, "string") ) {
    lexem_advance(lexems);
    return 0;
  } else if ( next_lexem_is(lexems, "pycst") ) {
    lexem_advance(lexems);
    return 0;
  } else  if ( 0 == parse_tuple(lexems) ) {
    return 0;
  }
  print_parse_error("Unexpected input", lexems);
  return -1;
}

int parse_list (list_t *lexems){
  printf( " Parsing list \n " );

  if ( next_lexem_is(lexems, "brack::left")) {
      lexem_advance(lexems);
      while(0 == parse_constant(lexems));
      
      if (next_lexem_is(lexems, "brack::right")) {
          lexem_advance(lexems);
          return 0;
      }
      print_parse_error("Missing brack::right", lexems);
      return -1;
  }
  print_parse_error("Unexpected input", lexems);
  return -1;
}

int parse_tuple (list_t *lexems){
  printf( " Parsing tuple \n " );

  if ( next_lexem_is(lexems, "paren::left")) {
      lexem_advance(lexems);
      while(0 == parse_constant(lexems));     

      if (next_lexem_is(lexems, "paren::right")) {
          lexem_advance(lexems);
          return 0;
      }
      print_parse_error("Missing paren::right", lexems);
      return -1;
  }
  print_parse_error("Unexpected input", lexems);
  return -1;
}

int parse_names (list_t *lexems) {
  printf( " Parsing names \n " );
  
  if ( next_lexem_is(lexems, "dir::names")) {
    lexem_advance(lexems);
    if (-1 == parse_eol(lexems)) {
      return -1;
    }
    while(next_lexem_is(lexems, "string")) {
      lexem_advance(lexems);
      if(-1 == parse_eol(lexems)){
        return -1;
      }
    }
    return 0;
  }
  print_parse_error("Unexpected input", lexems);
  return -1;
}
int parse_varnames (list_t *lexems) {
    printf( " Parsing varnames \n " );
  
  if ( next_lexem_is(lexems, "dir::varnames")) {
    lexem_advance(lexems);
    if (-1 == parse_eol(lexems)) {
      return -1;
    }
    while(next_lexem_is(lexems, "string")) {
      lexem_advance(lexems);
      if(-1 == parse_eol(lexems)){
        return -1;
      }
      return 0;
    }
  }
  print_parse_error("Unexpected input", lexems);
  return -1; 
}

int parse_freevars (list_t *lexems) {
  printf( " Parsing freevars \n " );
  
  if ( next_lexem_is(lexems, "dir::freevars")) {
    lexem_advance(lexems);
    if (-1 == parse_eol(lexems)) {
      return -1;
    }

    while(next_lexem_is(lexems, "string")) {
      lexem_advance(lexems);
      if(-1 == parse_eol(lexems)){
        return -1;
      }
    }
    return 0;
  }
  print_parse_error("Unexpected input", lexems);
  return -1;
}

int parse_cellvars (list_t *lexems) {
  printf( " Parsing cellvars \n " );
  
  if ( next_lexem_is(lexems, "dir::cellvars")) {
    lexem_advance(lexems);
    if (-1 == parse_eol(lexems)) {
      return -1;
    }

    while(next_lexem_is(lexems, "string")) {
      lexem_advance(lexems);
      if(-1 == parse_eol(lexems)){
        return -1;
      }
    }
    return 0;
  }
  print_parse_error("Unexpected input", lexems);
  return -1;
}

int parse_code (list_t *lexems) {
  printf( " Parsing code \n " );
  
  if ( next_lexem_is(lexems, "dir::text")) {
    lexem_advance(lexems);
    if (-1 == parse_eol(lexems)) {
      return -1;
    }

    while(0 == parse_assembly_line(lexems)) {
      if(-1 == parse_eol(lexems)){
        return -1;
      }
    }
    return 0;
  }
  print_parse_error("Unexpected input", lexems);
  return -1;
}

int parse_assembly_line (list_t *lexems) {
  printf( " Parsing assembly-line \n " );

  if ( 0 == parse_insn(lexems) ) {
    return 0;
  } else if ( 0 == parse_source_line_no(lexems) ) {
    return 0;
  } else  if ( 0 == parse_label(lexems) ) {
    return 0;
  }
  return -1;
}

int parse_label (list_t *lexems) {
  printf ( " Parsing label \n " ) ;

  if ( next_lexem_is ( lexems , "symbol" ) ) {
    lexem_advance ( lexems );

      if ( next_lexem_is ( lexems , "colon" ) ) {
          printf ( " * Found label " );
          lexem_print( lexem_peek( lexems ) );
          printf("\n");
          lexem_advance ( lexems );
          return 0;
      }
      print_parse_error( "Missing colon", lexems );
      return -1;
  }
  print_parse_error( "Unexpected input",lexems ) ;
  return -1;
}

int parse_source_line_no (list_t *lexems) {
  printf (" Parsing source-line-no \n " ) ;

  if ( next_lexem_is ( lexems , "dir::line" ) ) {
    lexem_advance ( lexems );

    if ( next_lexem_is ( lexems , "integer::dec" ) ) {
      printf ( " * Found source-line-no " );
      lexem_print ( lexem_peek ( lexems ) );
      printf("\n");
      lexem_advance ( lexems );
      return 0;
    }
    print_parse_error( "Missing decimal integer", lexems );
    return -1;
  }
  print_parse_error( "Unexpected input", lexems );
  return -1;
}

int parse_insn (list_t *lexems) {
  printf ( " Parsing insn \n " );

  if( next_lexem_is( lexems , "insn::0" ) ) {
    printf( " * Found insn::0 \n " );
    lexem_advance ( lexems );
    return 0;
  }
  
  if( next_lexem_is( lexems , "insn::1" ) ) {
    lexem_advance ( lexems );
    if ( next_lexem_is( lexems , "integer::dec" ) || next_lexem_is ( lexems , "symbol" ) ) {
      printf(" * Found insn::1 ");
      lexem_print( lexem_peek( lexems ) );
      printf("\n");
      lexem_advance( lexems );
      return 0;
    }
    print_parse_error( "Missing one argument", lexems );
    return -1;
  }
  print_parse_error( "Unexpected input", lexems );
  return -1;   
}

int parse_eol (list_t *lexems) {
	printf( "Parsing eol\n" );

  if(next_lexem_is( lexems, "newline" )) {
    printf( " * Found eol \n " );
    lexem_advance( lexems );
  	while( next_lexem_is( lexems, "newline" ) ) {
      lexem_advance( lexems );
    }
    return 0;
  }
  print_parse_error( "Missing one newline", lexems);
  return -1;
}

pyobj_t parse (list_t *lexems) {
  return NULL;
}