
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

// Type d'objets (cf. Table C.1 du sujet)
typedef enum {
    PYOBJ_NULL = 'O',                   // Objet NULL
    PYOBJ_NONE = 'N',                   // Objet None
    PYOBJ_FALSE = 'F',                  // Objet False
    PYOBJ_TRUE = 'T',                   // Objet True
    PYOBJ_INT = 'i',                    // Objet entier 4 bits
    PYOBJ_INT64 = 'I',                  // Objet entier 64 bits
    PYOBJ_FLOAT = 'f',                  // Objet chaîne d'un réel (max 17 charactères)
    PYOBJ_BINARY_FLOAT = 'g',           // Objet réel binaire sur 8 octets (double)
    PYOBJ_COMPLEX = 'x',                // Objet deux chaînes pour un complexe
    PYOBJ_BINARY_COMPLEX = 'y',         // Objet deux réels pour un complexe
    PYOBJ_STRING = 's',                 // Objet chaîne
    // PYOBJ_REF = 'r',                    // Objet référence à un objet               (Python3.x)
    PYOBJ_STRINGREF = 'R',              // Objet référence à une chaîne internée
    PYOBJ_TUPLE = '(',                  // Objet tuple
    // PYOBJ_SMALL_TUPLE = ')',            // Objet petit tuple                        (Python3.x)
    PYOBJ_LIST = '[',                   // Objet liste
    PYOBJ_DICT = '{',                   // Objet dictionnaire
    PYOBJ_SET = '<',                    // Objet ensemble
    PYOBJ_ASCII = 'a',                  // Objet chaîne ASCII                       (Python 3.x)
    PYOBJ_ASCII_INTERNED = 'A',         // Objet chaîne ASCII internée              (Python 3.x)
    PYOBJ_SHORT_ASCII = 'z',            // Objet petite chaîne ASCII                (Python 3.x)
    PYOBJ_SHORT_ASCII_INTERNED = 'Z',   // Objet petite chaîne ASCII internée       (Python 3.x)
    PYOBJ_CODE = 'c',                   // Objet code
    PYOBJ_STOP_ITER = 'S',              // Objet arrêt d'un itérateur
    PYOBJ_ELLIPSIS = '.',               // Objet ...
    PYOBJ_LONG = 'l',                   // Objet entier signé en base 15
    PYOBJ_UNICODE = 'u',                // Objet chaîne unicode
    PYOBJ_INTERNED = 't',               // Objet chaîne unicode internée
    PYOBJ_UNKNOWN = '?',                // Objet de type inconnu
    PYOBJ_FROZENSET = '>',              // Objet ensemble en lecture seule
} pyobj_type;

struct pyobj_t;
typedef struct pyobj *pyobj_t;

// Objet de code Python 2.7 (cf. Code Source 9.3 du sujet)
typedef struct {
    int version_pyvm;               // Version de la VM Python

    struct {
        uint32_t arg_count;         // Nombre d'arguments
        uint32_t local_count;       // Nombre de variables locales
        uint32_t stack_size;        // Taille de la pile
        uint32_t flags;             // Drapeaux
    } header;                   

    pyobj_t parent;                 // Code parent

    struct {
        struct {
            uint32_t magic;         // Magique 
            time_t timestamp;       // Timestamp
            uint32_t source_size;   // Taille du code source
        } header;               

        struct {
            pyobj_t interned;       // Chaînes internées        
            pyobj_t bytecode;       // Code source
            pyobj_t consts;         // Constantes
            pyobj_t names;          // Noms
            pyobj_t varnames;       // Noms de variables
            pyobj_t freevars;       // Variables libres
            pyobj_t cellvars;       // Variables locales
        } content;

        struct {
            pyobj_t filename;       // Nom du fichier
            pyobj_t name;           // Nom de la fonction
            uint32_t firstlineno;   // Numéro de la première ligne
            pyobj_t lnotab;         // lnotab
        } trailer;
    } binary;
} py_codeblock;

struct pyobj {
    pyobj_type type;                    // Type de l'objet (cf. enum pyobj_type)
    unsigned int refcount;              // Compteur de références

    union {
        struct {
            pyobj_t *value;             // Liste d'objets
            int size;                   // Taille de la liste
        } list;                     // List / Tuple / Set

        struct {
            char *buffer;               // Contenu de la chaîne
            int length;                 // Longueur de la chaîne
        } string;                   // String / Unicode
        list_t lexem;
        py_codeblock *codeblock;    // Objet de code

        union {
            int32_t integer;            // Entier 
            int64_t integer64;          // Entier non signé
            double real;                // Nombre flottant

            struct {                    
                double real;
                double imag;
            } complex;                  // Nombre complexe
        } number;                   // Integer / Int64 / Float / Complex
    } py;
};

// Création d'un objet
pyobj_t pyobj_new(pyobj_type type);

// Libération d'un objet
void pyobj_free(pyobj_t obj);

// Stocker un objet de type codeblock
pyobj_t pyobj_codeblock();

// Stocker un objet de type entier
pyobj_t pyobj_integer(lexem_t l);

// Stocker un objet de type string
pyobj_t pyobj_string(lexem_t l);

// Stocker un objet de type list
//pyobj_t pyobj_list(pyobj_t obj);

// Stocker un objet de liste de lexem
pyobj_t pyobj_lexem(list_t l);

// Stocker un objet de type entier 64 bits
pyobj_t pyobj_integer64(lexem_t l);

// Stocker un objet de type flottant ou chaîne d'un réel
pyobj_t pyobj_real(lexem_t l);

// Ajouter un élément dans une liste pyobj
pyobj_t pyobj_list_add(pyobj_t pyobj_list, pyobj_t pyobj_new); // pyobj_t list est de type PYOBJ_LIST

// Stocker un objet de type constant
pyobj_t pyobj_pycst(lexem_t l);

// Sous-fonction lié à celle d'affichage d'un pyobj
// spécialement dédiée au pyobj de type "code"
void print_code(py_codeblock* code);

// Fonction d'affichage d'un pyobjet passé en paramètres
// Assertion: file_pys != NULL
void print_pys_file (pyobj_t file_pys);

#ifdef __cplusplus
}
#endif

#endif /* _PYOBJET_H_ */

