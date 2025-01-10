/**
 * @file test-lex.c
 * @author Stefan Papaghiuc
 * @brief Unit tests for lexems.
 *
 * Unit tests for regexps.
 */

#include <pyas/lexem.h>
#include <pyas/lex.h>
#include <unitest/unitest.h>

// static char* convert_file_to_string ( char *filename) {

//     FILE *f = fopen ( filename, "r+" );
//     if ( f == NULL ) {
//         fprintf( stderr, "Error, cannot open file %s\n", filename );
//         exit( EXIT_FAILURE );
//     }

//     long length;
//     char *buffer = 0;
//     if( f ) {
//         fseek ( f, 0, SEEK_END );       // seek to end of file
//         length = ftell ( f );
//         fseek( f, 0, SEEK_SET);         // seek back to beginning of file
//         length = length + 2;                       // for the null terminator
//         buffer = malloc( length * sizeof( char ) );
//         if( buffer ) fread( buffer, 1, length, f );     // read into buffer
//     }
//     fclose( f );

//     return buffer;
// }

static void lex_basics() {

    test_suite("Test a single lexem");

    list_t l_lex = lex( "include/pyas/lex_defs.conf", "test-data/sample_code_assembly_1.pys" );
    if( l_lex == NULL ) {
        printf( "Error, invalid regular expression\n" );
    } else if( lexem_get_type( list_first( l_lex ) ) == NULL ) {
        printf( "Error, no regexp matched with source file at line %d, column %d\n", lexem_get_line( list_first( l_lex ) ), lexem_get_column( list_first( l_lex ) ) );
    }

    list_print( l_lex, lexem_print );
    printf( "\n" );
    list_delete(l_lex, lexem_delete);
    return;
}

int main ( int argc, char *argv[] ) {

    unit_test(argc,argv);

    // FILE* fp = fopen("lex_defs.conf", "r+");
    // if(fp==NULL){
    //     printf("Cannot open file %s\n","lex_defs.conf");
    //     exit(EXIT_FAILURE);
    // }

    lex_basics();
    /* lex_errors(fp);

    FILE* fs = fopen('../test-data/sample_code_assembly.src',"r+")
    if(fp==NULL){
        printf("Cannot open file %s\n",'../include/pyas/lex_defs.h');
        exit(EXIT_FAILURE);
    }
    lex_fichier(fp);

    fclose(fs); */
    // fclose(fp);

    exit(EXIT_SUCCESS);
}