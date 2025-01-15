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


static void test_pyobj_new(){
    test_suite( "Create a new pyobj with type" );
    //Tableau des types à tester
    static const pyobj_type type[] = {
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
    int test = sizeof(type)/sizeof(type[0]);

    for(i = 0; i < test ; i++)
    {
        pyobj_t obj = pyobj_new(type[i]);
        test_assert(obj,"pyobj_new is not empty");
        if(obj && obj->type == type[i]){
            printf("Test %d : Validé pour le type '%c'\n", i+1,type[i]);
            count_success++;
        }else{
            printf("Test %d : Echec pour le type '%c'\n", i+1,type[i]);
        }
        pyobj_free(obj);
        test_assert(!obj,"obj free after test");
    }
    printf("Resultat : %d%d test réussis.\n",count_success,test);
}

int main (int argc, char* argv[]) {
    unit_test(argc,argv);
    test_pyobj_new();

    exit(EXIT_SUCCESS);
}