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

static void lex_basics(char* f_lex) {

    test_suite("Test a single lexem");

    char* t=malloc(sizeof(char));
    list_t l_lex=list_new();

    t="\"a\"";
    printf("%s",t);
    l_lex=lex(f_lex,t);
    test_assert( list_length(l_lex) == 1, "Detects a single lexem");
    test_oracle_start(stdout);
    list_print(l_lex,lexem_print);
    test_oracle_check("Print the right lexem","[1:0:string] \"a\"");
    list_delete(l_lex,lexem_delete);

    test_suite("Tests two lexems with a line come-back");

    t="9\\n3.14";
    l_lex=lex(f_lex,t);
    test_assert( list_length(l_lex) == 3, "Detects 3 lexems with come-back");
    test_oracle_start(stdout);
    list_print(l_lex,lexem_print);
    test_oracle_check("Print the right lexems","[1:0:uint] 9 [1:1:newline]   \n[2:0:float] 3.14");
    list_delete(l_lex,lexem_delete);

    free(t);

    return;
} 

int main ( int argc, char *argv[] ) {

    unit_test(argc,argv);

    char* def=calloc(1000,sizeof(char));
    FILE* fp = fopen("../include/pyas/lex_defs.conf","r+");
    if(fp==NULL){
        printf("Cannot open file %s\n","lex_defs.conf");
        exit(EXIT_FAILURE);
    }

    int i=0;
    while(!feof(fp)){
        def[i]=getc(fp);
        i++;
    }

    lex_basics(def);
    /* lex_errors(fp);

    FILE* fs = fopen('../test-data/sample_code_assembly.src',"r+")
    if(fp==NULL){
        printf("Cannot open file %s\n",'../include/pyas/lex_defs.h');
        exit(EXIT_FAILURE);
    }
    lex_fichier(fp);

    fclose(fs); */
    fclose(fp);
    free(def);

    exit(EXIT_SUCCESS);
}