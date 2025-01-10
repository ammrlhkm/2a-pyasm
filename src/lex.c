/**
 * @file lex.c
 * @author Muhammad Ammar Lukman Hakim <muhammad-ammar.lukman-hakim@grenoble-inp.org>
 * @brief Lex.
 *
 * Lexer.
 */

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <assert.h>

#include <pyas/lex.h>

static char* read_file(char const* filename) {
    FILE* fh = fopen(filename, "r");
    if(fh == NULL) {
        return NULL;
    }
    char* result = NULL;

    if (fh != NULL) {
        size_t size = 1;

        while (getc(fh) != EOF) {
            size++;
        }

        result  = (char*) malloc(sizeof(char) * size);
        fseek(fh, 0, SEEK_SET); //Reset file pointer to begin

        for (size_t i = 0; i < size - 1; i++) {
            result[i] = (char) getc(fh);
        }

        result[size - 1] = '\0';
        fclose(fh);
    }

    return result;
}

list_t lex_load_lexdefs( char const* lex_defs ) {
    char* content = read_file(lex_defs);
    if(content == NULL) {
        fprintf(stderr, "Error: could not read file %s\n", lex_defs);
        return NULL;
    }
    char* cp = content;
    
    lexem_t lex_def = NULL;
    list_t lexems = list_new();
    if (content == NULL) {
        return NULL;
    }

    int i = 0;
    char *type = malloc( 100 * sizeof( char ) );
    char *value = malloc( 100 * sizeof( char ) );
    
    while( *content != '\0') {
        if( *content == '\n' ) {            // case 1 : empty line

        } else if ( *content == '#' ) {     // case 2 : comment
            while( *content != '\n' && *content != '\0' )
                content++;
        } else {                            // case 3 : a couple of strings separated by whitespaces
            i = 0;
            while( *content != ' ' && *content != '\t' && *content != '\n' ) {
                type[i] = *content;
                i++; content++;
            }
            type[i] = '\0';
            i = 0;

            if(  *content == '\n' ) {
                lex_def = lexem_new( type, NULL, 0, 0 );
                lexems = enqueue( lexems, lex_def );
                content++;
                continue;
            }

            while( *content == ' ' || *content == '\t' ) content++;
            
            while( *content != '\n' && *content != '\0' ) {
                value[i] = *content;
                i++, content++;
            }
            value[i] = '\0';
            lex_def = lexem_new( type, value, 0, 0 );
            lexems = enqueue( lexems, lex_def );
        }
        content++;
    }

    free(type);
    free(value);
    free(cp);
    return queue_to_list( lexems );
}

int lex_verify_source ( char const* source, list_t lexems ) {
    if ( source == NULL ) {
        fprintf(stderr, "Error: source is NULL\n");
        return 0;
    }
    if( list_is_empty( lexems ) ) {
        fprintf(stderr, "Error: lexems is empty\n");
        return 0;
    }

    char* content = read_file(source);
    if(content == NULL) {
        fprintf(stderr, "Error: could not read file %s\n", source);
        return 0;
    }

    char* cp = content;
    char* end = NULL;
    list_t cp_lexems = lexems;
    list_t regexp = NULL;
    while ( *content != '\0') {
        lexems = list_first( cp_lexems );
        while( !list_is_empty( lexems ) ) {
            regexp = re_read( lexem_get_regexp( lexems ) );
            if( !re_match( regexp, content, &end, list_length( regexp ) ) ) {
                list_delete( regexp, chargroup_delete_cb);
                lexems = list_next( lexems );
            } else {
                list_delete( regexp, chargroup_delete_cb );
                break;
            }
        }
        if( list_is_empty( lexems ) ) {
            fprintf(stderr, "Error: no lexem found for %s\n", content);
            free(cp);
            return 0;
        }
        content = end;
    }
    
    free(cp);
    return 1;
}

list_t lex( char *lex_defs, char *source ) {
    if ( lex_defs == NULL ) {
        fprintf(stderr, "Error: lex_defs is NULL\n");
        return NULL;
    }
    if ( source == NULL ) {
        fprintf(stderr, "Error: source is NULL\n");
        return NULL;
    }
    
    return NULL;
}