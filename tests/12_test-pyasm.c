/**
 * @file test-pyasm.c
 * @author Stefan Papaghiuc <stefan.papaghiuc@grenoble-inp.org>
 * @brief Unit tests for pyasm.
 *
 * Unit tests for pyasm (verification of the bytecode produced).
 */

#include <pyas/pyasm.h>
#include <unitest/unitest.h>

static void test_lnotab_pyasm() {
    test_suite("Test de la fonction pyasm_generate_lnotab");
    list_t l1=lex("config/lex_defs.txt","test-data/pyasm_unit_test/basic.pys");
    pyobj_t code = parse(&l1);
    pyobj_t pyobj_lexem = code->py.codeblock->binary.trailer.lnotab;
    list_t list_lexem = pyobj_lexem->py.lexem;

    test_assert(!pyasm_generate_lnotab( code , list_lexem ), 
                "La génération de la table des lignes s'est bien passée");
    pyobj_free(pyobj_lexem);

    test_oracle_start(stdout);
    printf("%s",code->py.codeblock->binary.trailer.lnotab->py.string.buffer);
    test_oracle_check("Le lnotab est bien celui attendu","16");
    // lnotab (hors déclaration du string "73" et de sa taille "02 00 00 00") du code bianire du basics.pyc

    pyobj_free(code);
    list_delete(l1,lexem_delete);
}

static void test_bytecode_pyasm() {
    test_suite("Test de la fonction pyasm_generate_bytecode");
    list_t l1=lex("config/lex_defs.txt","test-data/pyasm_unit_test/basic.pys");
    pyobj_t code = parse(&l1);
    pyobj_t pyobj_lexem = code->py.codeblock->binary.content.bytecode;
    list_t list_lexem = pyobj_lexem->py.lexem;

    test_assert(!pyasm_generate_bytecode( code , list_lexem ),
                "La génération de bytecode s'est bien passée");
    pyobj_free(pyobj_lexem);

    test_oracle_start(stdout);
    for(int i = 0; i < code->py.codeblock->binary.content.bytecode->py.string.length; i++) {
        printf("%02X",code->py.codeblock->binary.content.bytecode->py.string.buffer[i]);
    }
    test_oracle_check("Le bytecode est bien celui attendu","6400005A0000650000474864010053");
    // Bytecode de la partie "text" du fichier binaire basics issu du transparent 5 de la séance 4 de tutorat (hors CODE)

    pyobj_free(code);
    list_delete(l1,lexem_delete);
}

static void test_pyasm() {

    test_suite("Test de la fonction pyasm");

    test_assert(pyasm(NULL) == -1,"Pas de bytecode possible pour un pyobj NULL");
    pyobj_t pyo=pyobj_new(PYOBJ_TRUE);
    test_assert(pyasm(pyo) == -1,"Pas de bytecode pour un pyobj d'un type autre que PYOBJ_CODE");
    pyobj_free(pyo);

    list_t l1=lex("config/lex_defs.txt","test-data/pyasm_unit_test/basic.pys");
    pyobj_t code = parse(&l1);
    test_assert(!pyasm(code),"Le désassemblage s'est bien passé");

    test_oracle_start(stdout);
    printf("%s",code->py.codeblock->binary.trailer.lnotab->py.string.buffer);
    test_oracle_check("Le lnotab fourni par pyasm est bien celui du basic.pyc","16");

    test_oracle_start(stdout);
    for(int i = 0; i < code->py.codeblock->binary.content.bytecode->py.string.length; i++) {
        printf("%02X",code->py.codeblock->binary.content.bytecode->py.string.buffer[i]);
    }
    test_oracle_check("Le bytecode fourni par pyasm est bien celui du basi.pyc","6400005A0000650000474864010053");

    pyobj_free(code);
    list_delete(l1,lexem_delete);
}

int main(int argc, char* argv[]) {

    unit_test(argc,argv);

    test_lnotab_pyasm();
    test_bytecode_pyasm();
    test_pyasm();

    exit(EXIT_SUCCESS);
}

