/**
 * @file test-parse.c
 * @author Muhammad Ammar Lukman Hakim <muhammad-ammar.lukman-hakim@grenoble-inp.org>
 * @brief Unit tests for parse.
 *
 * Unit tests for parse.
 */

#include <pyas/parse.h>
#include <unitest/unitest.h>

static void test_parse_eol() {
    test_suite("Test of eol parsing");

    list_t lexems=list_new();
    test_assert(parse_eol(&lexems)==0,
                "Renvoie 0 pour une liste vide");
    lexems=list_add_first(lexem_new("blank::skip", "  ", 1, 0), lexems);
    test_assert(parse_eol(&lexems)==-1,
                "Renvoie -1 pour une liste contenant que des espaces");
    lexems=list_add_first(lexem_new("eol", "\n", 1, 2), lexems);
    test_assert(parse_eol(&lexems)==0,
                "Renvoie 0 pour une liste contenant un retour à la ligne");
    lexems=list_add_first(lexem_new("blank::skip", " ", 1, 3), lexems);
    test_assert(parse_eol(&lexems)==0,
                "Renvoie 0 pour une liste contenant un espace après un retour à la ligne");
    list_delete(lexems, lexem_delete);

    lexems=list_add_first(lexem_new("comment::skip", "# 4", 1, 0), lexems);
    test_assert(parse_eol(&lexems)==0,
                "Renvoie 0 pour une liste contenant un commentaire");
    lexems=list_add_first(lexem_new("blank::skip", " ", 1, 3), lexems);
    test_assert(parse_eol(&lexems)==-1,
                "Renvoie -1 pour une liste contenant un espace après un commentaire");
    list_delete(lexems, lexem_delete);
}

static void test_parse_insn() {
    test_suite("Test of insn parsing");

    list_t lexems=list_new();
    test_assert(parse_insn(&lexems)==-1,
                "Renvoie -1 pour une liste vide");
    lexems=list_add_first(lexem_new("insn", "LOAD_CONST", 1, 0), lexems);
}

// static void test_parse_source_lineno() {
    
// }

// static void test_parse_label() {
    
// }

// static void test_parse_assembly_line() {
    
// }

// static void test_parse_code() {
    
// }

// static void test_parse_cellvars() {
    
// }

// static void test_parse_freevars() {
    
// }

// static void test_parse_varnames() {
    
// }

// static void test_parse_names() {
    
// }

// static void test_parse_tuple() {
    
// }

// static void test_parse_list() {
    
// }

// static void test_parse_constant() {
    
// }

// static void test_parse_constants() {
    
// }

// static void test_parse_interned_strings() {
    
// }

// static void test_parse_set_posonly_arg_count() {
    
// }

// static void test_parse_set_kwonly_arg_count() {
    
// }

// static void test_parse_set_arg_count() {
    
// }

// static void test_parse_set_stack_size() {
    
// }

// static void test_parse_set_source_size() {
    
// }

// static void test_parse_set_name() {
    
// }

// static void test_parse_set_filename() {
    
// }

// static void test_parse_set_flags() {
    
// }

// static void test_parse_set_version_pyvm() {
    
// }

// static void test_parse_set_directives() {
    
// }

// static void test_parse_prologue() {
    
// }

// static void test_parse_pys() {
    
// }

int main (int argc, char* argv[]) {
    unit_test(argc,argv);

    test_parse_eol();
    // test_parse_insn();
    // test_parse_source_lineno();
    // test_parse_label();
    // test_parse_assembly_line();
    // test_parse_code();
    // test_parse_cellvars();
    // test_parse_freevars();
    // test_parse_varnames();
    // test_parse_names();
    // test_parse_tuple();
    // test_parse_list();
    // test_parse_constant();
    // test_parse_constants();
    // test_parse_interned_strings();
    // test_parse_set_posonly_arg_count();
    // test_parse_set_kwonly_arg_count();
    // test_parse_set_arg_count();
    // test_parse_set_stack_size();
    // test_parse_set_source_size();
    // test_parse_set_name();
    // test_parse_set_filename();
    // test_parse_set_flags();
    // test_parse_set_version_pyvm();
    // test_parse_set_directives();
    // test_parse_prologue();
    // test_parse_pys();

    exit(EXIT_SUCCESS);
}