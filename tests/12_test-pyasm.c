/**
 * @file test-pyasm.c
 * @author Stefan Papaghiuc <stefan.papaghiuc@grenoble-inp.org>
 * @brief Unit tests for pyasm.
 *
 * Unit tests for pyasm (verification of the bytecode produced).
 */

#include <pyas/pyasm.h>
#include <unitest/unitest.h>

static void test_lnotab() {
    list_t l1=lex("config/lex_defs.txt","test-data/pyasm_unit_test/basic.pys");
    pyobj_t code = parse(&l1);
    list_t l = code->py.codeblock->binary.trailer.lnotab->py.lexem;

    pyasm_generate_lnotab( code , l );

    test_oracle_start(stdout);
    printf("%s",code->py.codeblock->binary.trailer.lnotab->py.string.buffer);
    test_oracle_check("Le lnotab est bien celui attendu","1 6 ");

    list_delete(l,lexem_delete);
    pyobj_free(code);
    list_delete(l1,lexem_delete);

}

static void test_bytecode_pyasm() {
    list_t l1=lex("config/lex_defs.txt","test-data/pyasm_unit_test/basic.pys");
    pyobj_t code = parse(&l1);
    list_t l = code->py.codeblock->binary.content.bytecode->py.lexem;
    int i=0;

    pyasm_generate_bytecode( code , l );

    while(i < code->py.codeblock->binary.trailer.lnotab->py.string.length) {
        printf("%d",code->py.codeblock->binary.trailer.lnotab->py.string.buffer[i]);
        i++;
    }

    test_oracle_start(stdout);
    while(i < code->py.codeblock->binary.trailer.lnotab->py.string.length) {
        printf("%d",code->py.codeblock->binary.trailer.lnotab->py.string.buffer[i]);
        i++;
    }
    test_oracle_check("Le bytecode est bien celui attendu","1 6 ");

    list_delete(l,lexem_delete);
    pyobj_free(code);
    list_delete(l1,lexem_delete);
}

/* static void test_pyasm() {

    test_suite("Test de la fonction pyasm");

    test_assert(pyasm(NULL) == -1,"Pas de bytecode possible pour un pyobj NULL");
    pyobj_t pyo=pyobj_new(PYOBJ_TRUE);
    test_assert(pyasm(pyo) == -1,"Pas de bytecode pour un pyobj d'un type autre que PYOBJ_CODE");

} */

int main(int argc, char* argv[]) {

    unit_test(argc,argv);

    test_lnotab();
    test_bytecode_pyasm();
    /* test_pyasm(); */

    exit(EXIT_SUCCESS);
}

