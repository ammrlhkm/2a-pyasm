/**
 * @file test-lex-load-verif.c
 * @author Kakou serges-williams
 * @brief Unit tests for lexems.
 *
 * Unit tests for regexps.
 */

#include <pyas/lexem.h>
#include <pyas/lex.h>
#include <unitest/unitest.h>

// Test de la fonction lex_load
static void test_basic_lex_load(char* lex_defs) {
    test_suite("test for load lex_defs");

    list_t l_lex = lex_load_lexdefs(lex_defs);
    test_assert(l_lex != NULL, "l_lex lex_defs' should not return NULL");
    test_assert(list_length(l_lex) == 27, "Detects 27 lexems");

    test_oracle_start(stdout);
    list_print(l_lex, lexem_print);
    test_oracle_check("An list is printed",
    "( [0:0:blank] [ \\t]+ [0:0:newline] \\n+ [0:0:comment] #^\\n* [0:0:colon] : [0:0:semicolon] ; "
    "[0:0:number::float] [0-9]+\\.?[0-9]*[eE][\\-\\+]?[0-9]+ [0:0:number::float] [0-9]+\\.[0-9]* [0:0:number::uint] [0-9]+ "
    "[0:0:paren::left] ( [0:0:paren::right] ) [0:0:brack::left] \\[ [0:0:brack::right] \\] [0:0:integer::dec] [\\+\\-]?[0-9]+ [0:0:integer::hex] 0x[a-fA-F0-9]+ [0:0:string] \".*\" [0:0:symbol] [a-zA-Z_][0-9a-zA-Z_]* [0:0:pycst::None] [Nn][Oo][Nn][Ee] [0:0:pycst::True] [Tt][Rr][Uu][Ee] [0:0:pyscst::False] [Ff][Aa][Ll][Ss][Ee] "
    "[0:0:insn::0] (null) [0:0:insn::1] (null) "
    "[0:0:dir::set] \\.set [0:0:dir::interned] \\.interned [0:0:dir::consts] \\.consts [0:0:dir::names] \\.names [0:0:dir::text] \\.text [0:0:dir::line] \\.line )");

    list_delete(l_lex, lexem_delete);
}


// Test de la fonction lex_verify_source
static void test_basic_lex_verify_source(char* source_file, char* lex_defs) {
    test_suite("Test for lex_verify_source");

    // Chargement des lexèmes depuis le fichier de définitions
    list_t l_lex = lex_load_lexdefs(lex_defs);
    test_assert(l_lex != NULL, "lexems list should not be NULL");

    // Vérifier si le fichier source correspond aux lexèmes
    int result = lex_verify_source(source_file, l_lex);
    test_assert(result == 1, "Source file should match lexems");

    // Nettoyage de la mémoire
    list_delete(l_lex, lexem_delete);
}

int main(int argc, char* argv[]) {
    unit_test(argc, argv);

    
    // Test du chargement des lexèmes
    test_basic_lex_load("include/pyas/lex_defs.conf");

    // Test de la vérification du fichier source
    test_basic_lex_verify_source("test-data/sample_code_assembly_1.pys", "include/pyas/lex_defs.conf");

    exit(EXIT_SUCCESS);
}
