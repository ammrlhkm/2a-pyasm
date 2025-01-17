/**
 * @file regexp.c
 * @author François Cayre <francois.cayre@grenoble-inp.fr>
 * @date Fri Jul  28 09:56:03 2022
 * @brief Regexp parsing and matching. 
 *
 * Program for regexp parsing, and regexp matching. 
 */

#include <stdlib.h>
#include <stdio.h>

#include <pyas/regexp.h>

int main ( int argc, char *argv[] ) { 
  char     *end = NULL; 
  int  is_match; 

  if ( argc < 3 ) {
    fprintf( stderr, "Usage :\n\t%s regexp text\n", argv[ 0 ] );
    exit( EXIT_FAILURE );
  }

  list_t regexp = re_read( argv[ 1 ] );
  if (regexp == NULL) {
    printf("Invalid regexp : invalid regexp operator '%s'.\n", argv[1]);
    exit( EXIT_FAILURE );
  }

  is_match = re_match( regexp, argv[ 2 ], &end, list_length( regexp ) );

  if ( is_match ) {
    printf( "The start of '%s' is in %s, %s: '%s'.\n", argv[2], argv[ 1 ], *end ? "next" : "END", end );
  }
  else {
    printf( "The start of '%s' is *NOT* in %s.\n", argv[2], argv[ 1 ] );
  }


  list_delete( regexp, chargroup_delete_cb );

  exit( EXIT_SUCCESS );
}
