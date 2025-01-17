/**
 * @file parser.c
 * @author Muhammad Ammar <muhammad-ammar.lukman-hakim@grenoble-inp.org>
 * @date Thu Jan 16 01:00:13 2025
 * @brief Parser. 
 *
 * Program for parser. 
 */

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <pyas/parse_pyobj.h>

int main ( int argc, char *argv[] ) { 

    if ( argc < 3 ) {
        fprintf( stderr, "Usage :\n\t%s lex_defs_file.txt source_file.pys\n", argv[ 0 ] );
        exit( EXIT_FAILURE );
    }

    list_t lexems = lex( argv[ 1 ] , argv[ 2 ] );

    if ( lexems == NULL ) {
        fprintf( stderr, "%s: corrupted lexems in %s file,\n", argv[ 0 ], argv[ 2 ] );
        exit( EXIT_FAILURE );
    }

    pyobj_t pyobj = parse ( &lexems );
    if ( pyobj == NULL ) {
        fprintf( stderr, "%s: corrupted pyobj in %s file,\n", argv[ 0 ], argv[ 2 ] );
        list_delete( lexems, lexem_delete );
        exit( EXIT_FAILURE );
    }

    print_pys_file(pyobj);

    pyobj_free( pyobj );
    list_delete( lexems, lexem_delete );

    exit( EXIT_SUCCESS );
}