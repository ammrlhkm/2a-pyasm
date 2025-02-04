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

        result  = (char*) malloc(sizeof(char) * (size+1));
        fseek(fh, 0, SEEK_SET); //Reset file pointer to begin

        for (size_t i = 0; i < size - 1; i++) {
            result[i] = (char) getc(fh);
        }

        result[size - 1] = '\0';
        result[size] = '\0';    //  s'il existe de valeurs non-initialisées
        fclose(fh);
    }

    return result;
}

list_t lex_load_lexdefs( char const* lex_defs ) {
    char* content = NULL;
    content = read_file(lex_defs);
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
            type[i] = '\0';                 // type is read
            i = 0;

            if(  *content == '\n' ) {       // case 3.1 : no regexp after type
                lex_def = lexem_new( type, NULL, 0, 0 );
                lexems = enqueue( lexems, lex_def );
                content++;
                continue;
            }

            while( *content == ' ' || *content == '\t' ) content++;     // skip whitespaces : "type  regexp"
            
            while( *content != '\n' && *content != '\0' ) {
                value[i] = *content;
                i++, content++;
            }
            value[i] = '\0';                // regexp is read
            lex_def = lexem_new( type, value, 0, 0 );
            lexems = enqueue( lexems, lex_def );
        }
        content++;              // continue to next character ( '\n' or '\0' )
    }

    free(type);
    free(value);
    free(cp);
    return queue_to_list( lexems );
}

list_t lex_analyse_source( char const* source, list_t lexdefs ) {
   if ( lexdefs == NULL ) {
        fprintf(stderr, "Error: lexdefs is NULL\n");
        return NULL;
    }
    if ( source == NULL ) {
        fprintf(stderr, "Error: source is NULL\n");
        return NULL;
    }

    if( lexdefs == NULL ) {
        fprintf(stderr, "Error: could not load lexems\n");
        return NULL;
    }
    list_t cp_lexdefs = lexdefs;

    char* content = read_file(source);      // read source file
    if(content == NULL) {
        fprintf(stderr, "Error: could not read file %s\n", source);
        return NULL;
    }
    char* cp_content = content;
    
    char* end = NULL;
    int line = 1, column = 0;
    list_t regexp = NULL;
    queue_t lexems = NULL;

    while( *content != '\0') {                                                      // check if content is ASCII
        if( *content < 0) {
            fprintf(stderr,"[ ERROR ] Invalid lexem on line %d, - column %d,: %d \n",line,column,*content);
            // list_delete( cp_lexdefs, lexem_delete );
            free(cp_content);
            return NULL;
        }
        if(*content == '\n'){
            column = 0;
            line++;
            content++;
        }
        else {column ++; content ++;}
    }

    content = cp_content;
    line = 1;
    column = 0;

    while ( *content != '\0') {                                                     // for each character                                    
        lexdefs = cp_lexdefs; 
        while( !list_is_empty( lexdefs ) ) {                                        // for each lexem
            regexp = re_read( lexem_get_regexp( list_first ( lexdefs ) ) );             // read regexp from lexem
            if( !re_match( regexp, content, &end, list_length( regexp ) ) ) {           // match regexp with content
                list_delete( regexp, chargroup_delete_cb);
                lexdefs = list_next( lexdefs );                                         // if not matched, try next lexem until all lexems are tried
            } else {
                list_delete( regexp, chargroup_delete_cb );                            
                break;
            }
        }
        if( list_is_empty( lexdefs ) ) {                                            // case : no lexem matched with content
            // list_delete( cp_lexdefs, lexem_delete );
            list_delete( queue_to_list( lexems ), lexem_delete );
            free(cp_content);
            fprintf(stderr,"[ ERROR ] Invalid lexem on line %d, - column %d \n",line,column);    // informs the user about where is the invalid lexem
            return NULL;
        }
        size_t len = end - content;
        char* buffer = malloc(len + 1);
        if (!buffer) {
            fprintf(stderr, "Error: memory allocation failed\n");
            return NULL;
        }
        strncpy(buffer, content, len);
        buffer[len] = '\0';  // Assurez la terminaison de la chaîne
        lexem_t new = lexem_new( lexem_get_type( list_first( lexdefs ) ), buffer, line, column );
        lexems = enqueue( lexems, new );                                            // general case : lexem matched with content
        column += end - content;                                                    // update column and line
        if( *content == '\n' ) {
            column = 0;
            char* temp = content;
            while( *temp == '\n' ) {
                temp++, line++;
           }
        } 
        content = end;
        free(buffer);
    }
    free( cp_content );
   
    return queue_to_list( lexems );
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

    list_t lexdefs = lex_load_lexdefs( lex_defs );
    if( lexdefs == NULL ) {
        fprintf(stderr, "Error: could not load lexems\n");
        return NULL;
    }

    list_t lexems_matched = lex_analyse_source( source, lexdefs );
    list_delete( lexdefs, lexem_delete );

    return lexems_matched;
}