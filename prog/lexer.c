/**
 * @file lexer.c
 * @author Muhammad Ammar <muhammad-ammar.lukman-hakim@grenoble-inp.org>
 * @date Thu Jan 09 14:08:13 2025
 * @brief Lexer. 
 *
 * Program for lexer. 
 */

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <pyas/lex.h>

int main ( int argc, char *argv[] ) { 

    if ( argc < 3 ) {
        fprintf( stderr, "Usage :\n\t%s lex_defs_file.txt source_file.pys [--no-blank]\n", argv[ 0 ] );
        exit( EXIT_FAILURE );
    }
    if ( argc == 4 && strcmp( argv[3], "--no-blank" ) != 0 ) {
        fprintf( stderr, "%s: invalid option for %s\n'", argv[ 0 ], argv[ 3 ] );
        exit( EXIT_FAILURE );
    }

    list_t lexems = lex( argv[ 1 ], argv[ 2 ] );
    list_t cp_lexems = lexems;

    if ( lexems == NULL ) {
        fprintf( stderr, "%s: corrupted lexems in %s file,\n", argv[ 0 ], argv[ 2 ] );
        exit( EXIT_FAILURE );
    }
    lexem_t lexem = list_first(lexems);

   for ( ; !list_is_empty( lexems ) ; lexems = list_next( lexems ) ) {
        lexem = list_first( lexems );
        if( argc == 4 && strcmp( argv[3], "--no-blank" ) == 0 ) {
            if( lexem_type_strict( lexem, "blank" ) || lexem_type_strict( lexem, "newline") || lexem_type_strict( lexem, "comment" ) ) continue;
            else lexem_print( lexem );
        } else lexem_print( lexem );
        if ( !list_is_empty( list_next( lexems ) ) ) printf(" ");
    }
    printf("\n");

    list_delete( cp_lexems, lexem_delete );

    exit( EXIT_SUCCESS );
}