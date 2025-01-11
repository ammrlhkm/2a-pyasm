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

#include <pyas/lex.h>

int main ( int argc, char *argv[] ) { 

    if ( argc < 3 ) {
        fprintf( stderr, "Usage :\n\t%s regexp text\n", argv[ 0 ] );
        exit( EXIT_FAILURE );
    }

    list_t lexems = lex( argv[ 1 ], argv[ 2 ] );
    list_t cp_lexems = lexems;

    lexem_t lexem = list_first(lexems);
    if ( lexem_get_type( lexem ) == NULL ) {
        printf("Assembly code file error at line : %d, column : %d\n", lexem_get_line( lexem ), lexem_get_column( lexem ));
        exit( EXIT_FAILURE );
    }

    list_print( cp_lexems, lexem_print );

    list_delete( lexems, lexem_delete );

    exit( EXIT_SUCCESS );
}