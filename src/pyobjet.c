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
void pyobj_free(pyobj_t obj) {
    if (obj == NULL) return;  // Vérifier si l'objet est déjà NULL

    // Décrémenter le compteur de références
    if (--obj->refcount > 0) {
        return;  // L'objet est encore utilisé ailleurs
    }

    switch (obj->type) {
        case PYOBJ_LIST:
        case PYOBJ_TUPLE:
        case PYOBJ_SET:
        case PYOBJ_FROZENSET:
            if (obj->py.list.value != NULL) {
                for (int i = 0; i < obj->py.list.size; i++) {
                    pyobj_free(obj->py.list.value[i]);  // Libération récursive
                }
                free(obj->py.list.value);
            }
            break;

        case PYOBJ_STRING:
        case PYOBJ_UNICODE:
        case PTOBJ_INTERNED:
            if (obj->py.string.buffer != NULL) {
                free(obj->py.string.buffer);
            }
            break;

        case PYOBJ_CODE:
            if (obj->py.codeblock != NULL) {
                // Libération récursive des sous-objets
                pyobj_free(obj->py.codeblock->parent);

                pyobj_free(obj->py.codeblock->binary.content.interned);
                pyobj_free(obj->py.codeblock->binary.content.bytecode);
                pyobj_free(obj->py.codeblock->binary.content.consts);
                pyobj_free(obj->py.codeblock->binary.content.names);
                pyobj_free(obj->py.codeblock->binary.content.varnames);
                pyobj_free(obj->py.codeblock->binary.content.freevars);
                pyobj_free(obj->py.codeblock->binary.content.cellvars);

                pyobj_free(obj->py.codeblock->binary.trailer.filename);
                pyobj_free(obj->py.codeblock->binary.trailer.name);
                pyobj_free(obj->py.codeblock->binary.trailer.lnotab);

                free(obj->py.codeblock);
            }
            break;
        
        case PYOBJ_UNKNOWN: // for lexem
            if (obj->py.lexem != NULL) {
                list_delete(obj->py.lexem, lexem_delete);
            }
            break;

        default:
            // Types simples (int, float, etc.) ne nécessitent pas de libération particulière
            break;
    }
    free(obj);  // Libération de l'objet lui-même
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
pyobj_t pyobj_string(lexem_t l) {
    pyobj_t obj = pyobj_new(PYOBJ_STRING);
    
    const char* value = lexem_get_regexp(l);  // Récupérer la chaîne du lexème
    obj->py.string.length = strlen(value);     // Définir la longueur de la chaîne

    obj->py.string.buffer = calloc(obj->py.string.length + 1, sizeof(char));  // Allouer la mémoire
    if (NULL == obj->py.string.buffer) {
        fprintf(stderr, "[%s] : error while allocating memory for pyobj_t\n", __FUNCTION__);
        exit(1);
    }

    strcpy(obj->py.string.buffer, value);  // Copier la valeur dans le buffer

    return obj;
}
/*
// Stocker un objet de type list
pyobj_t pyobj_list(pyobj_t obj){
    obj->py.list.size=1;
    obj->py.list.value=calloc(obj->py.list.size,sizeof(char));
    if( NULL == obj->py.list.value) {
        fprintf(stderr, "[%s] : error while allocating memory for pyobjt_t\n", __FUNCTION__);
        exit(1);
    }
    obj->py.list.value=&obj;
    return obj;
<<<<<<< HEAD
}
=======


}*/
>>>>>>> 97f8a9d (pyobjet.c et git pyobjet.h)

// Ajouter un élément dans une liste pyobj
pyobj_t pyobj_list_add(pyobj_t pyobj_list, pyobj_t pyobj_new) {
    if(pyobj_list->type != PYOBJ_LIST) {
        fprintf(stderr, "[%s] : pyobj_list type is not PYOBJ_LIST\n", __FUNCTION__);
        exit(1);
    }

    if(NULL == pyobj_list->py.list.value) {
        pyobj_list->py.list.value = calloc(1, sizeof(pyobj_t));
        if (NULL == pyobj_list->py.list.value) {
            fprintf(stderr, "[%s] : error while allocating memory for list\n", __FUNCTION__);
            exit(1);
        }
        pyobj_list->py.list.value[0] = pyobj_new;
        pyobj_list->py.list.size = 1;
        return pyobj_list;
    } else {
        pyobj_t *tmp = realloc(pyobj_list->py.list.value, (pyobj_list->py.list.size + 1) * sizeof(pyobj_t));
        if (NULL == tmp) {
            fprintf(stderr, "[%s] : error while reallocating memory for list\n", __FUNCTION__);
            exit(1);
        }
        pyobj_list->py.list.value = tmp;
        pyobj_list->py.list.value[pyobj_list->py.list.size] = pyobj_new;
        pyobj_list->py.list.size++;
        return pyobj_list;
    }
}

 // Stocker un objet de type entier 64 bits
pyobj_t pyobj_real(lexem_t l){
    pyobj_t obj=pyobj_new(PYOBJ_FLOAT);
    obj->py.number.real=strtod(lexem_get_regexp(l),NULL);
    return obj;

}

// Stocker un objet de liste de lexem
pyobj_t pyobj_lexem(list_t l){
    pyobj_t obj=pyobj_new(PYOBJ_UNKNOWN);
    obj->py.lexem=l;
    return obj;

}
