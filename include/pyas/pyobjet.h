
/**
 * @file pyobjet.h
 * @author Kakou serges-williams <serges-williams.kakou@grenoble-inp.fr>
 * @brief Pyobjets.
 *
 * Pyobjets.
 */

#ifndef _PYOBJET_H_
#define _PYOBJET_H_

#ifdef __cplusplus
extern "C" {
#endif



#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

typedef enum {
    PAREN_LEFT,   // '('
    PAREN_RIGHT   // ')'
} paren_type;

typedef enum {
    BRACK_LEFT,   // '['
    BRACK_RIGHT   // ']'
} brack_type;

typedef enum {
    PYCST_None ,   // None
    PYCST_TRUE   // True
} pycst_type;


typedef enum {
    DIRECTIVES_SET,
    DIRECTIVES_INTERNED,
    DIRECTIVES_CONST,
    DIRECTIVES_NAMES,
    DIRECTIVES_TEXT,
    DIRECTIVES_LINE,
} directives_type;

typedef unsigned int pyobj_type;

struct pyobj_t;
// Déclaration du type pyobj_t
typedef struct pyobj *pyobj_t;
typedef struct {
    int version_pyvm;

    struct {
        uint32_t arg_count;
        uint32_t local_count;
        uint32_t stack_size;
        uint32_t flags;
    } header;

    pyobj_t parent;

    struct {
        struct {
            uint32_t magic;
            time_t timestamp;
            uint32_t source_size;
        } header;

        struct {
            pyobj_t interned;
            pyobj_t bytecode;
            pyobj_t consts;
            pyobj_t names;
            pyobj_t varnames;
            pyobj_t freevars;
            pyobj_t cellvars;
        } content;

        struct {
            pyobj_t filename;
            pyobj_t name;
            uint32_t firstlineno;
            pyobj_t lnotab;
        } trailer;
    } binary;
} py_codeblock;


// Définition de la structure pyobj
typedef struct pyobj {
    pyobj_type type;        // Type de l'objet Python
    unsigned int refcount;  // Compteur de références

    union {
        // **2. Constantes de différents types**
        struct {
            pyobj_t *value;  // Liste d'objets
            int size;        // Taille de la liste
        } list;

        struct {
            char *buffer;  // Contenu de la chaîne
            int length;    // Longueur de la chaîne
        } string;

        struct {
            char *content;// Contenu du commentaire
        }comment;

        struct {
            char *content;// Suite d'espaces et/ou de tabulations
        }blank;

        struct {
            int count;  // Nombre de retours à la ligne
        } newline;

        // ** Parenthèses et crochets**

        struct {
            char symbol;      // '(' ou ')'
            paren_type type;  // PAREN_LEFT ou PAREN_RIGHT
        } paren;

        struct {
            char symbol;      // '[' ou ']'
            brack_type type;  // BRACK_LEFT ou BRACK_RIGHT
        } brack;

        // **Symboles et constantes Python**
        struct {
            char *name;  // Nom du symbole
        } symbol;

        struct {
            char *name;  // Constantes Python:
            pycst_type type; //  None,True
        } pycst;

        struct {
            char *name;  // Constante Python:False
        } pyscst;

        // ** Mnémoniques du bytecode**   
        struct {
            char *mnemonic; //Noms de l'intruction
            int nparams; //noms du parametres requis
        }insn;
        
        struct {
            char symbol; // symbole :
        }colon;
        
        // ** Point-virgule**
        struct {
            char symbol; // symbole :
        }semicolon;

        struct {
            char *names;      // 
            directives_type type;  // 
        } directives;
        
        // ** Bloc de code**
        py_codeblock *codeblock;

        union {
            int32_t integer;  // Entier 
            int64_t integer64; // Entier non signé
            double   real     ;// Nombre flottant

            struct {              // Nombre complexe
                double real;
                double imag;
            }                       complex;
        }                       number;
    }                       py;

};


#ifdef __cplusplus
}
#endif

#endif /* _PYOBJET_H_ */
