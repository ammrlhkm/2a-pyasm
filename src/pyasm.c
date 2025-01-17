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
#include <pyas/macros.h>
#include <time.h>

int pyasm ( pyobj_t code ) {
    if( NULL == code ) {
        return -1;
    }

    if( code->type != PYOBJ_CODE ) {
        fprintf(stderr, "pyasm: code is not a code object\n");
        return -1;
    }
    pyobj_t pyobj_lexem = code->py.codeblock->binary.content.bytecode;
    list_t list_lexem = pyobj_lexem->py.lexem;
    if( pyasm_generate_bytecode( code, list_lexem ) == -1 ) {
        return -1;
    }
    pyobj_free( pyobj_lexem );
    pyobj_lexem = code->py.codeblock->binary.trailer.lnotab;
    list_lexem = pyobj_lexem->py.lexem;   
    if( pyasm_generate_lnotab( code, list_lexem ) == -1 ) {
        return -1;
    }

    // pyobj_t pyobj_bytecode = code->py.codeblock->binary.content.bytecode;
    // pyobj_t pyobj_lnotab = code->py.codeblock->binary.trailer.lnotab;
    // printf("[%s]\tbytecode: %s\n", __func__, pyobj_bytecode->py.string.buffer);
    // printf("[%s]\tlnotab: %s\n", __func__, pyobj_lnotab->py.string.buffer);
    pyobj_free( pyobj_lexem );
    return 0;
}

int pyasm_generate_bytecode ( pyobj_t code, list_t list_lexem ) {
    lexem_t lexem;
    int octet, offset=0;

    char buffer[1024] = {0};
    while( !list_is_empty( list_lexem ) ) {
        lexem = list_first( list_lexem );
        if( lexem_type( lexem, "insn" ) ) {     // stocker l'opcode associé
            char *regexp_type = lexem_get_type( lexem );
            char *opcode = regexp_type + strlen(regexp_type) - 2;       // récupère les 2 derniers caractères
            octet = (int)strtol( opcode, NULL, 16 );
            snprintf(&buffer[offset], 4, "%02x ", octet);
            offset += 3;
        }
        if( lexem_type( lexem, "insn::1" ) ) {  // stocker le paramètre en position 2 et 3 (codé sur 16 bits little endian)
            list_lexem = list_next( list_lexem );
            lexem = list_first( list_lexem );
            char* param = lexem_get_regexp( lexem );
            octet = (int)strtol( param, NULL, 0 );
            unsigned char byte1 = (octet & 0xFF);
            unsigned char byte2 = (octet & 0xFF00) >> 8;
            snprintf(&buffer[offset], 7, "%02x %02x ", byte1, byte2);
            offset += 6;
        } 
        list_lexem = list_next( list_lexem );
    }
    sprintf(&buffer[offset], "%c", '\0');
    pyobj_t pyobj_bytecode = pyobj_new(PYOBJ_STRING);
    pyobj_bytecode->py.string.length = strlen(buffer);
    pyobj_bytecode->py.string.buffer = calloc(pyobj_bytecode->py.string.length + 1, sizeof(char));
    strcpy(pyobj_bytecode->py.string.buffer, buffer);
    code->py.codeblock->binary.content.bytecode = pyobj_bytecode;
    return 0;
}

int pyasm_generate_lnotab ( pyobj_t code, list_t list_lexem ) {
    lexem_t lexem;
    int offset, line_before, line_after, delta_line, delta_octet;    // delta_line = line after - line before
    offset = line_before = line_after = 0;

    char buffer[1024] = {0};
    while( !list_is_empty( list_lexem ) ) {
        lexem = list_first( list_lexem );
        if( lexem_type( lexem, "dir::line" ) ) {
            list_lexem = list_next( list_lexem );
            lexem = list_first( list_lexem );
            line_after = (int) strtol( lexem_get_regexp( lexem ), NULL, 0 );
            delta_line = line_after - line_before;
            sprintf(&buffer[offset], "%d ", delta_line);
            offset += 2;

            delta_octet = 0;
            lexem = list_first( list_lexem );
            while( !lexem_type( lexem, "dir::line" ) ) {
                if( lexem_type( lexem, "insn::0" ) ) {
                    delta_octet += 1;
                } else if ( lexem_type( lexem, "insn::1" ) ) {
                    delta_octet += 3;
                }

                list_lexem = list_next( list_lexem );
                if ( list_is_empty( list_lexem ) ) {
                    break;
                }
                lexem = list_first( list_lexem );
            }
            sprintf(&buffer[offset], "%d ", delta_octet);
            offset += 2;
        } else list_lexem = list_next( list_lexem );
        line_before = line_after;
    }
    sprintf(&buffer[offset], "%c", '\0');
    pyobj_t pyobj_lnotab = pyobj_new(PYOBJ_STRING);
    pyobj_lnotab->py.string.length = strlen(buffer);
    pyobj_lnotab->py.string.buffer = calloc(pyobj_lnotab->py.string.length + 1, sizeof(char));
    strcpy(pyobj_lnotab->py.string.buffer, buffer);
    code->py.codeblock->binary.trailer.lnotab = pyobj_lnotab;
    return 0;
}

int pyobj_write ( FILE *fp, pyobj_t obj ) {
    if( NULL == fp || NULL == obj ) {
        return -1;
    }
    return 0;
}

// Écriture sécurisée d'un octet
int write_byte(FILE *fp, unsigned char byte) {
    if (fwrite(&byte, sizeof(unsigned char), 1, fp) == 1 ){
        return 0;
    }
    return -1;
}


// Écriture sécurisée d'un entier 32 bits (little-endian)
int write_int32(FILE *fp, int32_t value) {
    if (fwrite(&value, sizeof(int32_t), 1, fp)==1){
        return 0;
    }
    return -1;
}

// Écriture sécurisée d'un double
int write_double(FILE *fp, double value) {
    if (fwrite(&value, sizeof(double), 1, fp)==1){
        return 0;
    }
    return -1;
}

int pyobj_write_constant( FILE *fp, pyobj_t obj ) {
    if( NULL == fp || NULL == obj ) {
        return -1;
    }
    // Écrire uniquement le type de l'objet
    return write_byte(fp, obj->type);
}

int pyobj_write_number( FILE *fp, pyobj_t obj ) {
    if( NULL == fp || NULL == obj ) {
        return -1;
    }

    return 0;
}

int pyobj_write_string( FILE *fp, pyobj_t obj ) {
    if( NULL == fp || NULL == obj ) {
        return -1;
    }
    return 0;
}

int pyobj_write_list( FILE *fp, pyobj_t list ) {
    if( NULL == fp || NULL == list ) {
        return -1;
    }
    return 0;
}

int pyobj_write_tuple( FILE *fp, pyobj_t tuple ) {
    if( NULL == fp || NULL == tuple ) {
        return -1;
    }
    return 0;
}

int pyobj_write_code( FILE *fp, pyobj_t code ) {
    if( NULL == fp || NULL == code ) {
        return -1;
    }
    return 0;
}

