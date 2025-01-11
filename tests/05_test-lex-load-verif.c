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

static void test_lex_load_basic() {
    test_suite("Basic test for function lex_load_lexdefs");

    char* lex_defs_file1 = "test-data/lex-unit-test/sample_lex_defs_1.txt";
    list_t l_lex = lex_load_lexdefs( lex_defs_file1 );
    test_assert(l_lex != NULL, "Valid \"test-data/lex-unit-test/sample_lex_defs_1.txt\" file should not return NULL");
    test_assert(list_length(l_lex) == 8, "lex_load_lexdefs should return a list 8 lexems");

    test_oracle_start(stdout);
    for( list_t l = l_lex; !list_is_empty(l); l = list_next(l) ) {
        printf("[%s, %s] ", lexem_get_type(list_first(l)), lexem_get_regexp(list_first(l)));
    }
    test_oracle_check("Printing defined lexems", "[blank, [ \\t]+] [newline, \\n+] "
    "[comment, #^\\n*] [colon, :] [semicolon, ;] [number::float, [0-9]+\\.?[0-9]*[eE][\\-\\+]?[0-9]+] "
    "[number::float, [0-9]+\\.[0-9]*] [number::uint, [0-9]+] ");
    list_delete(l_lex, lexem_delete);

    char* lex_defs_file2 = "test-data/lex-unit-test/sample_lex_defs_2.txt";
    l_lex = lex_load_lexdefs( lex_defs_file2 );
    test_assert(l_lex != NULL, "Valid \"test-data/lex-unit-test/sample_lex_defs_2.txt\" file should not return NULL");
    test_assert(list_length(l_lex) == 27, "lex_load_lexdefs should return a list 27 lexems");

    test_oracle_start(stdout);
    for( list_t l = l_lex; !list_is_empty(l); l = list_next(l) ) {
        printf("[%s, %s] ", lexem_get_type(list_first(l)), lexem_get_regexp(list_first(l)));
    }
    test_oracle_check("Printing defined lexems", "[blank, [ \\t]+] [newline, \\n+] "
    "[comment, #^\\n*] [colon, :] [semicolon, ;] [number::float, [0-9]+\\.?[0-9]*[eE][\\-\\+]?[0-9]+] "
    "[number::float, [0-9]+\\.[0-9]*] [number::uint, [0-9]+] [paren::left, (] [paren::right, )] "
    "[brack::left, \\[] [brack::right, \\]] [string, \"\"?^\"*\"] [integer::hex, 0x[a-fA-F0-9]+] "
    "[integer::dec, [\\+\\-]?[0-9]+] [symbol, [a-zA-Z_][0-9a-zA-Z_]*] [pycst::None, [Nn][Oo][Nn][Ee]] "
    "[pycst::True, [Tt][Rr][Uu][Ee]] [pyscst::False, [Ff][Aa][Ll][Ss][Ee]] [insn::0, STOP_CODE] "
    "[insn::1, STORE_NAME] [dir::set, \\.set] [dir::interned, \\.interned] [dir::consts, \\.consts] "
    "[dir::names, \\.names] [dir::text, \\.text] [dir::line, \\.line] ");
    list_delete(l_lex, lexem_delete);

    char* lex_defs_file3 = "test-data/lex-unit-test/sample_lex_defs_3.txt";
    l_lex = lex_load_lexdefs( lex_defs_file3 );
    test_assert(l_lex != NULL, "Valid \"test-data/lex-unit-test/sample_lex_defs_3.txt\" file should not return NULL");
    test_assert(list_length(l_lex) == 144, "lex_load_lexdefs should return a list 144 lexems");
    
    test_oracle_start(stdout);
    for( list_t l = l_lex; !list_is_empty(l); l = list_next(l) ) {
        printf("[%s, %s] ", lexem_get_type(list_first(l)), lexem_get_regexp(list_first(l)));
    }
    test_oracle_check("Printing defined lexems", "[blank, [ \\t]+] [newline, \\n+] "
    "[comment, #^\\n*] [colon, :] [semicolon, ;] [number::float, [0-9]+\\.?[0-9]*[eE][\\-\\+]?[0-9]+] "
    "[number::float, [0-9]+\\.[0-9]*] [number::uint, [0-9]+] [paren::left, (] [paren::right, )] "
    "[brack::left, \\[] [brack::right, \\]] [string, \"\"?^\"*\"] [integer::hex, 0x[a-fA-F0-9]+] "
    "[integer::dec, [\\+\\-]?[0-9]+] [symbol, [a-zA-Z_][0-9a-zA-Z_]*] [pycst::None, [Nn][Oo][Nn][Ee]] "
    "[pycst::True, [Tt][Rr][Uu][Ee]] [pyscst::False, [Ff][Aa][Ll][Ss][Ee]] [insn::0, STOP_CODE] "
    "[insn::0, POP_TOP] [insn::0, ROT_TWO] [insn::0, ROT_THREE] [insn::0, DUP_TOP] [insn::0, ROT_FOUR] "
    "[insn::0, NOP] [insn::0, UNARY_POSITIVE] [insn::0, UNARY_NEGATIVE] [insn::0, UNARY_NOT] "
    "[insn::0, UNARY_CONVERT] [insn::0, UNARY_INVERT] [insn::0, BINARY_POWER] [insn::0, BINARY_MULTIPLY] "
    "[insn::0, BINARY_DIVIDE] [insn::0, BINARY_MODULO] [insn::0, BINARY_ADD] [insn::0, BINARY_SUBSTRACT] "
    "[insn::0, BINARY_SUBSCR] [insn::0, BINARY_FLOOR_DIVIDE] [insn::0, BINARY_TRUE_DIVIDE] "
    "[insn::0, INPLACE_FLOOR_DIVIDE] [insn::0, INPLACE_TRUE_DIVIDE] [insn::0, SLICE] [insn::0, SLICE_PLUS_1] "
    "[insn::0, SLICE_PLUS_2] [insn::0, SLICE_PLUS_3] [insn::0, STORE_SLICE] [insn::0, STORE_SLICE_PLUS_1] "
    "[insn::0, STORE_SLICE_PLUS_2] [insn::0, STORE_SLICE_PLUS_3] [insn::0, DELETE_SLICE] [insn::0, DELETE_SLICE_PLUS_1] "
    "[insn::0, DELETE_SLICE_PLUS_2] [insn::0, DELETE_SLICE_PLUS_3] [insn::0, STORE_MAP] [insn::0, INPLACE_ADD] "
    "[insn::0, INPLACE_SUBSTRACT] [insn::0, INPLACE_MULTIPLY] [insn::0, INPLACE_DIVIDE] [insn::0, INPLACE_MODULO] "
    "[insn::0, STORE_SUBSCR] [insn::0, DELETE_SUBSCR] [insn::0, BINARY_LSHIFT] [insn::0, BINARY_RSHIFT] "
    "[insn::0, BINARY_AND] [insn::0, BINARY_XOR] [insn::0, BINARY_OR] [insn::0, INPLACE_POWER] [insn::0, GET_ITER] "
    "[insn::0, PRINT_EXPR] [insn::0, PRINT_ITEM] [insn::0, PRINT_NEWLINE] [insn::0, PRINT_ITEM_TO] "
    "[insn::0, PRINT_NEWLINE_TO] [insn::0, INPLACE_LSHIFT] [insn::0, INPLACE_RSHIFT] [insn::0, INPLACE_AND] "
    "[insn::0, INPLACE_XOR] [insn::0, INPLACE_OR] [insn::0, BREAK_LOOP] [insn::0, WITH_CLEANUP] "
    "[insn::0, LOAD_LOCALS] [insn::0, RETURN_VALUE] [insn::0, IMPORT_STAR] [insn::0, EXEC_STMT] "
    "[insn::0, YIELD_VALUE] [insn::0, POP_BLOCK] [insn::0, END_FINALLY] [insn::0, BUILD_CLASS] "
    "[insn::1, STORE_NAME] [insn::1, DELETE_NAME] [insn::1, UNPACK_SEQUENCE] [insn::1, FOR_ITER] "
    "[insn::1, LIST_APPEND] [insn::1, STORE_ATTR] [insn::1, DELETE_ATTR] [insn::1, STORE_GLOBAL] "
    "[insn::1, DELETE_GLOBAL] [insn::1, DUP_TOPX] [insn::1, LOAD_CONST] [insn::1, LOAD_NAME] "
    "[insn::1, BUILD_TUPLE] [insn::1, BUILD_LIST] [insn::1, BUILD_SET] [insn::1, BUILD_MAP] "
    "[insn::1, LOAD_ATTR] [insn::1, COMPARE_OP] [insn::1, IMPORT_NAME] [insn::1, IMPORT_FROM] "
    "[insn::1, JUMP_FORWARD] [insn::1, JUMP_IF_FALSE_OR_POP] [insn::1, JUMP_IF_TRUE_OR_POP] "
    "[insn::1, JUMP_ABSOLUTE] [insn::1, POP_JUMP_IF_FALSE] [insn::1, POP_JUMP_IF_TRUE] "
    "[insn::1, LOAD_GLOBAL] [insn::1, CONTINUE_LOOP] [insn::1, SETUP_LOOP] [insn::1, SETUP_EXCEPT] "
    "[insn::1, SETUP_FINALLY] [insn::1, LOAD_FAST] [insn::1, STORE_FAST] [insn::1, DELETE_FAST] "
    "[insn::1, RAISE_VARARGS] [insn::1, CALL_FUNCTION] [insn::1, MAKE_FUNCTION] [insn::1, BUILD_SLICE] "
    "[insn::1, MAKE_CLOSURE] [insn::1, LOAD_CLOSURE] [insn::1, LOAD_DEREF] [insn::1, STORE_DEREF] "
    "[insn::1, CALL_FUNCTION_CAR] [insn::1, CALL_FUNCTION_KW] [insn::1, CALL_FUNCTION_VAR_KW] "
    "[insn::1, SETUP_WITH] [insn::1, EXTENDED_ARG] [insn::1, SET_ADD] [insn::1, MAP_ADD] "
    "[dir::set, \\.set] [dir::interned, \\.interned] [dir::consts, \\.consts] [dir::names, \\.names] "
    "[dir::text, \\.text] [dir::line, \\.line] ");
    list_delete(l_lex, lexem_delete);
    }

static void test_lex_analyse_source_basic() {
    test_suite("Basic test for function lex_analyse_source");

    char* lex_defs_file1 = "config/lex_defs.txt";
    char* source_file1 = "test-data/lex-unit-test/sample_code_assembly_1.pys";
    list_t l_lex = lex_load_lexdefs( lex_defs_file1 );
    test_assert(l_lex != NULL, "Valid \"test-data/lex-unit-test/sample_lex_defs_1.txt\" file should not return NULL");

    list_t l_lex_matched = lex_analyse_source(source_file1, l_lex);
    test_assert(l_lex_matched != NULL, "analyse_source_file should not return NULL");
    test_assert(list_length(l_lex_matched) == 17, "analyse_source_file should return a list of 14 lexems");

    list_delete(l_lex, lexem_delete);
    list_delete(l_lex_matched, lexem_delete);
}

int main(int argc, char* argv[]) {
    unit_test(argc, argv);

    test_lex_load_basic();
    test_lex_analyse_source_basic();

    exit(EXIT_SUCCESS);
}
