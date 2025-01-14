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
    lexems=enqueue(lexems, lexem_new("blank::skip", "  ", 1, 0));
    lexems=enqueue(lexems, lexem_new("comment::skip", "# 4 ", 1, 2));
    lexems=enqueue(lexems, lexem_new("newline", "\n", 1, 5));
    lexems=enqueue(lexems, lexem_new("blank::skip", " ", 2, 0));
    lexems=enqueue(lexems, lexem_new("number::uint", "123", 2, 1));
    list_t l = queue_to_list(lexems);
    test_assert(parse_eol(&l)==0,
                "Renvoie 0 pour une liste contenant eol complet");
    test_assert(lexem_type_strict(lexem_peek(&l), "number::uint"),
                "Le lexeme suivant est bien un nombre");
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
    lexems=enqueue(lexems, lexem_new("newline", "\n\n", 1, 13));
    lexems=enqueue(lexems, lexem_new("number::uint", "123", 3, 0));
    l = queue_to_list(lexems);
    test_assert(parse_insn(&l)==0,
                "Renvoie 0 pour une liste contenant insn::2 complet");
    test_assert(lexem_type_strict(lexem_peek(&l), "newline"),
                "Le lexeme suivant est bien un newline");
    list_delete(l, lexem_delete);

    lexems = list_new();
    lexems=enqueue(lexems, lexem_new("insn::1", "STORE_NAME", 1, 0));
    lexems=enqueue(lexems, lexem_new("newline", "\n", 1, 10));
    lexems=enqueue(lexems, lexem_new("number::uint", "123", 2, 0));
    l = queue_to_list(lexems);
    test_assert(parse_insn(&l)==-1,
                "Renvoie -1 pour une liste contenant insn::1 sans argument");
    test_assert(lexem_type_strict(lexem_peek(&l), "newline"),
                "Le lexeme suivant est bien un newline");
    list_delete(l, lexem_delete);
}

static void test_parse_source_lineno() {
    test_suite("Test of source-lineno parsing");

    queue_t lexems = list_new();
    lexems=enqueue(lexems, lexem_new("dir::line", ".line", 1, 0));
    lexems=enqueue(lexems, lexem_new("integer::dec", "123", 1, 10));
    lexems=enqueue(lexems, lexem_new("newline", "\n\n", 1, 13));
    list_t l = queue_to_list(lexems);
    test_assert(parse_source_line_no(&l)==0,
                "Renvoie 0 pour une liste contenant dir::line complet");
    test_assert(lexem_type_strict(lexem_peek(&l), "newline"),
                "Le lexeme suivant est bien un newline");
    list_delete(l, lexem_delete);

    lexems = list_new();
    lexems=enqueue(lexems, lexem_new("dir::line", ".line", 1, 0));
    lexems=enqueue(lexems, lexem_new("symbol", "asd", 1, 10));
    lexems=enqueue(lexems, lexem_new("newline", "\n\n", 1, 13));
    lexems=enqueue(lexems, lexem_new("number::uint", "123", 3, 0));
    l = queue_to_list(lexems);
    test_assert(parse_source_line_no(&l)==-1,
                "Renvoie -1 pour une liste contenant dir::line sans argument");
    test_assert(lexem_type_strict(lexem_peek(&l), "symbol"),
                "Le lexeme suivant est bien un symbole");
    list_delete(l, lexem_delete);
}

static void test_parse_label() {
    test_suite("Test of label parsing");

    queue_t lexems = list_new();
    lexems=enqueue(lexems, lexem_new("symbol", "asd", 1, 0));
    lexems=enqueue(lexems, lexem_new("blank::skip", "  ", 1, 3));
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
    test_assert(parse_label(&l)==-1,
                "Renvoie -1 pour une liste contenant label sans colon");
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
    lexems=enqueue(lexems, lexem_new("blank::skip", " ", 1, 5));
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
    lexems=enqueue(lexems, lexem_new("blank::skip", "  ", 1, 3));
    lexems=enqueue(lexems, lexem_new("colon", ":", 1, 5));
    lexems=enqueue(lexems, lexem_new("newline", "\n", 1, 6));
    l = queue_to_list(lexems);
    test_assert(parse_assembly_line(&l)==0,
                "Renvoie 0 pour une liste contenant label complet");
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
    lexems=enqueue(lexems, lexem_new("blank::skip", "  ", 3, 3));
    lexems=enqueue(lexems, lexem_new("colon", ":", 3, 5));
    lexems=enqueue(lexems, lexem_new("newline", "\n", 3, 6));
    lexems=enqueue(lexems, lexem_new("dir::line", ".line", 4, 0));
    lexems=enqueue(lexems, lexem_new("blank::skip", " ", 4, 5));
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
    lexems=enqueue(lexems, lexem_new("blank::skip", "  ", 3, 3));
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
    lexems=enqueue(lexems, lexem_new("string", "asd", 1, 10));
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
}

static void test_parse_freevars() {
    test_suite("Test of freevars parsing");

    queue_t lexems = list_new();
    lexems=enqueue(lexems, lexem_new("dir::freevars", ".freevars", 1, 0));
    lexems=enqueue(lexems, lexem_new("newline", "\n", 1, 10));
    lexems=enqueue(lexems, lexem_new("string", "asd", 1, 10));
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
}

static void test_parse_varnames() {
    test_suite("Test of varnames parsing");

    queue_t lexems = list_new();
    lexems=enqueue(lexems, lexem_new("dir::varnames", ".varnames", 1, 0));
    lexems=enqueue(lexems, lexem_new("newline", "\n", 1, 10));
    lexems=enqueue(lexems, lexem_new("string", "asd", 1, 10));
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
}

static void test_parse_names() {
    test_suite("Test of names parsing");

    queue_t lexems = list_new();
    lexems=enqueue(lexems, lexem_new("dir::names", ".names", 1, 0));
    lexems=enqueue(lexems, lexem_new("newline", "\n", 1, 10));
    lexems=enqueue(lexems, lexem_new("string", "asd", 1, 10));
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
    lexems=enqueue(lexems, lexem_new("newline", "\n", 1, 4));
    l = queue_to_list(lexems);
    test_assert(parse_tuple(&l)==-1,
                "Renvoie -1 pour une liste contenant tuple sans paren::right");
    test_assert(lexem_type_strict(lexem_peek(&l), "newline"),
                "Le lexeme suivant est bien un newline");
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
    lexems=enqueue(lexems, lexem_new("newline", "\n", 1, 4));
    l = queue_to_list(lexems);
    test_assert(parse_list(&l)==-1,
                "Renvoie -1 pour une liste contenant tuple sans brack::right");
    test_assert(lexem_type_strict(lexem_peek(&l), "newline"),
                "Le lexeme suivant est bien un newline");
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
    lexems=enqueue(lexems, lexem_new("string", "asd", 1, 0));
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
}

static void test_parse_constants() {
    test_suite("Test of constants parsing");

    queue_t lexems = list_new();
    lexems=enqueue(lexems, lexem_new("dir::consts", ".constants", 1, 0));
    lexems=enqueue(lexems, lexem_new("newline", "\n", 1, 10));
    lexems=enqueue(lexems, lexem_new("integer", "123", 1, 10));
    lexems=enqueue(lexems, lexem_new("newline", "\n\n", 1, 13));
    lexems=enqueue(lexems, lexem_new("symbol", "abc", 3, 0));
    list_t l = queue_to_list(lexems);
    test_assert(parse_constants(&l)==0,
                "Renvoie 0 pour une liste contenant constants complet");
    test_assert(lexem_type_strict(lexem_peek(&l), "symbol"),
                "Le lexeme suivant est bien un symbol");
    list_delete(l, lexem_delete);

    lexems = list_new();
    lexems=enqueue(lexems, lexem_new("dir::consts", ".constants", 1, 0));
    lexems=enqueue(lexems, lexem_new("float", "123.456", 1, 10));
    lexems=enqueue(lexems, lexem_new("newline", "\n\n", 1, 13));
    lexems=enqueue(lexems, lexem_new("symbol", "asd", 3, 0));
    l = queue_to_list(lexems);
    test_assert(parse_constants(&l)==0,
                "Renvoie 0 pour une liste contenant constants complet");
    test_assert(lexem_type_strict(lexem_peek(&l), "symbol"),
                "Le lexeme suivant est bien un symbol");
    list_delete(l, lexem_delete);

    lexems = list_new();
    lexems=enqueue(lexems, lexem_new("dir::consts", ".constants", 1, 0));
    lexems=enqueue(lexems, lexem_new("string", "asd", 1, 10));
    lexems=enqueue(lexems, lexem_new("newline", "\n\n", 1, 13));
    lexems=enqueue(lexems, lexem_new("pycst", "None", 3, 0));
    l = queue_to_list(lexems);
    test_assert(parse_constants(&l)==-1,
                "Renvoie -1 pour une liste contenant constants sans eol");
    test_assert(lexem_type_strict(lexem_peek(&l), "pycst"),
                "Le lexeme suivant est bien un pycst");
    list_delete(l, lexem_delete);
}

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