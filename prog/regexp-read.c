/**
 * @file regexp-read.c
 * @author Muhammad AMmar <muhammad-ammar.lukman-hakim@grenoble-inp.org>
 * @date Tue Jan 07 20:34:13 2025
 * @brief Regexp parsing and reading. 
 *
 * Program for regexp parsing, and regexp reading. 
 */

#include <stdlib.h>
#include <stdio.h>

#include <pyas/regexp.h>

int main ( int argc, char *argv[] ) { 

  if ( argc < 2 ) {
    fprintf( stderr, "Usage :\n\t%s regexp text\n", argv[ 0 ] );
    exit( EXIT_FAILURE );
  }

   list_t regexp = re_read(argv[1]);
    if (regexp == NULL) {
      printf("Invalid regexp '%s'.\n", argv[1]);
      exit( EXIT_FAILURE );
    }
    
    printf("\n");
    re_print(regexp);
    printf("\n");

    list_delete(regexp,chargroup_delete_cb);

  exit( EXIT_SUCCESS );
}