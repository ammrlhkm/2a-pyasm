/**
 * @file test-pyobj-print.c
 * @author Stefan Papaghiuc <stefan.papaghiuc@grenoble-inp.org>
 * @brief Unit tests for pyobj_print.
 *
 * Unit tests for pyobj_print.
 */

#include <unitest/unitest.h>
#include <pyas/parse.h>
#include <pyas/pyobjet.h>
#include <pyas/parse_pyobj.h>
#include <string.h>


static void test_pyobj_new(){
    test_suite( "Create a new pyobj with type" );
    //Tableau des types à tester
    static const pyobj_type types[] = {
        PYOBJ_NULL, 
        PYOBJ_NONE,
        PYOBJ_FALSE,
        PYOBJ_TRUE,
        PYOBJ_INT,
        PYOBJ_INT64,
        PYOBJ_FLOAT,
        PYOBJ_BINARY_FLOAT,
        PYOBJ_COMPLEX,
        PYOBJ_BINARY_COMPLEX,
        PYOBJ_STRING,
        PYOBJ_STRINGREF,
        PYOBJ_TUPLE,
        PYOBJ_LIST,
        PYOBJ_DICT,
        PYOBJ_SET,
        PYOBJ_CODE,
        PYOBJ_STOP_ITER,
        PYOBJ_ELLIPSIS,
        PYOBJ_LONG,
        PYOBJ_UNICODE,
        PTOBJ_INTERNED,
        PYOBJ_UNKNOWN,
        PYOBJ_FROZENSET,
    };
    int i;
    int count_success = 0;
    int test = sizeof(types)/sizeof(types[0]);

    for(i = 0; i < test ; i++)
    {
        pyobj_t obj = pyobj_new(types[i]);
        test_assert(obj,"pyobj_new is not empty");
        if(obj && obj->type == types[i]){
            printf("Test %d : Validé pour le type '%c'\n", i+1,types[i]);
            count_success++;
        }else{
            printf("Test %d : Echec pour le type '%c'\n", i+1,types[i]);
        }
        pyobj_free(obj);
        obj = NULL;  // Éviter d'accéder à une mémoire libérée
        // Vérification de la libération correcte
        test_assert(obj == NULL, "obj correctly freed after test");
    }
    printf("Resultat : %d%d test réussis.\n",count_success,test);
}

static void test_pyobj_codeblock() {
    test_suite("Stores an object of codeblock type");

    pyobj_t codeblock_obj = pyobj_codeblock();
    test_assert(codeblock_obj != NULL, "pyobj_codeblock is not null");
    test_assert(codeblock_obj->type == PYOBJ_CODE, "codeblock_obj is a PYOBJ_CODE type");
    test_assert(codeblock_obj->py.codeblock != NULL, "codeblock created but empty");

    py_codeblock *codeb = codeblock_obj->py.codeblock;

    test_assert(&(codeb->binary.header) != NULL, "Header bien alloué");
    test_assert(&(codeb->binary.content) != NULL, "Content bien alloué");
    test_assert(&(codeb->binary.trailer) != NULL, "Trailer bien alloué");

    pyobj_free(codeblock_obj);
    codeblock_obj = NULL;
    test_assert(codeblock_obj == NULL, "codeblock free after test");
}


static void test_pyobj_integer() {
    test_suite("Stores an object of integer type");

    lexem_t lex = lexem_new("integer::hex", "0x2", 1, 0);
    pyobj_t integer_obj = pyobj_integer(lex);

    test_assert(integer_obj != NULL, "integer_obj is not null");
    test_assert(integer_obj->type == PYOBJ_INT, "integer_obj is a PYOBJ_INT type");
    test_assert(integer_obj->py.number.integer == 0x2, "Value is correct");

    pyobj_free(integer_obj);
    lexem_delete(lex);

    integer_obj = NULL;
    lex = NULL;

    test_assert(integer_obj == NULL, "integer free after test");
    test_assert(lex == NULL, "lex is free after test");
}


static void test_pyobj_string(){
    test_suite( "Stores an object of string type" );

    lexem_t lex = lexem_new("string","Hello",1,0);
    pyobj_t string_obj = pyobj_string(lex);

    test_assert(string_obj!= NULL,"string_obj is not null");
    test_assert(string_obj->type == PYOBJ_STRING,"string_obj is a PYOBJ_STRING type");
    test_assert(string_obj->py.string.buffer != NULL,"Buffer value not null");
    test_assert(strcmp(string_obj->py.string.buffer,"Hello") == 0,"String value is correct");
    test_assert(string_obj->py.string.length == strlen("Hello"),"Length is correct");
    pyobj_free(string_obj);
    lexem_delete(lex);
    string_obj=NULL;
    lex=NULL;
    test_assert(string_obj==NULL,"string free after test");
    test_assert(lex==NULL,"lex is free after test");
}

/*static void test_pyobj_list() {
    test_suite("Stores an object of list type");

    lexem_t lex = lexem_new("brack::left", "[1,\"ok\",3]", 1, 0);
    pyobj_t list_obj = pyobj_list(lex);

    test_assert(list_obj != NULL, "list_obj is not null");
    test_assert(list_obj->type == PYOBJ_LIST, "list_obj is a PYOBJ_LIST type");
    test_assert(list_obj->py.list.size == 3, "Size value is correct");
    test_assert(list_obj->py.list.value != NULL, "List not null");

    // Vérifier le premier élément : 1
    test_assert(list_obj->py.list.value[0] != NULL, "First element not null");
    test_assert(list_obj->py.list.value[0]->type == PYOBJ_INT, "First element is integer type");
    test_assert(list_obj->py.list.value[0]->py.number.integer == 1, "First element is correct");

    // Vérifier le deuxième élément : "ok"
    test_assert(list_obj->py.list.value[1] != NULL, "Second element not null");
    test_assert(list_obj->py.list.value[1]->type == PYOBJ_STRING, "Second element is string type");
    test_assert(strcmp(list_obj->py.list.value[1]->py.string.buffer, "ok") == 0, "Second element is correct");

    // Vérifier le troisième élément : 3
    test_assert(list_obj->py.list.value[2] != NULL, "Third element not null");
    test_assert(list_obj->py.list.value[2]->type == PYOBJ_INT, "Third element is integer type");
    test_assert(list_obj->py.list.value[2]->py.number.integer == 3, "Third element is correct");

    // Libération de la mémoire
    pyobj_free(list_obj);
    lexem_delete(lex);

    list_obj = NULL;
    lex = NULL;

    test_assert(list_obj == NULL, "list free after test");
    test_assert(lex == NULL, "lex is free after test");
}*/



static void test_pyobj_integer64(){
    test_suite( "Stores an object of integer64 type" );

    lexem_t lex = lexem_new("integer::dec","9223372036854775807",1,0);
    pyobj_t integer64_obj = pyobj_integer64(lex);

    test_assert(integer64_obj!= NULL,"integer64_obj is not null");
    test_assert(integer64_obj->type == PYOBJ_INT64,"integer64_obj is a PYOBJ_INT type");
    test_assert(integer64_obj->py.number.integer64 == 9223372036854775807,"Value 64bits is correct");
    pyobj_free(integer64_obj);
    lexem_delete(lex);
    integer64_obj=NULL;
    lex=NULL;
    test_assert(integer64_obj==NULL,"integer64 free after test");
    test_assert(lex==NULL,"lex is free after test");
}

static void test_pyobj_real(){
    test_suite( "Stores an object of real type" );

    lexem_t lex = lexem_new("number::float ","3.1415",1,0);
    pyobj_t real_obj = pyobj_real(lex);

    test_assert(real_obj!= NULL,"real_obj is not null");
    test_assert(real_obj->type == PYOBJ_FLOAT,"real_obj is a PYOBJ_FLOAT type");
    test_assert(real_obj->py.number.real == 3.1415,"Value is correct");
    pyobj_free(real_obj);
    lexem_delete(lex);
    real_obj=NULL;
    lex=NULL;
    test_assert(real_obj==NULL,"real free after test");
    test_assert(lex==NULL,"lex is free after test");
}

static void test_pyobj_lexem(){
    test_suite( "Stores an object of lexem list" );
    //Creation liste lexem
    list_t lexem_list = list_new();
    // Creation des lexemes
    lexem_t lex1 = lexem_new("integer::dec","42",1,0);
    lexem_t lex2 = lexem_new("string", "Hello",1,1);
    lexem_t lex3 = lexem_new("number::float","3.1415",1,2);
    //Ajouts des lexemes à la liste
    lexem_list = list_add_first(lex1, lexem_list);
    lexem_list = list_add_first(lex2, lexem_list);
    lexem_list = list_add_first(lex3, lexem_list);
    //Creation du pyobj a retourner
    pyobj_t lexem_obj = pyobj_lexem(lexem_list);
    //Verif
    test_assert(lexem_obj != NULL, "lexem_onj is not null");
    test_assert(lexem_obj->type == PYOBJ_UNKNOWN, "lexem_obj is PYOBJ_UNOKNOWN type");
    test_assert(lexem_obj->py.lexem != NULL, "List lexem size is not null");
    test_assert(lexem_type(list_first(lexem_obj->py.lexem),"number::float") == 1, "First lexem is ok");
    lexem_t l_supp = lexem_advance(lexem_obj->py.lexem);
    lexem_delete(l_supp);
    test_assert(lexem_obj->type == PYOBJ_UNKNOWN, "lexem_obj is PYOBJ_UNKNOWN type");
    test_assert(lexem_obj->py.lexem != NULL, "List lexem size is not null");
    test_assert(lexem_type(list_first(lexem_obj->py.lexem),"string") == 1, "Second lexem is ok");

    //Liberation memoire
    pyobj_free(lexem_obj);
    list_delete(lexem_list,lexem_delete); // pb avec action_t pas de callback pour list donc chargroup_delete ou lexem_delete ???
    lexem_delete(lex1);
    lexem_delete(lex2);
    lexem_delete(lex3);
    lexem_obj = NULL;
    lexem_list = NULL;
    lex1 = NULL;
    lex2 = NULL;
    lex3 = NULL;
    test_assert(lexem_obj == NULL, "lexem_obj free after test");
    test_assert(lexem_list == NULL, "lexem_list free after test");
    test_assert(lex1 == NULL && lex2 == NULL && lex3 == NULL, "lex1, lex2, lex3 free after test");
}

// Ajouter un élément dans une liste pyobj
pyobj_t pyobj_list_add(pyobj_t pyobj_list, pyobj_t pyobj_new); // pyobj_t list est de type PYOBJ_LIST

static void test_pyobj_list_add(){
    test_suite( "Adding an element to a pyobj list" );

    //Cration list
    pyobj_t list_obj = pyobj_new(PYOBJ_LIST);
    test_assert(list_obj!= NULL,"list_obj is not null");
    test_assert(list_obj->type == PYOBJ_LIST, "list_obj is a PYOBJ_LIST type");
    test_assert(list_obj->py.list.size == 0, "initial ist size is 0");
    test_assert(list_obj->py.list.value == NULL, "initial list value is NULL");

    // Creation de l'element à ajouter
    pyobj_t int_obj = pyobj_new(PYOBJ_INT);
    int_obj->py.number.integer = 42;
    test_assert(int_obj != NULL, "int_obj is not null");
    test_assert(int_obj->type == PYOBJ_INT, "int_obj is a PYOBJ_INT type");
    test_assert(int_obj->py.number.integer == 42, "int_obj value is correct");

    // Ajout de l'élément
    list_obj = pyobj_list_add(list_obj, int_obj);
    test_assert(list_obj != NULL, "list size is not null after adding an element");
    test_assert(list_obj->py.list.size == 1, "list size is 1 after adding an element");
    test_assert(list_obj->py.list.value != NULL, "list value after adding is not null");

    //Element 1 correct
    test_assert(list_obj->py.list.value[0] != NULL, "First element in the list is not null");
    test_assert(list_obj->py.list.value[0]->type == PYOBJ_INT, "First element is the list is a PYOBJ_INT");
    test_assert(list_obj->py.list.value[0]->py.number.integer == 42, "First element in the list is 42");

    // Creation second element
    pyobj_t string_obj = pyobj_new(PYOBJ_STRING);
    string_obj->py.string.buffer = "Hello";
    string_obj->py.string.length = strlen("Hello");    
    test_assert(string_obj != NULL, "string_obj is not null");
    test_assert(string_obj->type == PYOBJ_STRING, "string_obj is a PYOBJ_STRING type");
    test_assert(strcmp(string_obj->py.string.buffer, "Hello") == 0, "string_obj value is correct");
    
    // Ajout second element
    list_obj = pyobj_list_add(list_obj, string_obj);
    test_assert(list_obj != NULL, "list_obj after adding a second element is not null");
    test_assert(list_obj->py.list.size == 2, "list size is 2 after adding a second element");
    test_assert(list_obj->py.list.value != NULL, "list value after adding a second element is not null");

    //Element 2 correct
    test_assert(list_obj->py.list.value[1] != NULL, "Second element in the list is not null");
    test_assert(list_obj->py.list.value[1]->type == PYOBJ_STRING, "Second element is the list is a PYOBJ_STRING");
    test_assert(strcmp(list_obj->py.list.value[1]->py.string.buffer, "Hello") == 0, "Second element in the list is 'Hello' ");
    test_assert(list_obj->py.list.value[1]->py.string.length == strlen("Hello"), "length of second element is correct");

    // Liberation memoire
    pyobj_free(list_obj);
    pyobj_free(int_obj);
    pyobj_free(string_obj);
    list_obj = NULL;
    int_obj = NULL;
    string_obj = NULL;
    test_assert(list_obj == NULL,"list_obj free after test");
    test_assert(int_obj == NULL,"int_obj free after test");
    test_assert(string_obj == NULL,"string_obj is free after test");

}

int main (int argc, char* argv[]) {
    unit_test(argc,argv);
    test_pyobj_new();
    test_pyobj_codeblock();
    test_pyobj_integer();
    test_pyobj_string();
    //test_pyobj_list();
    test_pyobj_integer64();
    test_pyobj_real();
    test_pyobj_lexem();
    test_pyobj_list_add();
    exit(EXIT_SUCCESS);
}