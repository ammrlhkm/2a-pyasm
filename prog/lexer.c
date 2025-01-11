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
        fprintf( stderr, "Usage :\n\t%s regexp text\n", argv[ 0 ] );
        exit( EXIT_FAILURE );
    }
    if ( argc == 4 && strcmp( argv[3], "--no-blank" ) != 0 ) {
        fprintf( stderr, "%s: invalid option for %s\n'", argv[ 0 ], argv[ 3 ] );
        exit( EXIT_FAILURE );
    }

    list_t lexems = lex( argv[ 1 ], argv[ 2 ] );
    list_t cp_lexems = lexems;

    lexem_t lexem = list_first(lexems);
    if ( lexem_get_type( lexem ) == NULL ) {
        printf("Assembly code file error at line : %d, column : %d\n", lexem_get_line( lexem ), lexem_get_column( lexem ));
        exit( EXIT_FAILURE );
    }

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