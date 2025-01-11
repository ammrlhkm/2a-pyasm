/**
 * @file lex.h
 * @author Muhammad Ammar Lukman Hakim <muhammad-ammar.lukman-hakim@grenoble-inp.org>
 * @brief Lex.
 *
 * Lex.
 */

#ifndef _LEX_H_
#define _LEX_H_

#include <pyas/all.h>

#ifdef __cplusplus
extern "C" {
#endif

// load lexdefs file into a list of lexems
// @ lex_defs : lex_defs file name
// @ return : list of lexems lexem_t
// PRECONDITION : lex_defs is not NULL  
list_t lex_load_lexdefs ( char const* lex_defs );

// analyse matched lexems from source file
// @ source : source file name
// @ lexems : list of lexems lexem_t defined in lex_defs
// @ return : list of lexems lexem_t matched from source file
list_t lex_analyse_source ( char const* source, list_t lexdefs );

// return list of lexems matched from source file
// @ lex_defs : lex_defs file name
// @ source : source file name
list_t lex ( char *lex_defs, char *source );

#ifdef __cplusplus
}
#endif

#endif /* _LEX_H_ */
