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


int main ( int argc, char *argv[] ) {

    unit_test(argc,argv);

    test_suite("Test of varoius files in .pys");

    list_t l=list_new();

    l=lex("include/pyas/lex_defs.conf","test-data/sample_code_assembly_1.pys"); // A completer avec le nom du fichier .pys
    test_oracle_start(stdout);
    list_print(l,lexem_print);
    test_oracle_check_file("Variables declaration and are OK","test-data/howto/lex_assembly_1.orc"); // A completer avec le fichier oracle
    list_delete(l,lexem_delete);

    l=lex("include/pyas/lex_defs.conf","test-data/...pys"); // A completer avec le nom du fichier .pys
    test_oracle_start(stdout);
    list_print(l,lexem_print);
    test_oracle_check_file("Arithmetic expressions and commentaries are OK","test-data/howto/...orc"); // A completer avec le fichier oracle
    list_delete(l,lexem_delete);

    l=lex("include/pyas/lex_defs.conf","test-data/...pys"); // A completer avec le nom du fichier .pys
    test_oracle_start(stdout);
    list_print(l,lexem_print);
    test_oracle_check_file("Functions are OK","test-data/howto/...orc"); // A completer avec le fichier oracle
    list_delete(l,lexem_delete);
    
    l=lex("include/pyas/lex_defs.conf","test-data/...pys"); // A completer avec le nom du fichier .pys
    test_oracle_start(stdout);
    list_print(l,lexem_print);
    test_oracle_check_file("Basic programs are OK","test-data/howto/...orc"); // A completer avec le fichier oracle
    list_delete(l,lexem_delete);

    exit(EXIT_SUCCESS);
}