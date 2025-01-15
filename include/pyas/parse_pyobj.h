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
// @return pyobj_t de type codeblock
pyobj_t parse_pyobj_prologue (list_t *lexems);

// ⟨set-directives⟩ : := ⟨set-version-pyvm⟩ ⟨set-flags⟩ ⟨set-filename⟩ ⟨set-name⟩ [⟨set-source-size⟩] ⟨set-stack-size⟩ [⟨set-arg-count⟩] [set-kwonly-arg-count] [set-posonly-arg-count]
// @return pyobj_t de type codeblock
pyobj_t parse_pyobj_set_directives (list_t *lexems);

// ⟨set-version-pyvm⟩ : := {‘dir::set’} {‘blank’} {‘version_pyvm’} {‘blank’} {‘integer::dec’} ⟨eol⟩
// @return pyobj_t de type PYOBJ_INT
pyobj_t parse_pyobj_set_version_pyvm (list_t *lexems);

// ⟨set-flags⟩ : := {‘dir::set’} {‘blank’} {‘flags’} {‘blank’} {‘integer::hex’} ⟨eol⟩
// @return pyobj_t de type PYOBJ_INT64
pyobj_t parse_pyobj_set_flags (list_t *lexems);

// ⟨set-filename⟩ : := {‘dir::set’} {‘blank’} {‘filename’} {‘blank’} {‘string’} ⟨eol⟩
// @return pyobj_t de type PYOBJ_STRING
pyobj_t parse_pyobj_set_filename (list_t *lexems);

// ⟨set-name⟩ : := {‘dir::set’} {‘blank’} {‘name’} {‘blank’} {‘string’} ⟨eol⟩
// @return pyobj_t de type PYOBJ_STRING
pyobj_t parse_pyobj_set_name (list_t *lexems);

// ⟨set-source-size⟩ : := {‘dir::set’} {‘blank’} {‘source_size’} {‘blank’} {‘integer::dec’} ⟨eol⟩
// int parse_pyobj_set_source_size (list_t *lexems);          // Directive specific to Python 3.x

// ⟨set-stack-size⟩ : := {‘dir::set’} {‘blank’} {‘stack_size’} {‘blank’} {‘integer::dec’} ⟨eol⟩
// @return pyobj_t de type PYOBJ_INT
pyobj_t parse_pyobj_set_stack_size (list_t *lexems);

// ⟨set-arg-count⟩ : := {‘dir::set’} {‘blank’} {‘arg_count’} {‘blank’} {‘integer::dec’} ⟨eol⟩
// @return pyobj_t de type PYOBJ_INT
pyobj_t parse_pyobj_set_arg_count (list_t *lexems);

// ⟨set-kwonly-arg-count⟩ : := {‘dir::set’} {‘blank’} {‘kwonly_arg_count’} {‘blank’} {‘integer::dec’} ⟨eol⟩
// int parse_pyobj_set_kwonly_arg_count (list_t *lexems);     // Directive specific to Python 3.x

// ⟨set-posonly-arg-count⟩ : := {‘dir::set’} {‘blank’} {‘posonly_arg_count’} {‘blank’} {‘integer::dec’} ⟨eol⟩
// int parse_pyobj_set_posonly_arg_count (list_t *lexems);    // Directive specific to Python 3.x

// ⟨interned-strings⟩ : := {‘dir::interned’} ⟨eol⟩ ( {‘string’} ⟨eol⟩ )*
// @return pyobj_t de type PYOBJ_LIST
pyobj_t parse_pyobj_interned_strings (list_t *lexems);

// ⟨constants⟩ : := {‘dir::consts’} ⟨eol⟩ ( ⟨constant⟩ ⟨eol⟩ )*
// @return pyobj_t de type PYOBJ_LIST
pyobj_t parse_pyobj_constants (list_t *lexems);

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
// @return pyobj_t de type PYOBJ_LIST
pyobj_t parse_pyobj_names (list_t *lexems);

// ⟨varnames⟩ : := {‘dir::varnames’} ⟨eol⟩ ( {‘string’} ⟨eol⟩ )*
// @return pyobj_t de type PYOBJ_LIST
pyobj_t parse_pyobj_varnames (list_t *lexems);

// ⟨freevars⟩ : := {‘dir::freevars’} ⟨eol⟩ ( {‘string’} ⟨eol⟩ )*
// @return pyobj_t de type PYOBJ_LIST
pyobj_t parse_pyobj_freevars (list_t *lexems);

// ⟨cellvars⟩ : := {‘dir::cellvars’} ⟨eol⟩ ( {‘string’} ⟨eol⟩ )*
// @return pyobj_t de type PYOBJ_LIST
pyobj_t parse_pyobj_cellvars (list_t *lexems);

// ⟨code⟩ : := {‘dir::text’} ⟨eol⟩ ( ⟨assembly-line⟩ ⟨eol⟩ )*
// @return pyobj_t de type PYOBJ_LIST
pyobj_t parse_pyobj_code (list_t *lexems);

// ⟨assembly-line⟩ : := ⟨insn⟩ | ⟨source-lineno⟩ | ⟨label⟩
// @return pyobj_t de ses non-terminaux
pyobj_t parse_pyobj_assembly_line (list_t *lexems);

// ⟨label⟩ : := {‘symbol’} {‘blank’} {‘colon’}
// @return pyobj_t de type PYOBJ_STRING
pyobj_t parse_pyobj_label (list_t *lexems);

// ⟨source-lineno⟩ : := {‘dir::line’} {‘blank’} {‘integer::dec’}
// @return pyobj_t de type OBJ_INT
pyobj_t parse_pyobj_source_line_no (list_t *lexems);

// ⟨insn⟩ : := {‘insn::0’} | {‘insn::1’} ( {‘integer::dec’} | {‘symbol’} )
// @return pyobj_t de type PYOBJ_INT ou PYOBJ_STRING
pyobj_t parse_pyobj_insn (list_t *lexems);

// ⟨eol⟩ : := ([{‘blank’}] [{‘comment’}] {‘newline’} [{’blank’}])+
// @return pyobj_t de type PYOBJ_STRING
pyobj_t parse_pyobj_eol (list_t *lexems);

pyobj_t parse_pyobj (list_t *lexems);

#ifdef __cplusplus
}
#endif

#endif /* _PARSE_PYOBJ_H_ */
