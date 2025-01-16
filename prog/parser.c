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
    list_t bytecode_lexems = pyobj->py.codeblock->binary.content.bytecode->py.lexem;

    // Chargement du lexems dans un fichier txt
    char *filename = argv[ 1 ];
    // On enlève l'extension du fichier
    char *dot = strrchr(filename, '.');
    if (!dot || dot == filename) {
        dot = filename + strlen(filename);
    } else {
        *dot = '\0';
    }
    FILE* file = freopen(strcat(filename, ".txt"), "w+", stdout);
    if (!file){
        perror("Erreur lors de l'ouverture du ficher pour écriture");
        pyobj_free( pyobj );
        list_delete( lexems, lexem_delete );
        exit(EXIT_FAILURE);
    }
    list_print( bytecode_lexems, lexem_print );
    printf("\n");
    fclose(file);

    printf("DONE\n");

    pyobj_free( pyobj );
    list_delete( lexems, lexem_delete );

    exit( EXIT_SUCCESS );
}