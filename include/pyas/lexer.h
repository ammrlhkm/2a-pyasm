/**
 * @file lexer.h
 * @author Muhammad Ammar Lukman Hakim <muhammad-ammar.lukman-hakim@grenoble-inp.org>
 * @brief Lexer.
 *
 * Lexer.
 */

#ifndef _LEXER_H_
#define _LEXER_H_

#include <pyas/all.h>

#ifdef __cplusplus
extern "C" {
#endif

list_t lex ( char *lex_defs, char *source );

#ifdef __cplusplus
}
#endif

#endif /* _LEXER_H_ */
