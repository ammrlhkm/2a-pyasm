/**
 * @file pyas.c
 * @author Muhammad Ammar <muhammad-ammar.lukman-hakim@grenoble-inp.org>
 * @date Thu Jan 16 15:54:54 2025
 * @brief Pyas. 
 *
 * Program for pyas. 
 */

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <pyas/pyasm.h>

int main ( int argc, char *argv[] ) { 

    if ( argc < 3 ) {
        fprintf( stderr, "Usage :\n\t%s source_file.pys generated_file.pyc\n", argv[ 0 ] );
        exit( EXIT_FAILURE );
    }

    FILE *fp = fopen( argv[ 2 ], "wb" );
    if ( fp == NULL ) {
        fprintf( stderr, "Error: cannot open file %s\n", argv[ 2 ] );
        exit( EXIT_FAILURE );
    }

    char *lexdef_filename = "config/lex_defs.txt";
    list_t l = lex( lexdef_filename, argv[ 1 ] );
    if ( l == NULL ) {
        fprintf( stderr, "%s: corrupted lexems in %s file,\n", argv[ 0 ], argv[ 2 ] );
        exit( EXIT_FAILURE );
    }

    pyobj_t pyobj = parse ( &l );
    if ( pyobj == NULL ) {
        fprintf( stderr, "%s: corrupted pyobj in %s file,\n", argv[ 0 ], argv[ 2 ] );
        list_delete( l, lexem_delete );
        exit( EXIT_FAILURE );
    }

    int ret = pyasm( pyobj );
    if ( ret == -1 ) {
        fprintf( stderr, "%s: error in generating bytecode and lnotab\n", argv[ 0 ] );
        pyobj_free( pyobj );
        list_delete( l, lexem_delete );
        exit( EXIT_FAILURE );
    }

    printf("Writing Python object to file %s\n", argv[ 2]);
    ret = pyobj_write( fp, pyobj );
    if ( ret == -1 ) {
        fprintf( stderr, "%s: error in writing bytecode and lnotab\n", argv[ 0 ] );
        pyobj_free( pyobj );
        list_delete( l, lexem_delete );
        exit( EXIT_FAILURE );
    }
    printf("Python object written to file %s\n", argv[ 2]);

    fclose( fp );
    pyobj_free( pyobj );
    list_delete( l, lexem_delete );

    exit( EXIT_SUCCESS );
}