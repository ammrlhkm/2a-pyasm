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

int pyasm ( pyobj_t code );

int pyobj_write ( FILE *fp, pyobj_t obj );

#ifdef __cplusplus
}
#endif

#endif /* _PYASM_H_ */
