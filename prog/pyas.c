/**
 * @file pyas.c
 * @author Muhammad Ammar <muhammad-ammar.lukman-hakim@grenoble-inp.org>
 * @date Thu Jan 16 15:54:54 2025
 * @brief Pyas. 
 *
 * Program for pyas. 
 */

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <pyas/pyasm.h>

int main ( int argc, char *argv[] ) { 

    if ( argc < 3 ) {
        fprintf( stderr, "Usage :\n\t%s source_file.pys generated_file.pyc\n", argv[ 0 ] );
        exit( EXIT_FAILURE );
    }

    exit( EXIT_SUCCESS );
}