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

    if ( argc < 2 ) {
        fprintf( stderr, "Usage :\n\t%s source_file.pys\n", argv[ 0 ] );
        exit( EXIT_FAILURE );
    }

    list_t lexems = lex( "config/lex_defs.txt", argv[ 1 ] );

    if ( lexems == NULL ) {
        fprintf( stderr, "%s: corrupted lexems in %s file,\n", argv[ 0 ], argv[ 1 ] );
        exit( EXIT_FAILURE );
    }

    pyobj_t pyobj = parse ( &lexems );
    if ( pyobj == NULL ) {
        fprintf( stderr, "%s: corrupted pyobj in %s file,\n", argv[ 0 ], argv[ 1 ] );
        list_delete( lexems, lexem_delete );
        exit( EXIT_FAILURE );
    }

    print_pys_file(pyobj);

    pyobj_free( pyobj );
    list_delete( lexems, lexem_delete );

    exit( EXIT_SUCCESS );
}