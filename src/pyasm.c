/**
 * @file pyasm.c
 * @author Muhammad Ammar <muhammad-ammar.lukman-hakim@grenoble-inp.fr>
 * @brief Pyasm.
 *
 * Pyasm.
 */

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <assert.h>

#include <pyas/pyasm.h>

int pyasm ( pyobj_t code ) {
    if( NULL == code ) {
        return -1;
    }
    return 0;
}

int pyobj_write ( FILE *fp, pyobj_t obj ) {
    if( NULL == fp || NULL == obj ) {
        return -1;
    }
    return 0;
}
