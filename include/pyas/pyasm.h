/**
 * @file pyasm.h
 * @author Muhammad Ammar Lukman Hakim <muhammad-ammar.lukman-hakim@grenoble-inp.org>
 * @brief Pyasm.
 *
 * Pyasm.
 */

#ifndef _PYASM_H_
#define _PYASM_H_

#include <pyas/all.h>

#ifdef __cplusplus
extern "C" {
#endif

// Fonction qui produira le bytecode et lnotab 
// à partir de la liste des lexèmes
// @param code : pyobj_t de type code
// @return 0 si le désassemblage s'est bien passé, -1 sinon
int pyasm ( pyobj_t code );

// Fonction de génération du bytecode
// @param code : pyobj_t de type code
// @return 0 si la génération du bytecode s'est bien passée, -1 sinon
int pyasm_generate_bytecode ( pyobj_t code, list_t list_lexem );

// Fonction de génération de la table des lignes
// @param code : pyobj_t de type code
// @return 0 si la génération de la table des lignes s'est bien passée, -1 sinon
int pyasm_generate_lnotab ( pyobj_t code, list_t list_lexem );

// Fonction d'écriture d'un objet dans un fichier binaire
// @param fp : fichier binaire
// @param obj : objet à écrire
// @return 0 si l'écriture s'est bien passée, -1 sinon
int pyobj_write ( FILE *fp, pyobj_t obj );

int pyobj_write_constant( FILE *fp, pyobj_t obj );

int pyobj_write_number( FILE *fp, pyobj_t obj);

int pyobj_write_string( FILE *fp, pyobj_t obj );

int pyobj_write_list( FILE *fp, pyobj_t list );

int pyobj_write_tuple( FILE *fp, pyobj_t tuple );

int pyobj_write_code( FILE *fp, pyobj_t code );

#ifdef __cplusplus
}
#endif

#endif /* _PYASM_H_ */
