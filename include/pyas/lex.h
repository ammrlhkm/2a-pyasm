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

list_t lex ( char *lex_defs, char *source );

#ifdef __cplusplus
}
#endif

#endif /* _LEX_H_ */
