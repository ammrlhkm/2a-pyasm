/**
 * @file test-pyobj-print.c
 * @author Marie Dumas <marie.dumas@grenoble-inp.org>
 * @brief Unit tests for pyobj_write.
 *
 * Unit tests for pyobj_print.
 */

#include <unitest/unitest.h>
#include <pyas/parse.h>
#include <pyas/pyobjet.h>
#include <pyas/parse_pyobj.h>
#include <pyas/pyasm.h>
#include <string.h>



static void test_pyobj_write_constant(){
    test_suite("Test for writing a constant obj to a binary file");

    //Obj constant
    pyobj_t const_obj = pyobj_new(PYOBJ_INT);
    const_obj->py.number.integer = 100;
    //Vérif obj
    test_assert(const_obj != NULL, "const_obj is not null");
    test_assert(const_obj->type == PYOBJ_INT, "const_obj is a PYOBJ_INT type");
    test_assert(const_obj->py.number.integer == 100, "const_obj value is correct");

    //Creation fichier
    char *filename = "test_constant.bin";
    FILE *file = fopen(filename, "w+");
    test_assert(file != NULL, "File created and opened");

    int obj_wr = pyobj_write_constant(file, const_obj);
    test_assert(obj_wr == 0, "pyobj success");

    //lecture type
    file = fopen(filename, "r+");
    char type;
    fread(&type, sizeof(char), 1, file);
    test_assert( type == PYOBJ_INT, "Type read in the file is correct");

    //lecture valeur
    int value;
    fread(&value, sizeof(int), 1, file);
    test_assert( value == 100, "Value read in the file is correct");

    //liberation memoire
    fclose(file);
    pyobj_free(const_obj);
    remove(filename);
    const_obj = NULL;
    test_assert(const_obj == NULL, "const_obj free after test");
}


static void test_pyobj_write_number(){
    test_suite("Test for writing a number obj to a binary file");

    //Obj number : float
    pyobj_t number_obj = pyobj_new(PYOBJ_FLOAT);
    number_obj->py.number.real = 101.987;
    //Vérif obj
    test_assert(number_obj != NULL, "number_obj is not null");
    test_assert(number_obj->type == PYOBJ_FLOAT, "number_obj is a PYOBJ_FLOAT type");
    test_assert(number_obj->py.number.real == 101.987, "number_obj value is correct");

    //Creation fichier
    char *filename = "test_number.bin";
    FILE *file = fopen(filename, "w+");
    test_assert(file != NULL, "File created and opened");

    int obj_wr = pyobj_write_number(file, number_obj);
    test_assert(obj_wr == 0, "pyobj success");

    //lecture type
    file = fopen(filename, "r+");
    char type;
    fread(&type, sizeof(char), 1, file);
    test_assert( type == PYOBJ_FLOAT, "Type read in the file is correct");

    //lecture valeur
    int value;
    fread(&value, sizeof(int), 1, file);
    test_assert( value == 101.987, "Value read in the file is correct");

    //liberation memoire
    fclose(file);
    pyobj_free(number_obj);
    remove(filename);
    number_obj = NULL;
    test_assert(number_obj == NULL, "number_obj free after test");
}


static void test_pyobj_write_string(){
    test_suite("Test for writing a string obj to a binary file");

    //Obj string
    pyobj_t string_obj = pyobj_new(PYOBJ_STRING);
    string_obj->py.string.buffer = "I'm Writing";
    string_obj->py.string.length = strlen("I'm Writing");
    //Vérif obj
    test_assert(string_obj != NULL, "string_obj is not null");
    test_assert(string_obj->type == PYOBJ_STRING, "string_obj is a PYOBJ_STRING type");
    test_assert(string_obj->py.string.length == 11, "string_obj length is correct");
    test_assert(strcmp(string_obj->py.string.buffer,"I'm Writing") == 0, "string_obj value is correct");

    //Creation fichier
    char *filename = "test_string.bin";
    FILE *file = fopen(filename, "w+");
    test_assert(file != NULL, "File created and opened");

    int obj_wr = pyobj_write_string(file, string_obj);
    test_assert(obj_wr == 0, "pyobj success");

    //lecture type
    file = fopen(filename, "r+");
    char type;
    fread(&type, sizeof(char), 1, file);
    test_assert( type == PYOBJ_STRING, "Type read in the file is correct");

    //lecture de la longueur de la chaine
    int length;
    fread(&length, sizeof(int), 1, file);
    test_assert( length == 11, "Length read in the file is correct");


    //lecture valeur de la chaine
    char buffer[256] = {0};
    fread(buffer, sizeof(char), length, file);
    test_assert( strcmp(buffer, "I'm Writing") == 0, "String Value read in the file is correct");

    //liberation memoire
    fclose(file);
    pyobj_free(string_obj);
    remove(filename);
    string_obj = NULL;
    test_assert(string_obj == NULL, "string_obj free after test");
}


static void test_pyobj_write_list(){
   test_suite("Test for writing a list obj to a binary file");

    //Obj list
    pyobj_t list_obj = pyobj_new(PYOBJ_LIST);
    list_obj->py.list.size = 2;
    list_obj->py.list.value = calloc(2, sizeof(pyobj_t));

    //Ajouts des element de la liste
    list_obj->py.list.value[0] = pyobj_new(PYOBJ_INT);
    list_obj->py.list.value[0]->py.number.integer = 100;

    list_obj->py.list.value[1] = pyobj_new(PYOBJ_STRING);
    list_obj->py.list.value[1]->py.string.buffer = "Hello";
    list_obj->py.list.value[1]->py.string.length = strlen("Hello");
    
    //Vérif obj
    test_assert(list_obj != NULL, "list_obj is not null");
    test_assert(list_obj->type == PYOBJ_LIST, "list_obj is a PYOBJ_LIST type");
    test_assert(list_obj->py.list.size == 2, "list_obj size is correct");

    //Creation fichier
    char *filename = "test_list.bin";
    FILE *file = fopen(filename, "w+");
    test_assert(file != NULL, "File created and opened");

    int obj_wr = pyobj_write_list_tuple(file, list_obj);
    test_assert(obj_wr == 0, "pyobj success");

    //lecture type
    file = fopen(filename, "r+");
    char type;
    fread(&type, sizeof(char), 1, file);
    test_assert( type == PYOBJ_LIST, "Type read in the file is correct");

    //lecture de la taille de la liste
    int size;
    fread(&size, sizeof(int), 1, file);
    test_assert( size == 3, "Size read in the file is correct");


    //lecture du premier element
    char type_element;
    fread(&type_element, sizeof(char), 1, file);
    test_assert( type_element == PYOBJ_INT, "First elemen type read in the file is correct");
    int type_value;
    fread(&type_value, sizeof(int), 1, file);
    test_assert( type_value == 100, "First elemen value read in the file is correct");

    //lecture du deuxieme element
    fread(&type_element, sizeof(char), 1, file);
    test_assert( type_element == PYOBJ_STRING, "Second elemen type read in the file is correct");
    int length;
    fread(&length, sizeof(int), 1, file);
    test_assert( length == 5, "Second element length read in the file is correct");
    char buffer[256] = {0};
    fread(buffer, sizeof(char), length, file);
    test_assert( strcmp(buffer, "Hello") == 0, "Second element string Value read in the file is correct");
    

    //liberation memoire
    fclose(file);
    pyobj_free(list_obj);
    remove(filename);
    list_obj = NULL;
    test_assert(list_obj == NULL, "list_obj free after test");
}

static void test_pyobj_write_tuple(){
    test_suite("Test for writing a tuple obj to a binary file");

    //Obj tuple
    pyobj_t tuple_obj = pyobj_new(PYOBJ_TUPLE);
    tuple_obj->py.list.size = 2;
    tuple_obj->py.list.value = calloc(2, sizeof(pyobj_t));

    //Ajouts des element 
    tuple_obj->py.list.value[0] = pyobj_new(PYOBJ_INT);
    tuple_obj->py.list.value[0]->py.number.integer = 100;

    tuple_obj->py.list.value[1] = pyobj_new(PYOBJ_STRING);
    tuple_obj->py.list.value[1]->py.string.buffer = "Hello";
    tuple_obj->py.list.value[1]->py.string.length = strlen("Hello");
    
    //Vérif obj
    test_assert(tuple_obj != NULL, "list_obj is not null");
    test_assert(tuple_obj->type == PYOBJ_TUPLE, "list_obj is a PYOBJ_LIST type");
    test_assert(tuple_obj->py.list.size == 2, "list_obj size is correct");

    //Creation fichier
    char *filename = "test_tuple.bin";
    FILE *file = fopen(filename, "w+");
    test_assert(file != NULL, "File created and opened");

    int obj_wr = pyobj_write_list_tuple(file, tuple_obj);
    test_assert(obj_wr == 0, "pyobj success");

    //lecture type
    file = fopen(filename, "r+");
    char type;
    fread(&type, sizeof(char), 1, file);
    test_assert( type == PYOBJ_TUPLE, "Type read in the file is correct");

    //lecture de la taille du tuple
    int size;
    fread(&size, sizeof(int), 1, file);
    test_assert( size == 3, "Size read in the file is correct");


    //lecture du premier element
    char type_element;
    fread(&type_element, sizeof(char), 1, file);
    test_assert( type_element == PYOBJ_INT, "First elemen type read in the file is correct");
    int type_value;
    fread(&type_value, sizeof(int), 1, file);
    test_assert( type_value == 100, "First elemen value read in the file is correct");

    //lecture du deuxieme element
    fread(&type_element, sizeof(char), 1, file);
    test_assert( type_element == PYOBJ_STRING, "Second elemen type read in the file is correct");
    int length;
    fread(&length, sizeof(int), 1, file);
    test_assert( length == 5, "Second element length read in the file is correct");
    char buffer[256] = {0};
    fread(buffer, sizeof(char), length, file);
    test_assert( strcmp(buffer, "Hello") == 0, "Second element string Value read in the file is correct");
    

    //liberation memoire
    fclose(file);
    pyobj_free(tuple_obj);
    remove(filename);
    tuple_obj = NULL;
    test_assert(tuple_obj == NULL, "tuple_obj free after test");
}

int pyobj_write_code( FILE *fp, pyobj_t code );

static void test_pyobj_write_code(){
    test_suite("Test for writing a code obj to a binary file");

    //Obj code
    list_t l = lex("config/lex_def.txt", "test-data/pyasm_unit_test/basic.pys");
    pyobj_t code_obj = parse_pyobj_pys(&l);

    //Creation fichier
    char *filename = "test_code.bin";
    FILE *file = fopen(filename, "w+");
    test_assert(file != NULL, "File created and opened");

    int obj_wr = pyobj_write_code(file, code_obj);
    test_assert(obj_wr == 0, "pyobj success");

    //lecture 
    file = fopen(filename, "r+");


    //verif version pyvm
    int version_pyvm;
    fread(&version_pyvm, sizeof(int), 1, file);
    test_assert(version_pyvm == 0x03f3, "Version_pyvm is correct");

    //verif champs binary header
    uint32_t magic;     
    time_t timestamp;   
    fread(&magic, sizeof(uint32_t), 1, file);
    test_assert(magic == 0x0d0a, "magic is correct");  
    fread(&timestamp, sizeof(time_t), 1, file);
    test_assert(timestamp == 0x727e8967, "timestamp is correct");    

    //verif champs header
    uint32_t arg_count, stack_size, flags, local_count;
    pyobj_type type;
    fread(&type, sizeof(pyobj_type), 1, file); 
    test_assert(type == PYOBJ_CODE, "type is correct"); 
    fread(&arg_count, sizeof(u_int32_t), 1, file);
    test_assert(arg_count == 0x0, "arg_count is correct");
    fread(&local_count, sizeof(u_int32_t), 1, file);
    test_assert(local_count == 0x0, "local_count is correct");
    fread(&stack_size, sizeof(uint32_t), 1, file);
    test_assert(stack_size == 0x01000000, "stack_size is correct");
    fread(&flags, sizeof(u_int32_t), 1, file);
    test_assert(flags == 0x00000040, "flags is correct"); 

    //verif  string
    fread(&type, sizeof(pyobj_type), 1, file); 
    test_assert(type == PYOBJ_STRING, "type is correct");
    int length;
    fread(&length, sizeof(int), 1, file);
    test_assert(length == 15, "length is correct");
    char *buffer;
    fread(buffer, sizeof(char*), 1, file);
    test_assert(buffer == 0x6400005a0000650000474864010053, "value string is correct");

    //verif tuple
    fread(&type, sizeof(pyobj_type), 1, file); 
    test_assert(type == PYOBJ_TUPLE, "type is correct");
    int size_csts;
    fread(&size_csts, sizeof(int), 1, file);
    test_assert(size_csts == 0x02000000, "size is correct");
    fread(&type, sizeof(pyobj_type), 1, file); 
    test_assert(type == PYOBJ_INTERNED, "type is correct");
    int length;
    fread(&length, sizeof(int), 1, file);
    test_assert(length == 0x04000000, "length is correct");
    char *buffer;
    fread(buffer, sizeof(char*), 1, file);
    test_assert(buffer == 0x32303231, "value string is correct");
    fread(&type, sizeof(pyobj_type), 1, file); 
    test_assert(type == PYOBJ_NONE, "type is correct");

    //verif tuple 2
    fread(&type, sizeof(pyobj_type), 1, file); 
    test_assert(type == PYOBJ_TUPLE, "type is correct");
    int size_names;
    fread(&size_names, sizeof(int), 1, file);
    test_assert(size_names == 0x01000000, "size is correct");
    fread(&type, sizeof(pyobj_type), 1, file); 
    test_assert(type == PYOBJ_INTERNED, "type is correct");
    int length;
    fread(&length, sizeof(int), 1, file);
    test_assert(length == 0x01000000, "length is correct");
    char *buffer;
    fread(buffer, sizeof(char*), 1, file);
    test_assert(buffer == 'c', "value string is correct");
    
    //verif tuple 3
    fread(&type, sizeof(pyobj_type), 1, file); 
    test_assert(type == PYOBJ_TUPLE, "type is correct");
    int size_varnames;
    fread(&size_varnames, sizeof(int), 1, file);
    test_assert(size_varnames == 0x00000000, "size is correct");

    //verif tuple 4
    fread(&type, sizeof(pyobj_type), 1, file); 
    test_assert(type == PYOBJ_TUPLE, "type is correct");
    int size_freevars;
    fread(&size_freevars, sizeof(int), 1, file);
    test_assert(size_freevars == 0x00000000, "size is correct");
    
    //verif tuple 5
    fread(&type, sizeof(pyobj_type), 1, file); 
    test_assert(type == PYOBJ_TUPLE, "type is correct");
    int size_cellvars;
    fread(&size_cellvars, sizeof(int), 1, file);
    test_assert(size_cellvars == 0x00000000, "size is correct");

    //verif string
    fread(&type, sizeof(pyobj_type), 1, file); 
    test_assert(type == PYOBJ_STRING, "type is correct");
    int length;
    fread(&length, sizeof(int), 1, file);
    test_assert(length == 34, "length is correct");
    char *buffer;
    fread(buffer, sizeof(char*), 1, file);
    //test_assert(buffer == 0x746573742d646174612f707961736d5f756e69745f746573742f62617369632e7079, "value string is correct");

    //verif interned
    fread(&type, sizeof(pyobj_type), 1, file); 
    test_assert(type == PYOBJ_INTERNED, "type is correct");
    int length_name;
    fread(&length_name, sizeof(int), 1, file);
    test_assert(length_name == 0x08000000, "length is correct");
    char *buffer;
    fread(buffer, sizeof(char*), 1, file);
    test_assert(buffer == 0x3c6d6f64756c653e, "value string is correct");
    //verif 
    uint32_t firstlineno;
    fread(&firstlineno, sizeof(pyobj_t), 1, file); 
    test_assert(firstlineno == 0x01000000, "firstlineno is correct");
    fread(&type, sizeof(pyobj_type), 1, file); 
    test_assert(type == PYOBJ_STRING, "type is correct");
    pyobj_t lnotab;
    fread(&lnotab, sizeof(pyobj_t), 1, file); 
    test_assert(lnotab == 0x020000000601, "lnotab is correct");

    //liberation memoire
    fclose(file);
    pyobj_free(code_obj);
    remove(filename);
    code_obj = NULL;
    test_assert(code_obj == NULL, "code_obj free after test");
}


int main(int argc, char* argv[]){
    unit_test(argc,argv);
    test_pyobj_write_constant();
    test_pyobj_write_number();
    test_pyobj_write_string();
    test_pyobj_write_list();
    test_pyobj_write_tuple();
    exit(EXIT_SUCCESS);
}