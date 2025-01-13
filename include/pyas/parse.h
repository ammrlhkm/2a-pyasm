/**
 * @file parse.h
 * @author Muhammad Ammar Lukman Hakim <muhammad-ammar.lukman-hakim@grenoble-inp.org>
 * @brief Parse.
 *
 * Parse.
 */

#ifndef _PARSE_H_
#define _PARSE_H_

#include <pyas/all.h>

#ifdef __cplusplus
extern "C" {
#endif
/*
    Parsing functions for each production rule in
    Python Assembly Language formal grammar.
*/
int parse_pys (list_t *lexems);
int parse_prologue (list_t *lexems);
int parse_set_directives (list_t *lexems);
int parse_version_pyvm (list_t *lexems);
int parse_set_flags (list_t *lexems);
int parse_set_name (list_t *lexems);
int parse_set_source_size (list_t *lexems);
int parse_set_stack_size (list_t *lexems);
int parse_set_arg_count (list_t *lexems);
int parse_set_kwonly_arg_count (list_t *lexems);
int parse_set_posonly_arg_count (list_t *lexems);
int parse_interned_strings (list_t *lexems);
int parse_constants (list_t *lexems);
int parse_constants (list_t *lexems);
int parse_list (list_t *lexems);
int parse_tuple (list_t *lexems);
int parse_names (list_t *lexems);
int parse_varnames (list_t *lexems);
int parse_freevars (list_t *lexems);
int parse_cellvars (list_t *lexems);
int parse_code (list_t *lexems);
int parse_assembly_line (list_t *lexems);
int parse_label (list_t *lexems);
int parse_source_line_no (list_t *lexems);
int parse_insn (list_t *lexems);
int parse_eol (list_t *lexems);

pyobj_t parse (list_t *lexems);

#ifdef __cplusplus
}
#endif

#endif /* _PARSE_H_ */
