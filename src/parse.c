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
  return 0;
}

int parse_prologue (list_t *lexems) {
  return 0;
}

int parse_set_directives (list_t *lexems) {
  return 0;
}

int parse_version_pyvm (list_t *lexems) {
  return 0;
}  

int parse_set_flags (list_t *lexems) {
  return 0;
}

int parse_set_filename (list_t *lexems) {
  return 0;
}

int parse_set_name (list_t *lexems) {
  return 0;
}

int parse_set_source_size (list_t *lexems) {
  return 0;
}

int parse_set_stack_size (list_t *lexems) {
  return 0;
}

int parse_set_arg_count (list_t *lexems) {
  return 0;
}

int parse_set_kwonly_arg_count (list_t *lexems) {
  return 0;
}

int parse_set_posonly_arg_count (list_t *lexems) {
  return 0;
}

int parse_interned_strings (list_t *lexems) {
    printf ( " Parsing interned-strings \n " ) ;

    if ( next_lexem_is ( lexems , "dir::interned" ) ) {
        lexem_advance ( lexems );
        if ( -1 == parse_eol ( lexems ) ) {
                return -1;
        }
    }
    while (next_lexem_is(lexems,"string")){
        lexem_advance ( lexems ) ;
        if ( 1 == parse_eol ( lexems ) ) {
                return -1;
        }
    }
  return 0;
}

int parse_constants (list_t *lexems) {
  return 0;
}

int parse_list (list_t *lexems) {
  return 0;
}

int parse_tuple (list_t *lexems) {
  return 0;
}

int parse_names (list_t *lexems) {
  return 0;
}

int parse_varnames (list_t *lexems) {
  return 0;
}

int parse_freevars (list_t *lexems) {
  return 0;
}

int parse_cellvars (list_t *lexems) {
  return 0;
}

int parse_code (list_t *lexems) {

  printf( " Parsing code \n " );
  
  if ( next_lexem_is(lexems, "dir::text")){
    lexem_advance(lexems);
  }
  if (parse_eol(lexems)){
    lexem_advance (lexems);
  } 
  while(-1 == parse_assembly_line(lexems)) {
    lexem_advance(lexems);
    if(-1 == parse_eol(lexems)){
      return -1;
    }    
  }
  return 0;
}

int parse_assembly_line (list_t *lexems) {
  return 0;
}

int parse_label (list_t *lexems) {

    printf ( " Parsing label \n " ) ;

    if ( next_lexem_is ( lexems , "symbol" ) ) {
        lexem_advance ( lexems );

        if ( next_lexem_is ( lexems , "blank" ) ) {
            lexem_advance ( lexems );

            if ( next_lexem_is ( lexems , "colon" ) ) {
                lexem_advance ( lexems );
                return 0;
            }
        }
      
    }
    print_parse_error( " Unexpected input ",lexems ) ;
return -1;
}

int parse_source_line_no (list_t *lexems) {
    printf (" Parsing source-line-no \n " ) ;

    if ( next_lexem_is ( lexems , "dir::line" ) ) {
        lexem_advance ( lexems );

        if ( next_lexem_is ( lexems , "blank" ) ) {
            lexem_advance ( lexems );

            if ( next_lexem_is ( lexems , "integer::dec" ) ) {
                lexem_advance ( lexems );
                return 0;
            }
        }
      
    }
    print_parse_error( " Unexpected input ",lexems ) ;
return -1;
}


int parse_insn (list_t *lexems) {

    printf ( " Parsing insn \n " ) ;

    if ( next_lexem_is ( lexems , "insn::0" )||next_lexem_is ( lexems , "insn::1" ) ) {
        lexem_advance ( lexems );
    }
    
    if (  next_lexem_is ( lexems , "integer::dec" )||next_lexem_is ( lexems , "symbol" )) {
        lexem_advance ( lexems );
    }    
return 0;
     
}

int parse_eol (list_t *lexems) {
	printf( "Parsing eol\n" );

	while( next_lexem_is( lexems, "blank::skip" ) || next_lexem_is( lexems, "comment::skip" ) || next_lexem_is( lexems, "newline" ) ) {
		if( next_lexem_is( lexems, "blank::skip" ) ) {
			lexem_advance( lexems );
		}

		if( next_lexem_is( lexems, "comment::skip" ) ) {
			lexem_advance( lexems );
		}

		if( next_lexem_is( lexems, "newline" ) ) {
			lexem_advance( lexems );
		} else {
			return -1;
		}

		if( next_lexem_is( lexems, "blank::skip" ) ) {
			lexem_advance( lexems );
		}
	}

  return 0;
}

pyobj_t parse (list_t *lexems) {
  return NULL;
}