/**
 * @file lexer.c
 * @author Muhammad Ammar Lukman Hakim <muhammad-ammar.lukman-hakim@grenoble-inp.org>
 * @brief Lexer.
 *
 * Lexer.
 */

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <assert.h>

#include <pyas/lexer.h>

list_t lex( char *lex_defs, char *source ) {

    int i = 0;
    char *type = malloc( 100 * sizeof( char ) );
    char *value = malloc( 100 * sizeof( char ) );
    lexem_t lex_def = NULL;
    queue_t list_lex_defs = list_new( );

    // analyse de lex_defs
    while( *lex_defs != '\0') {
        if( *lex_defs == '\n' ) {                   // cas 1 : une ligne vide
            lex_defs++;
        } else if( *lex_defs == '#') {              // cas 2 : un commentaire
            while( *lex_defs != '\n' && *lex_defs != '\0') {
                lex_defs++;
            }
        } else {                                    // cas 3 : un couple de chaînes de caractères séparées par des blancs
            i = 0;
            while( *lex_defs != ' ' && *lex_defs != '\t' ) {
                type[i] = *lex_defs;
                i++; lex_defs++;
            }
            type[i] = '\0';
            i = 0;
            while( *lex_defs == ' ' || *lex_defs == '\t' ) lex_defs++;
            
            while( *lex_defs != ' ' && *lex_defs != '\n' && *lex_defs != '\0' && *lex_defs != '\t' ) {
                value[i] = *lex_defs;
                i++;
                lex_defs++;
            }
            value[i] = '\0';
            lex_def = lexem_new( type, value, 0, 0 );
            list_lex_defs = enqueue( list_lex_defs, lex_def );
        }
        lex_defs++;
    }
    list_lex_defs = queue_to_list( list_lex_defs );
    free( type );
    free( value );

    // analyse de source
    int line = 1, column = 0;
    char *end = NULL;
    queue_t lexems = list_new( );

    while( *source != '\0' ) {

        while ( *source != '\n' ) {
            lex_def = list_first( list_lex_defs );
            list_t regexp = re_read( lexem_get_regexp( lex_def ) );
            
            while( !re_match( regexp, source, &end, list_length( regexp ) ) ) {
                list_lex_defs = list_next( list_lex_defs );
                if( list_lex_defs == NULL ) {
                    lexem_t lex = lexem_new(NULL, NULL, line, column);
                    list_delete( lexems, lexem_delete );
                    return enqueue( lexems, lex );
                }
                lex_def = list_first( list_lex_defs );
                regexp = re_read( lexem_get_regexp( lex_def ) );
            }

            lexem_t lex = lexem_new( lexem_get_type( lex_def ), lexem_get_regexp( lex_def ) , line, column );
            lexems = enqueue( lexems, lex );
            column += strlen( source );
            source = end;
        }
        line++, column = 0;
    }
    return queue_to_list( lexems );
}