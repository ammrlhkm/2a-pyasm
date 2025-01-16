/**
 * @file test-parse-pyobj.c
 * @author Muhammad Ammar Lukman Hakim <muhammad-ammar.lukman-hakim@grenoble-inp.org>
 * @brief Unit tests for parse pyobj.
 *
 * Unit tests for parse pyobj.
 */

#include <pyas/parse_pyobj.h>
#include <unitest/unitest.h>

static void test_parse_basic() {
    test_suite("Test of parsing with basic file.pys");

    list_t l = lex("config/lex_defs.txt", "test-data/parse-unit-test/code_simple.pys");
    pyobj_t pyobj = parse_pyobj_pys(&l);
    test_assert(pyobj != NULL,
                "Renvoie pyobj_t pour une liste contenant file.pys complet");
    test_assert(list_is_empty(l),
                "Le lexeme suivant est bien vide");
    test_assert(pyobj->type == PYOBJ_CODE,
                "Le type de l'objet est bien PYOBJ_CODE");
    test_assert(pyobj->py.codeblock->version_pyvm == 62211,
                "La version de la VM est bien 62211");
    test_assert(pyobj->py.codeblock->header.flags == 0x00000040,
                "Les flags sont bien 0x00000040");
    test_assert(strcmp(pyobj->py.codeblock->binary.trailer.filename->py.string.buffer, "\"totor.py\"") == 0,
                "Le nom du fichier est bien \"totor.py\"");
    test_assert(strcmp(pyobj->py.codeblock->binary.trailer.name->py.string.buffer, "\"<module>\"") == 0,
                "Le nom de la fonction est bien \"<module>\"");
    test_assert(pyobj->py.codeblock->header.stack_size == 2,
                "La taille de la pile est bien 2");
    test_assert(pyobj->py.codeblock->binary.content.interned->type == PYOBJ_LIST,
                "Le type de la liste interned est bien PYOBJ_LIST");
    test_assert(pyobj->py.codeblock->binary.content.interned->py.list.size == 3,
                "La taille de la liste interned est bien 3");
    test_assert(pyobj->py.codeblock->binary.content.consts->type == PYOBJ_LIST,
                "Le type de la liste consts est bien PYOBJ_LIST");
    test_assert(pyobj->py.codeblock->binary.content.consts->py.list.size == 3,
                "La taille de la liste consts est bien 3");
    test_assert(pyobj->py.codeblock->binary.content.names->type == PYOBJ_LIST,
                "Le type de la liste names est bien PYOBJ_LIST");
    test_assert(pyobj->py.codeblock->binary.content.names->py.list.size == 2,
                "La taille de la liste names est bien 2");
    test_oracle_start(stdout);
    list_print(pyobj->py.codeblock->binary.content.bytecode->py.lexem, lexem_print);
    test_oracle_check_file("Liste de lexems dans le bytecode", "test-data/parse-unit-test/list_of_lexems_1.orc");
    test_oracle_start(stdout);
    list_print(pyobj->py.codeblock->binary.trailer.lnotab->py.lexem, lexem_print);
    test_oracle_check_file("Liste de lexems dans le lnotab", "test-data/parse-unit-test/list_of_lexems_1.orc");
    pyobj_free(pyobj);
    list_delete(l, lexem_delete);

    l = lex("config/lex_defs.txt", "test-data/parse-unit-test/code_simple_with_error_l32_c5.pys");
    pyobj = parse_pyobj_pys(&l);
    test_assert(pyobj == NULL,
                "Renvoie NULL pour une liste contenant file.pys erroné");
    test_assert(lexem_type(lexem_peek(&l), "newline"),
                "Le lexeme suivant est bien un eol");
    list_delete(l, lexem_delete);

    l = lex("config/lex_defs.txt", "test-data/parse-unit-test/code_simple_with_error_l26_c8.pys");
    pyobj = parse_pyobj_pys(&l);
    test_assert(pyobj == NULL,
                "Renvoie NULL pour une liste contenant file.pys erroné");
    test_assert(lexem_type(lexem_peek(&l), "insn::1"),
                "Le lexeme suivant est bien un insn::1");
    list_delete(l, lexem_delete);
}

int main (int argc, char* argv[]) {
    unit_test(argc,argv);

    test_parse_basic();

    exit(EXIT_SUCCESS);
}