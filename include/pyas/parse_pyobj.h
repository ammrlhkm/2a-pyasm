/**
 * @file parse_pyobj.h
 * @author Muhammad Ammar Lukman Hakim <muhammad-ammar.lukman-hakim@grenoble-inp.org>
 * @brief Parse Pyobj.
 *
 * Parse Pyobj.
 */

#ifndef _PARSE_PYOBJ_H_
#define _PARSE_PYOBJ_H_

#include <pyas/all.h>

#ifdef __cplusplus
extern "C" {
#endif
/*
    Parsing functions for each production rule in
    Python Assembly Language formal grammar.
*/

// ⟨pys⟩ : := ⟨eol⟩* ⟨prologue⟩ ⟨code⟩
// @return pyobj_t de type codeblock
pyobj_t parse_pyobj_pys (list_t *lexems);

// ⟨prologue⟩ : := ⟨set-directives⟩ ⟨interned-strings⟩ ⟨constants⟩ [⟨names⟩] [⟨varnames⟩] [⟨freevars⟩] [⟨cellvars⟩]
// @return int
int parse_pyobj_prologue (list_t *lexems, pyobj_t *pyobj);

// ⟨set-directives⟩ : := ⟨set-version-pyvm⟩ ⟨set-flags⟩ ⟨set-filename⟩ ⟨set-name⟩ [⟨set-source-size⟩] ⟨set-stack-size⟩ [⟨set-arg-count⟩] [set-kwonly-arg-count] [set-posonly-arg-count]
// @return int
int parse_pyobj_set_directives (list_t *lexems, pyobj_t *pyobj);

// ⟨set-version-pyvm⟩ : := {‘dir::set’} {‘blank’} {‘version_pyvm’} {‘blank’} {‘integer::dec’} ⟨eol⟩
// @return int
int parse_pyobj_set_version_pyvm (list_t *lexems, pyobj_t *pyobj);

// ⟨set-flags⟩ : := {‘dir::set’} {‘blank’} {‘flags’} {‘blank’} {‘integer::hex’} ⟨eol⟩
// @return int
int parse_pyobj_set_flags (list_t *lexems, pyobj_t *pyobj);

// ⟨set-filename⟩ : := {‘dir::set’} {‘blank’} {‘filename’} {‘blank’} {‘string’} ⟨eol⟩
// @return int
int parse_pyobj_set_filename (list_t *lexems, pyobj_t *pyobj);

// ⟨set-name⟩ : := {‘dir::set’} {‘blank’} {‘name’} {‘blank’} {‘string’} ⟨eol⟩
// @return int
int parse_pyobj_set_name (list_t *lexems, pyobj_t *pyobj);

// ⟨set-source-size⟩ : := {‘dir::set’} {‘blank’} {‘source_size’} {‘blank’} {‘integer::dec’} ⟨eol⟩
// int parse_pyobj_set_source_size (list_t *lexems);          // Directive specific to Python 3.x

// ⟨set-stack-size⟩ : := {‘dir::set’} {‘blank’} {‘stack_size’} {‘blank’} {‘integer::dec’} ⟨eol⟩
// @return int
int parse_pyobj_set_stack_size (list_t *lexems, pyobj_t *pyobj);

// ⟨set-arg-count⟩ : := {‘dir::set’} {‘blank’} {‘arg_count’} {‘blank’} {‘integer::dec’} ⟨eol⟩
// @return int
int parse_pyobj_set_arg_count (list_t *lexems, pyobj_t *pyobj);

// ⟨set-kwonly-arg-count⟩ : := {‘dir::set’} {‘blank’} {‘kwonly_arg_count’} {‘blank’} {‘integer::dec’} ⟨eol⟩
// int parse_pyobj_set_kwonly_arg_count (list_t *lexems);     // Directive specific to Python 3.x

// ⟨set-posonly-arg-count⟩ : := {‘dir::set’} {‘blank’} {‘posonly_arg_count’} {‘blank’} {‘integer::dec’} ⟨eol⟩
// int parse_pyobj_set_posonly_arg_count (list_t *lexems);    // Directive specific to Python 3.x

// ⟨interned-strings⟩ : := {‘dir::interned’} ⟨eol⟩ ( {‘string’} ⟨eol⟩ )*
// @return int
int parse_pyobj_interned_strings (list_t *lexems, pyobj_t *pyobj);

// ⟨constants⟩ : := {‘dir::consts’} ⟨eol⟩ ( ⟨constant⟩ ⟨eol⟩ )*
// @return int
int parse_pyobj_constants (list_t *lexems, pyobj_t *pyobj);

// ⟨constant⟩ : := {‘integer’} | {‘float’} | {‘string’} | {‘pycst’} | ⟨list⟩ | ⟨tuple⟩
// @return pyobj_t de l'un de ses non-termminaux
pyobj_t parse_pyobj_constant (list_t *lexems);

// ⟨list⟩ : := {‘brack::left’} ({’blank’} ⟨constant⟩)* [{’blank’}] {‘brack::right’}
// @return pyobj_t de type PYOBJ_LIST
pyobj_t parse_pyobj_list (list_t *lexems);

// ⟨tuple⟩ : := {‘paren::left’} ({’blank’} ⟨constant⟩)* [{’blank’}] {‘paren::right’}
// @return pyobj_t de type PYOBJ_LIST
pyobj_t parse_pyobj_tuple (list_t *lexems);

// ⟨names⟩ : := {‘dir::names’} ⟨eol⟩ ( {‘string’} ⟨eol⟩ )*
// @return int
int parse_pyobj_names (list_t *lexems, pyobj_t *pyobj);

// ⟨varnames⟩ : := {‘dir::varnames’} ⟨eol⟩ ( {‘string’} ⟨eol⟩ )*
// @return int
int parse_pyobj_varnames (list_t *lexems, pyobj_t *pyobj);

// ⟨freevars⟩ : := {‘dir::freevars’} ⟨eol⟩ ( {‘string’} ⟨eol⟩ )*
// @return int
int parse_pyobj_freevars (list_t *lexems, pyobj_t *pyobj);

// ⟨cellvars⟩ : := {‘dir::cellvars’} ⟨eol⟩ ( {‘string’} ⟨eol⟩ )*
// @return int
int parse_pyobj_cellvars (list_t *lexems, pyobj_t *pyobj);

// ⟨code⟩ : := {‘dir::text’} ⟨eol⟩ ( ⟨assembly-line⟩ ⟨eol⟩ )*
// @return int
int parse_pyobj_code (list_t *lexems, pyobj_t *pyobj);

// ⟨assembly-line⟩ : := ⟨insn⟩ | ⟨source-lineno⟩ | ⟨label⟩
// @return int
int parse_pyobj_assembly_line (list_t *lexems, queue_t *list_lexem);

// ⟨label⟩ : := {‘symbol’} {‘blank’} {‘colon’}
// @return int
int parse_pyobj_label (list_t *lexems, queue_t *list_lexem);

// ⟨source-lineno⟩ : := {‘dir::line’} {‘blank’} {‘integer::dec’}
// @return int
int parse_pyobj_source_line_no (list_t *lexems, queue_t *list_lexem);

// ⟨insn⟩ : := {‘insn::0’} | {‘insn::1’} ( {‘integer::dec’} | {‘symbol’} )
// @return int
int parse_pyobj_insn (list_t *lexemsm, queue_t *list_lexem);

// ⟨eol⟩ : := ([{‘blank’}] [{‘comment’}] {‘newline’} [{’blank’}])+
// @return int
int parse_pyobj_eol (list_t *lexems, queue_t *list_lexem);

pyobj_t parse (list_t *lexems);

// Sous-fonction lié à celle d'affichage d'un pyobj
// spécialement dédiée au pyobj de type "code"
void print_code(py_codeblock* code);

// Fonction d'affichage d'un pyobjet passé en paramètres
// Assertion: file_pys != NULL
void print_pys_file (pyobj_t file_pys);

#ifdef __cplusplus
}
#endif

#endif /* _PARSE_PYOBJ_H_ */
