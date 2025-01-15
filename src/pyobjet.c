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

if(obj->py.list.value=NULL){
    free( obj->py.list.value );
}

if(obj->py.string.buffer=NULL){
    free( obj->py.string.buffer );
}

if(obj->py.codeblock =NULL){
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
    obj->py.string.buffer=calloc(obj->py.string.length,sizeof(char));
    if( NULL == obj->py.string.buffer) {
        fprintf(stderr, "[%s] : error while allocating memory for pyobjt_t\n", __FUNCTION__);
        exit(1);
    }

    return obj;
}

// Stocker un objet de type list
pyobj_t pyobj_list(lexem_t l){

    

}

// Stocker un objet de type entier 64 bits
pyobj_t pyobj_integer64(lexem_t l){


}
