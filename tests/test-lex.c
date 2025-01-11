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

    test_suite("Test of various files in .pys");

    list_t l=list_new();

    l=lex("config/lex_defs.txt","test-data/lex-unit-test/sample_code_assembly_1.pys"); // A completer avec le nom du fichier .pys
    test_oracle_start(stdout);
    list_print(l,lexem_print);
    test_oracle_check_file("Variables and blanks 1 OK","test-data/lex-unit-test/lex_assembly_1.orc"); // A completer avec le fichier oracle
    list_delete(l,lexem_delete);

    l=lex("config/lex_defs.txt","test-data/lex-unit-test/sample_code_assembly_2.pys"); // A completer avec le nom du fichier .pys
    test_oracle_start(stdout);
    list_print(l,lexem_print);
    test_oracle_check_file("Comments and blanks 2 OK","test-data/lex-unit-test/lex_assembly_2.orc"); // A completer avec le fichier oracle
    list_delete(l,lexem_delete);

    l=lex("config/lex_defs.txt","test-data/lex-unit-test/sample_code_assembly_3.pys"); // A completer avec le nom du fichier .pys
    test_oracle_start(stdout);
    list_print(l,lexem_print);
    test_oracle_check_file("Basic assembly code is OK","test-data/lex-unit-test/lex_assembly_3.orc"); // A completer avec le fichier oracle
    list_delete(l,lexem_delete);
    
    l=lex("config/lex_defs.txt","test-data/lex-unit-test/sample_code_assembly_error.pys");
    test_oracle_start(stdout);
    list_print(l,lexem_print);
    test_oracle_check("Invalid lexems are detected","Error: invalid lexem at (Ln 56,Col 12)\n");
    list_delete(l,lexem_delete);

    l=lex("config/lex_defs.txt","test-data/lex-unit-test/sample_code_assembly_error2.pys");
    test_oracle_start(stdout);
    list_print(l,lexem_print);
    test_oracle_check("Invalid lexems are detexted","Error: invalid lexem at (Ln 53,Col 14)\n");
    list_delete(l,lexem_delete);

    exit(EXIT_SUCCESS);
}