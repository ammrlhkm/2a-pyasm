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

    queue_t lexems = list_new();
    lexems=enqueue(lexems, lexem_new("blank", "  ", 1, 0));
    lexems=enqueue(lexems, lexem_new("comment", "# 4 ", 1, 2));
    lexems=enqueue(lexems, lexem_new("newline", "\n", 1, 5));
    lexems=enqueue(lexems, lexem_new("blank", " ", 2, 0));
    lexems=enqueue(lexems, lexem_new("number::uint", "123", 2, 1));
    list_t l = queue_to_list(lexems);
    test_assert(parse_eol(&l)==0,
                "Renvoie 0 pour une liste contenant eol complet");
    test_assert(lexem_type_strict(lexem_peek(&l), "number::uint"),
                "Le lexeme suivant est bien un nombre");
    list_delete(l, lexem_delete);

    lexems = list_new();
    l = queue_to_list(lexems);
    test_assert(parse_eol(&l)==-1,
                "Renvoie -1 pour une liste contenant eol sans newline");
    test_assert(list_is_empty(l),
                "La liste est vide après ne pas avoir trouvé eol");
    list_delete(l, lexem_delete);
}

static void test_parse_insn() {
    test_suite("Test of insn parsing");

    queue_t lexems = list_new();
    lexems=enqueue(lexems, lexem_new("insn::0", "GET_ITEM", 1, 0));
    list_t l = queue_to_list(lexems);
    test_assert(parse_insn(&l)==0,
                "Renvoie 0 pour une liste contenant insn::0 complet");
    test_assert(list_is_empty(l),
                "La liste est vide après avoir trouvé insn::0");
    list_delete(l, lexem_delete);

    lexems = list_new();
    lexems=enqueue(lexems, lexem_new("insn::1", "STORE_NAME", 1, 0));
    lexems=enqueue(lexems, lexem_new("symbol", "asd", 1, 10));
    l = queue_to_list(lexems);
    test_assert(parse_insn(&l)==0,
                "Renvoie 0 pour une liste contenant insn::2 complet");
    test_assert(list_is_empty(l),
                "Le lexeme suivant est bien vide");
    list_delete(l, lexem_delete);

    lexems = list_new();
    lexems=enqueue(lexems, lexem_new("insn::1", "STORE_NAME", 1, 0));
    lexems=enqueue(lexems, lexem_new("newline", "\n", 1, 10));
    l = queue_to_list(lexems);
    test_assert(parse_insn(&l)==1,
                "Renvoie 1 pour une liste contenant insn::1 sans argument (erreur d'utilisation de la directive)");
    test_assert(lexem_type_strict(lexem_peek(&l), "newline"),
                "Le lexeme suivant est bien un newline");
    list_delete(l, lexem_delete);
}

static void test_parse_source_lineno() {
    test_suite("Test of source-lineno parsing");

    queue_t lexems = list_new();
    lexems=enqueue(lexems, lexem_new("dir::line", ".line", 1, 0));
    lexems=enqueue(lexems, lexem_new("integer::dec", "123", 1, 10));
    list_t l = queue_to_list(lexems);
    test_assert(parse_source_line_no(&l)==0,
                "Renvoie 0 pour une liste contenant dir::line complet");
    test_assert(list_is_empty(l),
                "Le lexeme suivant est bien vide");
    list_delete(l, lexem_delete);

    lexems = list_new();
    lexems=enqueue(lexems, lexem_new("dir::line", ".line", 1, 0));
    lexems=enqueue(lexems, lexem_new("symbol", "asd", 1, 10));
    l = queue_to_list(lexems);
    test_assert(parse_source_line_no(&l)==1,
                "Renvoie 1 pour une liste contenant dir::line sans argument (erreur d'utilisation de directive)");
    test_assert(lexem_type_strict(lexem_peek(&l), "symbol"),
                "Le lexeme suivant est bien un symbole");
    list_delete(l, lexem_delete);
}

static void test_parse_label() {
    test_suite("Test of label parsing");

    queue_t lexems = list_new();
    lexems=enqueue(lexems, lexem_new("symbol", "asd", 1, 0));
    lexems=enqueue(lexems, lexem_new("blank", "  ", 1, 3));
    lexems=enqueue(lexems, lexem_new("colon", ":", 1, 5));
    lexems=enqueue(lexems, lexem_new("newline", "\n\n", 1, 6));
    list_t l = queue_to_list(lexems);
    test_assert(parse_label(&l)==0,
                "Renvoie 0 pour une liste contenant label complet");
    test_assert(lexem_type_strict(lexem_peek(&l), "newline"),
                "Le lexeme suivant est bien un newline");
    list_delete(l, lexem_delete);

    lexems = list_new();
    lexems=enqueue(lexems, lexem_new("symbol", "asd", 1, 0));
    lexems=enqueue(lexems, lexem_new("number::uint", "123", 2, 0));
    l = queue_to_list(lexems);
    test_assert(parse_label(&l)==1,
                "Renvoie 1 pour une liste contenant label sans colon (erreur d'utilisation directive)");
    test_assert(lexem_type_strict(lexem_peek(&l), "number::uint"),
                "Le lexeme suivant est bien un nombre");
    list_delete(l, lexem_delete);
}

static void test_parse_assembly_line() {
    test_suite("Test of assembly-line parsing");

    queue_t lexems = list_new();
    lexems=enqueue(lexems, lexem_new("insn::0", "PRINT_ITEM", 1, 0));
    lexems=enqueue(lexems, lexem_new("newline", "\n", 1, 10));
    list_t l = queue_to_list(lexems);
    test_assert(parse_assembly_line(&l)==0,
                "Renvoie 0 pour une liste contenant assembly line complet");
    test_assert(lexem_type_strict(lexem_peek(&l), "newline"),
                "Le lexeme suivant est bien un newline");
    list_delete(l, lexem_delete);

    lexems = list_new();
    lexems=enqueue(lexems, lexem_new("dir::line", ".line", 1, 0));
    lexems=enqueue(lexems, lexem_new("blank", " ", 1, 5));
    lexems=enqueue(lexems, lexem_new("integer::dec", "123", 1, 6));
    lexems=enqueue(lexems, lexem_new("newline", "\n", 1, 8));
    l = queue_to_list(lexems);
    test_assert(parse_assembly_line(&l)==0,
                "Renvoie 0 pour une liste contenant assembly line complet");
    test_assert(lexem_type_strict(lexem_peek(&l), "newline"),
                "Le lexeme suivant est bien un newline");
    list_delete(l, lexem_delete);

    lexems = list_new();
    lexems=enqueue(lexems, lexem_new("symbol", "asd", 1, 0));
    lexems=enqueue(lexems, lexem_new("blank", "  ", 1, 3));
    lexems=enqueue(lexems, lexem_new("colon", ":", 1, 5));
    lexems=enqueue(lexems, lexem_new("newline", "\n", 1, 6));
    l = queue_to_list(lexems);
    test_assert(parse_assembly_line(&l)==0,
                "Renvoie 0 pour une liste contenant assembly line complet");
    test_assert(lexem_type_strict(lexem_peek(&l), "newline"),
                "Le lexeme suivant est bien un newline");
    list_delete(l, lexem_delete);
}

static void test_parse_code() {
    test_suite("Test of code parsing");

    queue_t lexems = list_new();
    lexems=enqueue(lexems, lexem_new("dir::text", ".text", 1, 0));
    lexems=enqueue(lexems, lexem_new("newline", "\n", 1, 5));
    lexems=enqueue(lexems, lexem_new("insn::0", "", 2, 0));
    lexems=enqueue(lexems, lexem_new("newline", "\n", 2, 10));
    lexems=enqueue(lexems, lexem_new("dir::set", ".set", 3, 0));

    list_t l = queue_to_list(lexems);
    test_assert(parse_code(&l)==0,
                "Renvoie 0 pour une liste contenant code complet");
    test_assert(lexem_type_strict(lexem_peek(&l), "dir::set"),
                "Le lexeme suivant est bien un directive .set");
    list_delete(l, lexem_delete);

    lexems = list_new();
    lexems=enqueue(lexems, lexem_new("dir::text", ".text", 1, 0));
    lexems=enqueue(lexems, lexem_new("newline", "\n", 1, 5));
    lexems=enqueue(lexems, lexem_new("insn::0", "", 2, 0));
    lexems=enqueue(lexems, lexem_new("newline", "\n", 2, 10));
    lexems=enqueue(lexems, lexem_new("symbol", "asd", 3, 0));
    lexems=enqueue(lexems, lexem_new("blank", "  ", 3, 3));
    lexems=enqueue(lexems, lexem_new("colon", ":", 3, 5));
    lexems=enqueue(lexems, lexem_new("newline", "\n", 3, 6));
    lexems=enqueue(lexems, lexem_new("dir::line", ".line", 4, 0));
    lexems=enqueue(lexems, lexem_new("blank", " ", 4, 5));
    lexems=enqueue(lexems, lexem_new("integer::dec", "123", 4, 6));
    lexems=enqueue(lexems, lexem_new("newline", "\n", 4, 9));
    lexems=enqueue(lexems, lexem_new("dir::text", ".text", 5, 0));
    l = queue_to_list(lexems);
    test_assert(parse_code(&l)==0,
                "Renvoie 0 pour une liste contenant code complet");
    test_assert(lexem_type_strict(lexem_peek(&l), "dir::text"),
                "Le lexeme suivant est bien un directive .text");
    list_delete(l, lexem_delete);

    lexems = list_new();
    lexems=enqueue(lexems, lexem_new("dir::text", ".text", 1, 0));
    lexems=enqueue(lexems, lexem_new("newline", "\n", 1, 5));
    lexems=enqueue(lexems, lexem_new("insn::0", "", 2, 0));
    lexems=enqueue(lexems, lexem_new("newline", "\n", 2, 10));
    lexems=enqueue(lexems, lexem_new("symbol", "asd", 3, 0));
    lexems=enqueue(lexems, lexem_new("blank", "  ", 3, 3));
    lexems=enqueue(lexems, lexem_new("colon", ":", 3, 5));
    lexems=enqueue(lexems, lexem_new("symbol", "ab", 3, 6));
    l = queue_to_list(lexems);
    test_assert(parse_code(&l)==-1,
                "Renvoie -1 pour une liste contenant code sans newline");
    test_assert(lexem_type_strict(lexem_peek(&l), "symbol"),
                "Le lexeme suivant est bien un symbole");
    list_delete(l, lexem_delete);
}

static void test_parse_cellvars() {
    test_suite("Test of cellvars parsing");

    queue_t lexems = list_new();
    lexems=enqueue(lexems, lexem_new("dir::cellvars", ".cellvars", 1, 0));
    lexems=enqueue(lexems, lexem_new("newline", "\n", 1, 10));
    lexems=enqueue(lexems, lexem_new("string", "\"asd\"", 1, 10));
    lexems=enqueue(lexems, lexem_new("newline", "\n\n", 1, 13));
    lexems=enqueue(lexems, lexem_new("number::uint", "123", 3, 0));
    list_t l = queue_to_list(lexems);
    test_assert(parse_cellvars(&l)==0,
                "Renvoie 0 pour une liste contenant cellvars complet");
    test_assert(lexem_type_strict(lexem_peek(&l), "number::uint"),
                "Le lexeme suivant est bien un nombre");
    list_delete(l, lexem_delete);

    lexems = list_new();
    lexems=enqueue(lexems, lexem_new("dir::cellvars", ".cellvars", 1, 0));
    lexems=enqueue(lexems, lexem_new("symbol", "asd", 1, 10));
    lexems=enqueue(lexems, lexem_new("newline", "\n\n", 1, 13));
    lexems=enqueue(lexems, lexem_new("number::uint", "123", 3, 0));
    l = queue_to_list(lexems);
    test_assert(parse_cellvars(&l)==-1,
                "Renvoie -1 pour une liste contenant cellvars sans eol");
    test_assert(lexem_type_strict(lexem_peek(&l), "symbol"),
                "Le lexeme suivant est bien un symbole");
    list_delete(l, lexem_delete);

    lexems = list_new();
    lexems=enqueue(lexems, lexem_new("dir::cellvars", ".cellvars", 1, 0));
    lexems=enqueue(lexems, lexem_new("newline", "\n", 1, 10));
    lexems=enqueue(lexems, lexem_new("string", "\"asd\"", 2, 0));
    lexems=enqueue(lexems, lexem_new("newline", "\n\n", 2, 5));
    lexems=enqueue(lexems, lexem_new("string", "\"asd\"", 4, 0));
    lexems=enqueue(lexems, lexem_new("newline", "\n\n", 4, 5));
    l = queue_to_list(lexems);
    test_assert(parse_cellvars(&l)==0,
                "Renvoie 0 pour une liste contenant cellvars complet");
    test_assert(list_is_empty(l),
                "Le lexeme suivant est bien vide");
    list_delete(l, lexem_delete);
}

static void test_parse_freevars() {
    test_suite("Test of freevars parsing");

    queue_t lexems = list_new();
    lexems=enqueue(lexems, lexem_new("dir::freevars", ".freevars", 1, 0));
    lexems=enqueue(lexems, lexem_new("newline", "\n", 1, 10));
    lexems=enqueue(lexems, lexem_new("string", "\"asd\"", 1, 10));
    lexems=enqueue(lexems, lexem_new("newline", "\n\n", 1, 13));
    lexems=enqueue(lexems, lexem_new("number::uint", "123", 3, 0));
    list_t l = queue_to_list(lexems);
    test_assert(parse_freevars(&l)==0,
                "Renvoie 0 pour une liste contenant freevars complet");
    test_assert(lexem_type_strict(lexem_peek(&l), "number::uint"),
                "Le lexeme suivant est bien un nombre");
    list_delete(l, lexem_delete);

    lexems = list_new();
    lexems=enqueue(lexems, lexem_new("dir::freevars", ".freevars", 1, 0));
    lexems=enqueue(lexems, lexem_new("symbol", "asd", 1, 10));
    lexems=enqueue(lexems, lexem_new("newline", "\n\n", 1, 13));
    lexems=enqueue(lexems, lexem_new("number::uint", "123", 3, 0));
    l = queue_to_list(lexems);
    test_assert(parse_freevars(&l)==-1,
                "Renvoie -1 pour une liste contenant freevars sans eol");
    test_assert(lexem_type_strict(lexem_peek(&l), "symbol"),
                "Le lexeme suivant est bien un symbole");
    list_delete(l, lexem_delete);

    lexems = list_new();
    lexems=enqueue(lexems, lexem_new("dir::freevars", ".freevars", 1, 0));
    lexems=enqueue(lexems, lexem_new("newline", "\n", 1, 10));
    lexems=enqueue(lexems, lexem_new("string", "\"asd\"", 2, 0));
    lexems=enqueue(lexems, lexem_new("newline", "\n\n", 2, 5));
    lexems=enqueue(lexems, lexem_new("string", "\"asd\"", 4, 0));
    lexems=enqueue(lexems, lexem_new("newline", "\n\n", 4, 5));
    l = queue_to_list(lexems);
    test_assert(parse_freevars(&l)==0,
                "Renvoie 0 pour une liste contenant freevars complet");
    test_assert(list_is_empty(l),
                "Le lexeme suivant est bien vide");
    list_delete(l, lexem_delete);
}

static void test_parse_varnames() {
    test_suite("Test of varnames parsing");

    queue_t lexems = list_new();
    lexems=enqueue(lexems, lexem_new("dir::varnames", ".varnames", 1, 0));
    lexems=enqueue(lexems, lexem_new("newline", "\n", 1, 10));
    lexems=enqueue(lexems, lexem_new("string", "\"asd\"", 1, 10));
    lexems=enqueue(lexems, lexem_new("newline", "\n\n", 1, 13));
    lexems=enqueue(lexems, lexem_new("number::uint", "123", 3, 0));
    list_t l = queue_to_list(lexems);
    test_assert(parse_varnames(&l)==0,
                "Renvoie 0 pour une liste contenant varnames complet");
    test_assert(lexem_type_strict(lexem_peek(&l), "number::uint"),
                "Le lexeme suivant est bien un nombre");
    list_delete(l, lexem_delete);

    lexems = list_new();
    lexems=enqueue(lexems, lexem_new("dir::varnames", ".varnames", 1, 0));
    lexems=enqueue(lexems, lexem_new("symbol", "asd", 1, 10));
    lexems=enqueue(lexems, lexem_new("newline", "\n\n", 1, 13));
    lexems=enqueue(lexems, lexem_new("number::uint", "123", 3, 0));
    l = queue_to_list(lexems);
    test_assert(parse_varnames(&l)==-1,
                "Renvoie -1 pour une liste contenant varnames sans eol");
    test_assert(lexem_type_strict(lexem_peek(&l), "symbol"),
                "Le lexeme suivant est bien un symbole");
    list_delete(l, lexem_delete);

    lexems = list_new();
    lexems=enqueue(lexems, lexem_new("dir::varnames", ".varnames", 1, 0));
    lexems=enqueue(lexems, lexem_new("newline", "\n", 1, 9));
    lexems=enqueue(lexems, lexem_new("string", "\"asd\"", 2, 0));
    lexems=enqueue(lexems, lexem_new("newline", "\n\n", 2, 5));
    lexems=enqueue(lexems, lexem_new("string", "\"asd\"", 4, 0));
    lexems=enqueue(lexems, lexem_new("newline", "\n\n", 4, 5));
    l = queue_to_list(lexems);
    test_assert(parse_varnames(&l)==0,
                "Renvoie 0 pour une liste contenant varnames complet");
    test_assert(list_is_empty(l),
                "Le lexeme suivant est bien vide");
    list_delete(l, lexem_delete);
}

static void test_parse_names() {
    test_suite("Test of names parsing");

    queue_t lexems = list_new();
    lexems=enqueue(lexems, lexem_new("dir::names", ".names", 1, 0));
    lexems=enqueue(lexems, lexem_new("newline", "\n", 1, 10));
    lexems=enqueue(lexems, lexem_new("string", "\"asd\"", 1, 10));
    lexems=enqueue(lexems, lexem_new("newline", "\n\n", 1, 13));
    lexems=enqueue(lexems, lexem_new("number::uint", "123", 3, 0));
    list_t l = queue_to_list(lexems);
    test_assert(parse_names(&l)==0,
                "Renvoie 0 pour une liste contenant names complet");
    test_assert(lexem_type_strict(lexem_peek(&l), "number::uint"),
                "Le lexeme suivant est bien un nombre");
    list_delete(l, lexem_delete);

    lexems = list_new();
    lexems=enqueue(lexems, lexem_new("dir::names", ".names", 1, 0));
    lexems=enqueue(lexems, lexem_new("symbol", "asd", 1, 10));
    lexems=enqueue(lexems, lexem_new("newline", "\n\n", 1, 13));
    lexems=enqueue(lexems, lexem_new("number::uint", "123", 3, 0));
    l = queue_to_list(lexems);
    test_assert(parse_names(&l)==-1,
                "Renvoie -1 pour une liste contenant names sans eol");
    test_assert(lexem_type_strict(lexem_peek(&l), "symbol"),
                "Le lexeme suivant est bien un symbole");
    list_delete(l, lexem_delete);
}

static void test_parse_tuple() {
    test_suite("Test of tuple parsing");

    queue_t lexems = list_new();
    lexems=enqueue(lexems, lexem_new("paren::left", "(", 1, 0));
    lexems=enqueue(lexems, lexem_new("integer::dec", "123", 1, 1));
    lexems=enqueue(lexems, lexem_new("paren::right", ")", 1, 4));
    lexems=enqueue(lexems, lexem_new("newline", "\n", 1, 5));
    list_t l = queue_to_list(lexems);
    test_assert(parse_tuple(&l)==0,
                "Renvoie 0 pour une liste contenant tuple complet");
    test_assert(lexem_type_strict(lexem_peek(&l), "newline"),
                "Le lexeme suivant est bien un newline");
    list_delete(l, lexem_delete);

    lexems = list_new();
    lexems=enqueue(lexems, lexem_new("paren::left", "(", 1, 0));
    lexems=enqueue(lexems, lexem_new("integer::dec", "123", 1, 1));
    l = queue_to_list(lexems);
    test_assert(parse_tuple(&l)==-1,
                "Renvoie -1 pour une liste contenant tuple sans paren::right");
    test_assert(list_is_empty(l),
                "Le lexeme suivant est bien vide");
    list_delete(l, lexem_delete);
}

static void test_parse_list() {
    test_suite("Test of list parsing");

    queue_t lexems = list_new();
    lexems=enqueue(lexems, lexem_new("brack::left", "[", 1, 0));
    lexems=enqueue(lexems, lexem_new("integer::dec", "123", 1, 1));
    lexems=enqueue(lexems, lexem_new("brack::right", "]", 1, 4));
    lexems=enqueue(lexems, lexem_new("newline", "\n", 1, 5));
    list_t l = queue_to_list(lexems);
    test_assert(parse_list(&l)==0,
                "Renvoie 0 pour une liste contenant list complet");
    test_assert(lexem_type_strict(lexem_peek(&l), "newline"),
                "Le lexeme suivant est bien un newline");
    list_delete(l, lexem_delete);

    lexems = list_new();
    lexems=enqueue(lexems, lexem_new("brack::left", "[", 1, 0));
    lexems=enqueue(lexems, lexem_new("integer::dec", "123", 1, 1));
    l = queue_to_list(lexems);
    test_assert(parse_list(&l)==-1,
                "Renvoie -1 pour une liste contenant tuple sans brack::right");
    test_assert(list_is_empty(l),
                "Le lexeme suivant est bien vide");
    list_delete(l, lexem_delete);
}

static void test_parse_constant() {
    test_suite("Test of constant parsing");

    queue_t lexems = list_new();
    lexems=enqueue(lexems, lexem_new("integer", "123", 1, 0));
    list_t l = queue_to_list(lexems);
    test_assert(parse_constant(&l)==0,
                "Renvoie 0 pour une liste contenant integer complet");
    test_assert(list_is_empty(l),
                "La liste est vide après avoir trouvé integer");
    list_delete(l, lexem_delete);

    lexems = list_new();
    lexems=enqueue(lexems, lexem_new("float", "123.456", 1, 0));
    l = queue_to_list(lexems);
    test_assert(parse_constant(&l)==0,
                "Renvoie 0 pour une liste contenant float complet");
    test_assert(list_is_empty(l),
                "La liste est vide après avoir trouvé float");
    list_delete(l, lexem_delete);

    lexems = list_new();
    lexems=enqueue(lexems, lexem_new("string", "\"asd\"", 1, 0));
    l = queue_to_list(lexems);
    test_assert(parse_constant(&l)==0,
                "Renvoie 0 pour une liste contenant string complet");
    test_assert(list_is_empty(l),
                "La liste est vide après avoir trouvé string");
    list_delete(l, lexem_delete);

    lexems = list_new();
    lexems=enqueue(lexems, lexem_new("pycst", "None", 1, 0));
    l = queue_to_list(lexems);
    test_assert(parse_constant(&l)==0,
                "Renvoie 0 pour une liste contenant pycst complet");
    test_assert(list_is_empty(l),
                "La liste est vide après avoir trouvé pycst");
    list_delete(l, lexem_delete);

    lexems = list_new();
    lexems=enqueue(lexems, lexem_new("paren::left", "(", 1, 0));
    lexems=enqueue(lexems, lexem_new("integer::dec", "123", 1, 1));
    lexems=enqueue(lexems, lexem_new("paren::right", ")", 1, 4));
    l = queue_to_list(lexems);
    test_assert(parse_constant(&l)==0,
                "Renvoie 0 pour une liste contenant tuple complet");
    test_assert(list_is_empty(l),
                "La liste est vide après avoir trouvé tuple");
    list_delete(l, lexem_delete);

    lexems = list_new();
    lexems=enqueue(lexems, lexem_new("brack::left", "[", 1, 0));
    lexems=enqueue(lexems, lexem_new("integer::dec", "123", 1, 1));
    lexems=enqueue(lexems, lexem_new("brack::right", "]", 1, 4));
    l = queue_to_list(lexems);
    test_assert(parse_constant(&l)==0,
                "Renvoie 0 pour une liste contenant list complet");
    test_assert(list_is_empty(l),
                "La liste est vide après avoir trouvé list");
    list_delete(l, lexem_delete);

    lexems = list_new();
    lexems=enqueue(lexems, lexem_new("symbol", "asd", 1, 0));
    l = queue_to_list(lexems);
    test_assert(parse_constant(&l)==-1,
                "Renvoie -1 pour une liste contenant symbol");
    test_assert(lexem_type_strict(lexem_peek(&l), "symbol"),
                "Le lexeme suivant est bien un symbole");
    list_delete(l, lexem_delete);
}

static void test_parse_constants() {
    test_suite("Test of constants parsing");

    queue_t lexems = list_new();
    lexems=enqueue(lexems, lexem_new("dir::consts", ".constants", 1, 0));
    lexems=enqueue(lexems, lexem_new("newline", "\n", 1, 10));
    lexems=enqueue(lexems, lexem_new("integer", "123", 2, 0));
    lexems=enqueue(lexems, lexem_new("newline", "\n\n", 2, 3));
    lexems=enqueue(lexems, lexem_new("float", "12.3", 4, 0));
    lexems=enqueue(lexems, lexem_new("newline", "\n\n", 4, 3));
    list_t l = queue_to_list(lexems);
    test_assert(parse_constants(&l)==0,
                "Renvoie 0 pour une liste contenant constants complet");
    test_assert(list_is_empty(l),
                "Le lexeme suivant est bien vide");
    list_delete(l, lexem_delete);

    lexems = list_new();
    lexems=enqueue(lexems, lexem_new("dir::consts", ".constants", 1, 0));
    lexems=enqueue(lexems, lexem_new("float", "123.456", 1, 10));

    l = queue_to_list(lexems);
    test_assert(parse_constants(&l)==-1,
                "Renvoie -1 pour une liste contenant constants sans eol");
    test_assert(lexem_type_strict(lexem_peek(&l), "float"),
                "Le lexeme suivant est bien un float");
    list_delete(l, lexem_delete);
}

static void test_parse_interned_strings() {
    test_suite("Test of interned-strings parsing");

    queue_t lexems = list_new();
    lexems=enqueue(lexems, lexem_new("dir::interned", ".interned", 1, 0));
    lexems=enqueue(lexems, lexem_new("newline", "\n", 1, 10));
    lexems=enqueue(lexems, lexem_new("string", "\"asd\"", 2, 0));
    lexems=enqueue(lexems, lexem_new("newline", "\n\n", 2, 5));
    lexems=enqueue(lexems, lexem_new("string", "\"asd\"", 4, 0));
    lexems=enqueue(lexems, lexem_new("newline", "\n\n", 4, 5));
    list_t l = queue_to_list(lexems);
    test_assert(parse_interned_strings(&l)==0,
                "Renvoie 0 pour une liste contenant interned-strings complet");
    test_assert(list_is_empty(l),
                "Le lexeme suivant est bien vide");
    list_delete(l, lexem_delete);

    lexems = list_new();
    lexems=enqueue(lexems, lexem_new("dir::interned", ".interned", 1, 0));
    lexems=enqueue(lexems, lexem_new("symbol", "asd", 1, 10));
    lexems=enqueue(lexems, lexem_new("newline", "\n\n", 1, 13));
    lexems=enqueue(lexems, lexem_new("number::uint", "123", 3, 0));
    l = queue_to_list(lexems);
    test_assert(parse_interned_strings(&l)==-1,
                "Renvoie -1 pour une liste contenant interned-strings sans eol");
    test_assert(lexem_type_strict(lexem_peek(&l), "symbol"),
                "Le lexeme suivant est bien un symbole");
    list_delete(l, lexem_delete);
}

static void test_parse_set_arg_count() {
    test_suite("Test of set-arg-count parsing");

    queue_t lexems = list_new();
    lexems=enqueue(lexems, lexem_new("dir::set", ".set", 1, 0));
    lexems=enqueue(lexems, lexem_new("blank", " ", 1, 5));
    lexems=enqueue(lexems, lexem_new("symbol", "arg_count", 1, 6));
    lexems=enqueue(lexems, lexem_new("blank", " ", 1, 15));
    lexems=enqueue(lexems, lexem_new("integer::dec", "123", 1, 16));
    lexems=enqueue(lexems, lexem_new("newline", "\n", 1, 19));
    lexems=enqueue(lexems, lexem_new("dir::set", ".set", 2, 0));
    list_t l = queue_to_list(lexems);
    test_assert(parse_set_arg_count(&l)==0,
                "Renvoie 0 pour une liste contenant set-arg-count complet");
    test_assert(lexem_type_strict(lexem_peek(&l), "dir::set"),
                "Le lexeme suivant est bien un directive .set");
    list_delete(l, lexem_delete);

    lexems = list_new();
    lexems=enqueue(lexems, lexem_new("dir::set", ".set", 1, 0));
    lexems=enqueue(lexems, lexem_new("blank", " ", 1, 5));
    lexems=enqueue(lexems, lexem_new("symbol", "arg_count", 1, 6));
    lexems=enqueue(lexems, lexem_new("blank", " ", 1, 15));
    lexems=enqueue(lexems, lexem_new("newline", "\n", 1, 16));
    lexems=enqueue(lexems, lexem_new("dir::set", ".set", 2, 0));
    l = queue_to_list(lexems);
    test_assert(parse_set_arg_count(&l)==-1,
                "Renvoie -1 pour une liste contenant set-arg-count sans argument");
    test_assert(lexem_type_strict(lexem_peek(&l), "newline"),
                "Le lexeme suivant est bien un newline");
    list_delete(l, lexem_delete);
}

static void test_parse_set_stack_size() {
    test_suite("Test of set-stack-size parsing");

    queue_t lexems = list_new();
    lexems=enqueue(lexems, lexem_new("dir::set", ".set", 1, 0));
    lexems=enqueue(lexems, lexem_new("blank", " ", 1, 5));
    lexems=enqueue(lexems, lexem_new("symbol", "stack_size", 1, 6));
    lexems=enqueue(lexems, lexem_new("blank", " ", 1, 16));
    lexems=enqueue(lexems, lexem_new("integer::dec", "123", 1, 17));
    lexems=enqueue(lexems, lexem_new("newline", "\n", 1, 20));
    lexems=enqueue(lexems, lexem_new("dir::set", ".set", 2, 0));
    list_t l = queue_to_list(lexems);
    test_assert(parse_set_stack_size(&l)==0,
                "Renvoie 0 pour une liste contenant set-stack-size complet");
    test_assert(lexem_type_strict(lexem_peek(&l), "dir::set"),
                "Le lexeme suivant est bien un directive .set");
    list_delete(l, lexem_delete);

    lexems = list_new();
    lexems=enqueue(lexems, lexem_new("dir::set", ".set", 1, 0));
    lexems=enqueue(lexems, lexem_new("blank", " ", 1, 5));
    lexems=enqueue(lexems, lexem_new("symbol", "stack_size", 1, 6));
    lexems=enqueue(lexems, lexem_new("blank", " ", 1, 16));
    lexems=enqueue(lexems, lexem_new("dir::set", ".set", 2, 0));
    l = queue_to_list(lexems);
    test_assert(parse_set_stack_size(&l)==-1,
                "Renvoie -1 pour une liste contenant set-stack-size sans argument");
    test_assert(lexem_type_strict(lexem_peek(&l), "dir::set"),
                "Le lexeme suivant est bien un directive .set");
    list_delete(l, lexem_delete);
}

static void test_parse_set_name() {
    test_suite("Test of set-name parsing");

    queue_t lexems = list_new();
    lexems=enqueue(lexems, lexem_new("dir::set", ".set", 1, 0));
    lexems=enqueue(lexems, lexem_new("blank", " ", 1, 5));
    lexems=enqueue(lexems, lexem_new("symbol", "name", 1, 6));
    lexems=enqueue(lexems, lexem_new("blank", " ", 1, 10));
    lexems=enqueue(lexems, lexem_new("string", "\"asd\"", 1, 11));
    lexems=enqueue(lexems, lexem_new("newline", "\n", 1, 16));
    lexems=enqueue(lexems, lexem_new("dir::set", ".set", 2, 0));
    list_t l = queue_to_list(lexems);
    test_assert(parse_set_name(&l)==0,
                "Renvoie 0 pour une liste contenant set-name complet");
    test_assert(lexem_type_strict(lexem_peek(&l), "dir::set"),
                "Le lexeme suivant est bien un directive .set");
    list_delete(l, lexem_delete);

    lexems = list_new();
    lexems=enqueue(lexems, lexem_new("dir::set", ".set", 1, 0));
    lexems=enqueue(lexems, lexem_new("blank", " ", 1, 5));
    lexems=enqueue(lexems, lexem_new("symbol", "name", 1, 6));
    lexems=enqueue(lexems, lexem_new("blank", " ", 1, 10));
    lexems=enqueue(lexems, lexem_new("newline", "\n", 1, 11));
    lexems=enqueue(lexems, lexem_new("dir::set", ".set", 2, 0));
    l = queue_to_list(lexems);
    test_assert(parse_set_name(&l)==-1,
                "Renvoie -1 pour une liste contenant set-name sans argument");
    test_assert(lexem_type_strict(lexem_peek(&l), "newline"),
                "Le lexeme suivant est bien un newline");
    list_delete(l, lexem_delete);    
}

static void test_parse_set_filename() {
    test_suite("Test of set-filename parsing");

    queue_t lexems = list_new();
    lexems=enqueue(lexems, lexem_new("dir::set", ".set", 1, 0));
    lexems=enqueue(lexems, lexem_new("blank", " ", 1, 5));
    lexems=enqueue(lexems, lexem_new("symbol", "filename", 1, 6));
    lexems=enqueue(lexems, lexem_new("blank", " ", 1, 14));
    lexems=enqueue(lexems, lexem_new("string", "\"asd\"", 1, 15));
    lexems=enqueue(lexems, lexem_new("newline", "\n", 1, 18));
    lexems=enqueue(lexems, lexem_new("dir::set", ".set", 2, 0));
    list_t l = queue_to_list(lexems);
    test_assert(parse_set_filename(&l)==0,
                "Renvoie 0 pour une liste contenant set-filename complet");
    test_assert(lexem_type_strict(lexem_peek(&l), "dir::set"),
                "Le lexeme suivant est bien un directive .set");
    list_delete(l, lexem_delete);

    lexems = list_new();
    lexems=enqueue(lexems, lexem_new("dir::set", ".set", 1, 0));
    lexems=enqueue(lexems, lexem_new("blank", " ", 1, 5));
    lexems=enqueue(lexems, lexem_new("symbol", "filename", 1, 6));
    lexems=enqueue(lexems, lexem_new("blank", " ", 1, 14));
    lexems=enqueue(lexems, lexem_new("dir::set", ".set", 2, 0));
    l = queue_to_list(lexems);
    test_assert(parse_set_filename(&l)==-1,
                "Renvoie -1 pour une liste contenant set-filename sans argument");
    test_assert(lexem_type_strict(lexem_peek(&l), "dir::set"),
                "Le lexeme suivant est bien un directive .set");
    list_delete(l, lexem_delete);
}

static void test_parse_set_flags() {
    test_suite("Test of set-flags parsing");

    queue_t lexems = list_new();
    lexems=enqueue(lexems, lexem_new("dir::set", ".set", 1, 0));
    lexems=enqueue(lexems, lexem_new("blank", " ", 1, 5));
    lexems=enqueue(lexems, lexem_new("symbol", "flags", 1, 6));
    lexems=enqueue(lexems, lexem_new("blank", " ", 1, 11));
    lexems=enqueue(lexems, lexem_new("integer::hex", "0xaf", 1, 12));
    lexems=enqueue(lexems, lexem_new("newline", "\n", 1, 16));
    lexems=enqueue(lexems, lexem_new("dir::set", ".set", 2, 0));
    list_t l = queue_to_list(lexems);
    test_assert(parse_set_flags(&l)==0,
                "Renvoie 0 pour une liste contenant set-flags complet");
    test_assert(lexem_type_strict(lexem_peek(&l), "dir::set"),
                "Le lexeme suivant est bien un directive .set");
    list_delete(l, lexem_delete);

    lexems = list_new();
    lexems=enqueue(lexems, lexem_new("dir::set", ".set", 1, 0));
    lexems=enqueue(lexems, lexem_new("blank", " ", 1, 5));
    lexems=enqueue(lexems, lexem_new("symbol", "flags", 1, 6));
    lexems=enqueue(lexems, lexem_new("blank", " ", 1, 11));
    lexems=enqueue(lexems, lexem_new("dir::set", ".set", 2, 0));
    l = queue_to_list(lexems);
    test_assert(parse_set_flags(&l)==-1,
                "Renvoie -1 pour une liste contenant set-flags sans argument");
    test_assert(lexem_type_strict(lexem_peek(&l), "dir::set"),
                "Le lexeme suivant est bien un directive .set");
    list_delete(l, lexem_delete);
}

static void test_parse_set_version_pyvm() {
    test_suite("Test of set-version-pyvm parsing");

    queue_t lexems = list_new();
    lexems=enqueue(lexems, lexem_new("dir::set", ".set", 1, 0));
    lexems=enqueue(lexems, lexem_new("blank", " ", 1, 5));
    lexems=enqueue(lexems, lexem_new("symbol", "version_pyvm", 1, 6));
    lexems=enqueue(lexems, lexem_new("blank", " ", 1, 18));
    lexems=enqueue(lexems, lexem_new("integer::dec", "123", 1, 19));
    lexems=enqueue(lexems, lexem_new("newline", "\n", 1, 22));
    lexems=enqueue(lexems, lexem_new("dir::set", ".set", 2, 0));
    list_t l = queue_to_list(lexems);
    test_assert(parse_set_version_pyvm(&l)==0,
                "Renvoie 0 pour une liste contenant set-version-pyvm complet");
    test_assert(lexem_type_strict(lexem_peek(&l), "dir::set"),
                "Le lexeme suivant est bien un directive .set");
    list_delete(l, lexem_delete);

    lexems = list_new();
    lexems=enqueue(lexems, lexem_new("dir::set", ".set", 1, 0));
    lexems=enqueue(lexems, lexem_new("blank", " ", 1, 5));
    lexems=enqueue(lexems, lexem_new("symbol", "version_pyvm", 1, 6));
    lexems=enqueue(lexems, lexem_new("blank", " ", 1, 18));
    lexems=enqueue(lexems, lexem_new("dir::set", ".set", 2, 0));
    l = queue_to_list(lexems);
    test_assert(parse_set_version_pyvm(&l)==-1,
                "Renvoie -1 pour une liste contenant set-version-pyvm sans argument");
    test_assert(lexem_type_strict(lexem_peek(&l), "dir::set"),
                "Le lexeme suivant est bien un directive .set");
    list_delete(l, lexem_delete);
}

static void test_parse_set_directives() {
    test_suite("Test of set-directives parsing");

    queue_t lexems = list_new();
    lexems=enqueue(lexems, lexem_new("dir::set", "set", 1, 0));
    lexems=enqueue(lexems, lexem_new("blank", " ", 1, 3));
    lexems=enqueue(lexems, lexem_new("symbol", "version_pyvm", 1, 4));
    lexems=enqueue(lexems, lexem_new("blank", " ", 1, 16));
    lexems=enqueue(lexems, lexem_new("integer::dec", "661204", 1, 17));
    lexems=enqueue(lexems, lexem_new("newline", "\n", 1, 23));
    lexems=enqueue(lexems, lexem_new("dir::set", "set", 2, 0));
    lexems=enqueue(lexems, lexem_new("blank", " ", 2, 3));
    lexems=enqueue(lexems, lexem_new("symbol", "flags", 2, 4));
    lexems=enqueue(lexems, lexem_new("blank", " ", 2, 9));
    lexems=enqueue(lexems, lexem_new("integer::hex", "0xaf", 2, 10));
    lexems=enqueue(lexems, lexem_new("newline", "\n", 2, 14));
    lexems=enqueue(lexems, lexem_new("dir::set", "set", 3, 0));
    lexems=enqueue(lexems, lexem_new("blank", " ", 3, 3));
    lexems=enqueue(lexems, lexem_new("symbol", "filename", 3, 4));
    lexems=enqueue(lexems, lexem_new("blank", " ", 3, 12));
    lexems=enqueue(lexems, lexem_new("string", "\"test.py\"", 3, 13));
    lexems=enqueue(lexems, lexem_new("newline", "\n", 3, 20));
    lexems=enqueue(lexems, lexem_new("dir::set", "set", 4, 0));
    lexems=enqueue(lexems, lexem_new("blank", " ", 4, 3));
    lexems=enqueue(lexems, lexem_new("symbol", "name", 4, 4));
    lexems=enqueue(lexems, lexem_new("blank", " ", 4, 8));
    lexems=enqueue(lexems, lexem_new("string", "\"test\"", 4, 9));
    lexems=enqueue(lexems, lexem_new("newline", "\n", 4, 13));
    lexems=enqueue(lexems, lexem_new("dir::set", "set", 5, 0));
    lexems=enqueue(lexems, lexem_new("blank", " ", 5, 3));
    lexems=enqueue(lexems, lexem_new("symbol", "stack_size", 5, 4));
    lexems=enqueue(lexems, lexem_new("blank", " ", 5, 14));
    lexems=enqueue(lexems, lexem_new("integer::dec", "123", 5, 15));
    lexems=enqueue(lexems, lexem_new("newline", "\n", 5, 18));
    lexems=enqueue(lexems, lexem_new("dir::set", "set", 6, 0));
    lexems=enqueue(lexems, lexem_new("blank", " ", 6, 3));
    lexems=enqueue(lexems, lexem_new("symbol", "arg_count", 6, 4));
    lexems=enqueue(lexems, lexem_new("blank", " ", 6, 13));
    lexems=enqueue(lexems, lexem_new("integer::dec", "0", 6, 14));
    lexems=enqueue(lexems, lexem_new("newline", "\n", 6, 15));
    list_t l = queue_to_list(lexems);
    test_assert(parse_set_directives(&l)==0,
                "Renvoie 0 pour une liste contenant set-directives complet");
    test_assert(list_is_empty(l),
                "Le lexeme suivant est bien vide");
    list_delete(l, lexem_delete);
}

static void test_parse_prologue() {
    test_suite("Test of prologue parsing");

    queue_t lexems = list_new();
    lexems=enqueue(lexems, lexem_new("dir::set", "set", 1, 0));
    lexems=enqueue(lexems, lexem_new("blank", " ", 1, 3));
    lexems=enqueue(lexems, lexem_new("symbol", "version_pyvm", 1, 4));
    lexems=enqueue(lexems, lexem_new("blank", " ", 1, 16));
    lexems=enqueue(lexems, lexem_new("integer::dec", "661204", 1, 17));
    lexems=enqueue(lexems, lexem_new("newline", "\n", 1, 23));
    lexems=enqueue(lexems, lexem_new("dir::set", "set", 2, 0));
    lexems=enqueue(lexems, lexem_new("blank", " ", 2, 3));
    lexems=enqueue(lexems, lexem_new("symbol", "flags", 2, 4));
    lexems=enqueue(lexems, lexem_new("blank", " ", 2, 9));
    lexems=enqueue(lexems, lexem_new("integer::hex", "0xaf", 2, 10));
    lexems=enqueue(lexems, lexem_new("newline", "\n", 2, 14));
    lexems=enqueue(lexems, lexem_new("dir::set", "set", 3, 0));
    lexems=enqueue(lexems, lexem_new("blank", " ", 3, 3));
    lexems=enqueue(lexems, lexem_new("symbol", "filename", 3, 4));
    lexems=enqueue(lexems, lexem_new("blank", " ", 3, 12));
    lexems=enqueue(lexems, lexem_new("string", "\"test.py\"", 3, 13));
    lexems=enqueue(lexems, lexem_new("newline", "\n", 3, 20));
    lexems=enqueue(lexems, lexem_new("dir::set", "set", 4, 0));
    lexems=enqueue(lexems, lexem_new("blank", " ", 4, 3));
    lexems=enqueue(lexems, lexem_new("symbol", "name", 4, 4));
    lexems=enqueue(lexems, lexem_new("blank", " ", 4, 8));
    lexems=enqueue(lexems, lexem_new("string", "\"test\"", 4, 9));
    lexems=enqueue(lexems, lexem_new("newline", "\n", 4, 13));
    lexems=enqueue(lexems, lexem_new("dir::set", "set", 5, 0));
    lexems=enqueue(lexems, lexem_new("blank", " ", 5, 3));
    lexems=enqueue(lexems, lexem_new("symbol", "stack_size", 5, 4));
    lexems=enqueue(lexems, lexem_new("blank", " ", 5, 14));
    lexems=enqueue(lexems, lexem_new("integer::dec", "123", 5, 15));
    lexems=enqueue(lexems, lexem_new("newline", "\n", 5, 18));
    lexems=enqueue(lexems, lexem_new("dir::set", "set", 6, 0));
    lexems=enqueue(lexems, lexem_new("blank", " ", 6, 3));
    lexems=enqueue(lexems, lexem_new("symbol", "arg_count", 6, 4));
    lexems=enqueue(lexems, lexem_new("blank", " ", 6, 13));
    lexems=enqueue(lexems, lexem_new("integer::dec", "0", 6, 14));
    lexems=enqueue(lexems, lexem_new("newline", "\n", 6, 15));
    lexems=enqueue(lexems, lexem_new("dir::interned", ".interned", 7, 0));
    lexems=enqueue(lexems, lexem_new("newline", "\n", 7, 10));
    lexems=enqueue(lexems, lexem_new("string", "\"test\"", 8, 0));
    lexems=enqueue(lexems, lexem_new("newline", "\n", 8, 6));
    lexems=enqueue(lexems, lexem_new("dir::consts", ".consts", 9, 0));
    lexems=enqueue(lexems, lexem_new("newline", "\n", 9, 8));
    lexems=enqueue(lexems, lexem_new("integer", "123", 10, 0));
    lexems=enqueue(lexems, lexem_new("newline", "\n", 10, 3));
    list_t l = queue_to_list(lexems);
    test_assert(parse_prologue(&l)==0,
                "Renvoie 0 pour une liste contenant prologue complet");
    test_assert(list_is_empty(l),
                "Le lexeme suivant est bien vide");
    list_delete(l, lexem_delete);
}

static void test_parse_pys() {
    test_suite("Test of pys parsing");

    queue_t lexems = list_new();
    lexems=enqueue(lexems, lexem_new("dir::set", "set", 1, 0));
    lexems=enqueue(lexems, lexem_new("blank", " ", 1, 3));
    lexems=enqueue(lexems, lexem_new("symbol", "version_pyvm", 1, 4));
    lexems=enqueue(lexems, lexem_new("blank", " ", 1, 16));
    lexems=enqueue(lexems, lexem_new("integer::dec", "661204", 1, 17));
    lexems=enqueue(lexems, lexem_new("newline", "\n", 1, 23));
    lexems=enqueue(lexems, lexem_new("dir::set", "set", 2, 0));
    lexems=enqueue(lexems, lexem_new("blank", " ", 2, 3));
    lexems=enqueue(lexems, lexem_new("symbol", "flags", 2, 4));
    lexems=enqueue(lexems, lexem_new("blank", " ", 2, 9));
    lexems=enqueue(lexems, lexem_new("integer::hex", "0xaf", 2, 10));
    lexems=enqueue(lexems, lexem_new("newline", "\n", 2, 14));
    lexems=enqueue(lexems, lexem_new("dir::set", "set", 3, 0));
    lexems=enqueue(lexems, lexem_new("blank", " ", 3, 3));
    lexems=enqueue(lexems, lexem_new("symbol", "filename", 3, 4));
    lexems=enqueue(lexems, lexem_new("blank", " ", 3, 12));
    lexems=enqueue(lexems, lexem_new("string", "\"test.py\"", 3, 13));
    lexems=enqueue(lexems, lexem_new("newline", "\n", 3, 20));
    lexems=enqueue(lexems, lexem_new("dir::set", "set", 4, 0));
    lexems=enqueue(lexems, lexem_new("blank", " ", 4, 3));
    lexems=enqueue(lexems, lexem_new("symbol", "name", 4, 4));
    lexems=enqueue(lexems, lexem_new("blank", " ", 4, 8));
    lexems=enqueue(lexems, lexem_new("string", "\"test\"", 4, 9));
    lexems=enqueue(lexems, lexem_new("newline", "\n", 4, 13));
    lexems=enqueue(lexems, lexem_new("dir::set", "set", 5, 0));
    lexems=enqueue(lexems, lexem_new("blank", " ", 5, 3));
    lexems=enqueue(lexems, lexem_new("symbol", "stack_size", 5, 4));
    lexems=enqueue(lexems, lexem_new("blank", " ", 5, 14));
    lexems=enqueue(lexems, lexem_new("integer::dec", "123", 5, 15));
    lexems=enqueue(lexems, lexem_new("newline", "\n", 5, 18));
    lexems=enqueue(lexems, lexem_new("dir::set", "set", 6, 0));
    lexems=enqueue(lexems, lexem_new("blank", " ", 6, 3));
    lexems=enqueue(lexems, lexem_new("symbol", "arg_count", 6, 4));
    lexems=enqueue(lexems, lexem_new("blank", " ", 6, 13));
    lexems=enqueue(lexems, lexem_new("integer::dec", "0", 6, 14));
    lexems=enqueue(lexems, lexem_new("newline", "\n", 6, 15));
    lexems=enqueue(lexems, lexem_new("dir::interned", ".interned", 7, 0));
    lexems=enqueue(lexems, lexem_new("newline", "\n", 7, 10));
    lexems=enqueue(lexems, lexem_new("string", "\"test\"", 8, 0));
    lexems=enqueue(lexems, lexem_new("newline", "\n", 8, 6));
    lexems=enqueue(lexems, lexem_new("dir::consts", ".consts", 9, 0));
    lexems=enqueue(lexems, lexem_new("newline", "\n", 9, 8));
    lexems=enqueue(lexems, lexem_new("integer", "123", 10, 0));
    lexems=enqueue(lexems, lexem_new("newline", "\n", 10, 3));
    lexems=enqueue(lexems, lexem_new("dir::text", ".text", 11, 0));
    lexems=enqueue(lexems, lexem_new("newline", "\n", 11, 5));
    lexems=enqueue(lexems, lexem_new("symbol", "LOAD_CONST", 12, 0));
    lexems=enqueue(lexems, lexem_new("blank", " ", 12, 10));
    lexems=enqueue(lexems, lexem_new("colon", ":", 12, 11));
    lexems=enqueue(lexems, lexem_new("newline", "\n", 12, 12));
    list_t l = queue_to_list(lexems);
    test_assert(parse_pys(&l)==0,
                "Renvoie 0 pour une liste contenant pys complet");
    test_assert(list_is_empty(l),
                "Le lexeme suivant est bien vide");
    list_delete(l, lexem_delete);
}

static void test_parse_filepys() {
    test_suite("Test of parsing with file.pys");

    list_t l = lex("config/lex_defs.txt", "test-data/parse-unit-test/code_simple.pys");
    test_assert(parse_pys(&l)==0,
                "Renvoie 0 pour une liste contenant file.pys complet");
    test_assert(list_is_empty(l),
                "Le lexeme suivant est bien vide");
    list_delete(l, lexem_delete);

    l = lex("config/lex_defs.txt", "test-data/parse-unit-test/code_simple_with_error_l32_c5.pys");
    test_assert(parse_pys(&l)==-1,
                "Renvoie -1 pour une liste line sans integer");
    test_assert(lexem_type_strict(lexem_peek(&l), "newline"),
                "Le lexeme suivant est bien un eol");
    list_delete(l, lexem_delete);
    test_oracle_start(stderr);
    l = lex("config/lex_defs.txt", "test-data/parse-unit-test/code_simple_with_error_l32_c5.pys");
    parse_pys(&l);
    test_oracle_check("Invalid lexem with the place of error", "Missing decimal integer à la ligne 32 et à la colonne 5. \n");
    list_delete(l, lexem_delete);

    l = lex("config/lex_defs.txt", "test-data/parse-unit-test/code_simple_with_error_l26_c8.pys");
    test_assert(parse_pys(&l)==-1,
                "Renvoie -1 pour une liste line sans integer");
    test_assert(lexem_type(lexem_peek(&l), "insn::1"),
                "Le lexeme suivant est bien un eol");
    list_delete(l, lexem_delete);
    test_oracle_start(stderr);
    l = lex("config/lex_defs.txt", "test-data/parse-unit-test/code_simple_with_error_l26_c8.pys");
    parse_pys(&l);
    test_oracle_check("Invalid lexem with the place of error", "Missing one newline à la ligne 26 et à la colonne 8. \n");
    list_delete(l, lexem_delete);
}

int main (int argc, char* argv[]) {
    unit_test(argc,argv);

    test_parse_eol();
    test_parse_insn();
    test_parse_source_lineno();
    test_parse_label();
    test_parse_assembly_line();
    test_parse_code();
    test_parse_cellvars();
    test_parse_freevars();
    test_parse_varnames();
    test_parse_names();
    test_parse_tuple();
    test_parse_list();
    test_parse_constant();
    test_parse_constants();
    test_parse_interned_strings();
    test_parse_set_arg_count();
    test_parse_set_stack_size();
    test_parse_set_name();
    test_parse_set_filename();
    test_parse_set_flags();
    test_parse_set_version_pyvm();
    test_parse_set_directives();
    test_parse_prologue();
    test_parse_pys();
    test_parse_filepys();

    exit(EXIT_SUCCESS);
}