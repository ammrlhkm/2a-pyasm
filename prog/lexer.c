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

    char command[256];
    snprintf(command, sizeof(command), "python2.7 -m compileall %s", argv[2]);
    system(command);
    snprintf(command, sizeof(command), "pyc-objdump disasm %sc > %ss", argv[2], argv[2]);
    system(command);

    char source_asm_file[256];
    snprintf(source_asm_file, sizeof(source_asm_file), "%ss", argv[2]);

    FILE *fdef = NULL, *fs = NULL;

    fdef = fopen ( argv[1], "r+" );
    if ( fdef == NULL ) {
        fprintf( stderr, "Error, cannot open file %s\n", argv[1] );
        exit( EXIT_FAILURE );
    }
    fs = fopen ( source_asm_file, "r+" );
    if ( fs == NULL ) {
        fprintf( stderr, "Error, cannot open file %s\n", argv[2] );
        exit( EXIT_FAILURE );
    }

    long length;
    char *lex_def = 0;
    if( fdef ) {
        fseek ( fdef, 0, SEEK_END );
        length = ftell ( fdef );
        fseek( fdef, 0, SEEK_SET);
        lex_def = malloc( length );
        if( lex_def ) fread( lex_def, 1, length, fdef );
    }
    fclose( fdef );

    char *source = 0;
    if( fs ) {
        fseek ( fs, 0, SEEK_END );
        length = ftell ( fs );
        fseek( fs, 0, SEEK_SET);
        source = malloc( length );
        if( source ) fread( source, 1, length, fs );
    }

    list_t lexems = lex( lex_def, source );
    if( lexems == NULL ) {
        fprintf( stderr, "Error, cannot lex the source\n" );
        exit( EXIT_FAILURE );
    }

    int line = 1, column = 0, ch, lptr = 0, cptr = 0;
    fseek( fs, 0, SEEK_SET );
    for ( int i = 0; i < (int)list_length( lexems ); i++ ) {
        lexem_t lexem = list_first( lexems );
        line = lexem_get_line( lexem );
        column = lexem_get_column(lexem);

        fseek( fs, column, SEEK_CUR );
        while( (ch =fgetc(fs)) != EOF ) {
            if( lptr == line && cptr == column ) {
                break;
            }
            if ( ch == '\n' ) {
                lptr++;
                cptr = 0;
            } else {
                cptr++;
            }
        }
        printf(" [%d:%d:%s] ", line, column, lexem_get_type(lexem));
        for ( int j = column; j < lexem_get_column( list_first ( list_next( lexems ) ) ); j++ ) {
            if( line != lexem_get_line( list_first(list_next( lexems ) ) ) ) {
                printf("%c", fgetc(fs));
                break;
            } else {
                printf("%c", fgetc(fs));
            }
        }
    }

    fclose( fs );
    free( lex_def );
    free( source );
    exit( EXIT_SUCCESS );
}