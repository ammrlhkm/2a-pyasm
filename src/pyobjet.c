/**
 * @file pyobjet.c
 * @author Kakou serges_williams<serges-williams.kakou@grenoble-inp.fr>
 * @brief pyobjet.
 *
 */

#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <pyas/all.h>
#include <unitest/unitest.h>


// Création d'un objet
pyobj_t pyobj_new(pyobj_type type){
    pyobj_t obj = NULL;
    obj= calloc(1, sizeof(*obj));
    if( NULL == obj) {
        fprintf(stderr, "[%s] : error while allocating memory for pyobjt_t\n", __FUNCTION__);
        exit(1);
    }
    obj->type=type;
    obj->refcount=1;
    return obj;
}

// Libération d'un objet
void pyobj_free(pyobj_t obj){
    assert( NULL != obj );

if(obj->py.list.value==NULL){
    free( obj->py.list.value );
}

if(obj->py.string.buffer==NULL){
    free( obj->py.string.buffer );
}

if(obj->py.codeblock ==NULL){
    free( obj->py.codeblock );
}
    free(obj);
}

// Stocker un objet de type codeblock
pyobj_t pyobj_codeblock(){
    pyobj_t obj=pyobj_new(PYOBJ_CODE);
    obj->py.codeblock=calloc(1,sizeof(py_codeblock));
    if( NULL == obj->py.codeblock) {
        fprintf(stderr, "[%s] : error while allocating memory for pyobjt_t\n", __FUNCTION__);
        exit(1);
    }
return obj;
}

// Stocker un objet de type entier
pyobj_t pyobj_integer(lexem_t l){
    pyobj_t obj=pyobj_new(PYOBJ_INT);
    obj->py.number.integer=strtol(lexem_get_regexp(l),NULL,0);
    return obj;
}

// Stocker un objet de type entier 64
pyobj_t pyobj_integer64(lexem_t l){
    pyobj_t obj=pyobj_new(PYOBJ_INT64);
    obj->py.number.integer64=strtol(lexem_get_regexp(l),NULL,0);
    return obj;

}
// Stocker un objet de type string
pyobj_t pyobj_string(lexem_t l){
    pyobj_t obj=pyobj_new(PYOBJ_STRING);
    obj->py.string.length=strlen(lexem_get_regexp(l));
    obj->py.string.buffer=calloc(obj->py.string.length + 1,sizeof(char));
    if( NULL == obj->py.string.buffer) {
        fprintf(stderr, "[%s] : error while allocating memory for pyobjt_t\n", __FUNCTION__);
        exit(1);
    }

    return obj;
}

// Stocker un objet de type list
pyobj_t pyobj_list(pyobj_t obj){
    obj->py.list.size=1;
    obj->py.list.value=calloc(obj->py.list.size,sizeof(char));
    if( NULL == obj->py.list.value) {
        fprintf(stderr, "[%s] : error while allocating memory for pyobjt_t\n", __FUNCTION__);
        exit(1);
    }
    obj->py.list.value=obj;
    return obj;


}
// Ajouter un élément dans une liste pyobj
pyobj_t pyobj_list_add(pyobj_t pyobj_list, pyobj_t pyobj_new) {
    assert(NULL != pyobj_list);
    assert(pyobj_list->type == PYOBJ_LIST);
    int new_size = pyobj_list->py.list.size + 1;
    pyobj_list->py.list.value = realloc(pyobj_list->py.list.value, new_size * sizeof(pyobj_t));
    if (NULL == pyobj_list->py.list.value) {
        fprintf(stderr, "[%s] : error while reallocating memory for list\n", __FUNCTION__);
        exit(1);
    }
    pyobj_list->py.list.value[new_size - 1] = pyobj_new;
    pyobj_list->py.list.size = new_size;

    return pyobj_list;
}

 // Stocker un objet de type entier 64 bits
pyobj_t pyobj_real(lexem_t l){
    pyobj_t obj=pyobj_new(PYOBJ_FLOAT);
    obj->py.number.real=strtol(lexem_get_regexp(l),NULL,0);
    return obj;

}

// Stocker un objet de liste de lexem
pyobj_t pyobj_lexem(list_t l){
    pyobj_t obj=pyobj_new(PYOBJ_LIST);
    assert(NULL != l);
    obj->py.lexem=l;
    return obj;

}
