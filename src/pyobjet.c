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
        case PYOBJ_INTERNED:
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
    obj->py.string.length -= 2;  // Enlever les guillemets
    strncpy(obj->py.string.buffer, &(value[1]), obj->py.string.length);  // Copier la valeur dans le buffer

    return obj;
}

// Stocker un objet de type string
pyobj_t pyobj_pycst(lexem_t l) {
    if(strcmp(lexem_get_regexp(l), "None") == 0) {
        return pyobj_new(PYOBJ_NONE);
    } else if(strcmp(lexem_get_regexp(l), "True") == 0) {
        return pyobj_new(PYOBJ_TRUE);
    } else if(strcmp(lexem_get_regexp(l), "False") == 0) {
        return pyobj_new(PYOBJ_FALSE);
    } else {
        return pyobj_new(PYOBJ_NULL);
    }
}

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


}

// Ajouter un élément dans une liste pyobj
pyobj_t pyobj_list_add(pyobj_t pyobj_list, pyobj_t pyobj_new) {
    if(pyobj_list->type != PYOBJ_LIST && pyobj_list->type != PYOBJ_TUPLE) {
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

void print_code(py_codeblock* code) {
    printf("\n");
    printf("Version VM Python: %d\n",code->version_pyvm);
    printf("Header:\n");
    printf("Nombre d'arguments: %d\n",code->header.arg_count);
    printf("Nombre de variables locales: %d\n",code->header.local_count);    
    printf("Taille de la pile: %d\n",code->header.stack_size);
    printf("Drapeaux: %d\n",code->header.flags);
    printf("Content:\n");
    printf("Chaînes internées:\n");
    print_pys_file(code->binary.content.interned);
    printf("Code source:\n");
    print_pys_file(code->binary.content.bytecode);
    printf("\nConstantes:\n");
    print_pys_file(code->binary.content.consts);
    printf("Noms:\n");
    print_pys_file(code->binary.content.names);
    printf("Noms de variables:\n");
    print_pys_file(code->binary.content.varnames);
    printf("Variables libres:\n");
    print_pys_file(code->binary.content.freevars);
    printf("Variables locales:\n");
    print_pys_file(code->binary.content.cellvars);
    printf("Trailer:\n");
    printf("Nom du fichier:\n");
    print_pys_file(code->binary.trailer.filename);
    printf("\nNom de la fonction:\n");
    print_pys_file(code->binary.trailer.name);
    printf("\nNuméro de la premiere ligne: %d\n",code->binary.trailer.firstlineno);
    printf("lnotab:\n");
    print_pys_file(code->binary.trailer.lnotab);
    printf("\n");

    return;
}

const char* getPyobjType(pyobj_type type) {
  switch(type) {
    case PYOBJ_NULL : return "PYOBJ_NULL";
    case PYOBJ_NONE : return "PYOBJ_NONE";
    case PYOBJ_FALSE : return "PYOBJ_FALSE";
    case PYOBJ_TRUE : return "PYOBJ_TRUE";
    case PYOBJ_INT : return "PYOBJ_INT";
    case PYOBJ_INT64 : return "PYOBJ_INT64";
    case PYOBJ_FLOAT : return "PYOBJ_FLOAT";
    case PYOBJ_BINARY_FLOAT : return "PYOBJ_BINARY_FLOAT";
    case PYOBJ_COMPLEX : return "PYOBJ_COMPLEX";
    case PYOBJ_BINARY_COMPLEX : return "PYOBJ_BINARY_COMPLEX";
    case PYOBJ_STRING : return "PYOBJ_STRING";
    case PYOBJ_STRINGREF : return "PYOBJ_STRINGREF";
    case PYOBJ_TUPLE : return "PYOBJ_TUPLE";
    case PYOBJ_LIST : return "PYOBJ_LIST";
    case PYOBJ_DICT : return "PYOBJ_DICT";
    case PYOBJ_SET : return "PYOBJ_SET";
    case PYOBJ_STOP_ITER : return "PYOBJ_STOP_ITER";
    case PYOBJ_ELLIPSIS : return "PYOBJ_ELLIPSIS";
    case PYOBJ_LONG : return "PYOBJ_LONG";
    case PYOBJ_UNICODE : return "PYOBJ_UNICODE";
    case PYOBJ_INTERNED : return "PTOBJ_INTERNED";
    case PYOBJ_UNKNOWN : return "PYOBJ_UNKNOWN";
    case PYOBJ_FROZENSET : return "PYOBJ_FROZENSET";
    case PYOBJ_CODE : return "PYOBJ_CODE";
    default : return "UNKNOWN";
  }
}

void print_pys_file (pyobj_t file_pys) {

    if(file_pys == NULL) {
        return;
    }
    printf("|_%s",getPyobjType(file_pys->type));
    int i=0;

    switch(file_pys->type) {
            case PYOBJ_NULL :
                printf(": NULL\n");
                break;
            case PYOBJ_NONE :
                printf(": None\n");
                break;
            case PYOBJ_FALSE :
                printf(": False\n");
                break;
            case PYOBJ_TRUE :
                printf(": True\n");
                break;
            case PYOBJ_INT :
                printf(": %d\n",file_pys->py.number.integer);
                break;
            case PYOBJ_INT64 :
                printf(": %ld\n",file_pys->py.number.integer64);
                break;
            case PYOBJ_FLOAT :
                printf(": %f\n",file_pys->py.number.real);
                break;
            case PYOBJ_BINARY_FLOAT :
                printf("\n");
                break;
            case PYOBJ_COMPLEX :
                printf(": %f + i(%f)\n",file_pys->py.number.complex.real,file_pys->py.number.complex.imag);
                break;
            case PYOBJ_BINARY_COMPLEX :
                break;
            case PYOBJ_STRING :
                printf(": ");
                while( i < file_pys->py.string.length){
                    printf("%c",file_pys->py.string.buffer[i]);
                    i++;
                }
                break;
            case PYOBJ_STRINGREF :
                printf("\n");
                break;
            case PYOBJ_TUPLE :
                printf(": (\n");
                while(i<(file_pys->py.list.size)){
                    printf("\t");
                    print_pys_file(file_pys->py.list.value[i]);
                    i++;
                }
                printf(")\n");
                break;
            case PYOBJ_LIST :
                printf(": [");
                while(i<(file_pys->py.list.size)){
                    print_pys_file(file_pys->py.list.value[i]);
                    i++;
                }
                printf("]\n");
                break;
            case PYOBJ_DICT :
                printf(": {");
                while(i<(file_pys->py.list.size)){
                    print_pys_file(file_pys->py.list.value[i]);
                    i++;
                }
                printf("}\n");
                break;
            case PYOBJ_SET :
                printf(": <");
                while(i<(file_pys->py.list.size)){
                    print_pys_file(file_pys->py.list.value[i]);
                    i++;
                }
                printf(">\n");
                break;
            case PYOBJ_STOP_ITER :
                printf("\n");
                break;
            case PYOBJ_ELLIPSIS :
                printf("\n");
                break;
            case PYOBJ_LONG :
                printf("\n");
                break;
            case PYOBJ_UNICODE :
                printf("\n");
                break;
            case PYOBJ_INTERNED :
                printf("\n");
                break;
            case PYOBJ_UNKNOWN :
                list_print(file_pys->py.lexem,lexem_print);
                printf("\n");
                break;
            case PYOBJ_FROZENSET :
                printf("\n");
                break;
            case PYOBJ_CODE :
                print_code(file_pys->py.codeblock);
                break;
            default :
                printf("\n");
                break;
    }
    return;
}
