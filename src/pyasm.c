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
            snprintf(&buffer[offset], 2, "%c", octet);
            offset += 1;
        }
        if( lexem_type( lexem, "insn::1" ) ) {  // stocker le paramètre en position 2 et 3 (codé sur 16 bits little endian)
            list_lexem = list_next( list_lexem );
            lexem = list_first( list_lexem );
            char* param = lexem_get_regexp( lexem );
            octet = (int)strtol( param, NULL, 0 );
            char byte1 = (octet & 0xFF);
            char byte2 = (octet & 0xFF00) >> 8;
            snprintf(&buffer[offset], 3, "%c%c", byte1, byte2);
            offset += 2;
        } 
        list_lexem = list_next( list_lexem );
    }
    sprintf(&buffer[offset], "%c", '\0');
    pyobj_t pyobj_bytecode = pyobj_new(PYOBJ_STRING);
    pyobj_bytecode->py.string.length = offset;
    pyobj_bytecode->py.string.buffer = calloc(pyobj_bytecode->py.string.length + 1, sizeof(char));
    pyobj_bytecode->py.string.buffer = (char*)memcpy(pyobj_bytecode->py.string.buffer, buffer, pyobj_bytecode->py.string.length);   
    code->py.codeblock->binary.content.bytecode = pyobj_bytecode;
    return 0;
}

int pyasm_generate_lnotab ( pyobj_t code, list_t list_lexem ) {
    lexem_t lexem;
    int offset, line_before, line_after, delta_line, delta_octet;    // delta_line = line after - line before
    offset = line_before = line_after = 0;
    list_t l_final = list_lexem; // Variable servant à suivre quand on a la derniere ligne pour ne pas l'afficher (avoir le bon lnotab)
    while(!list_is_empty(l_final) && !lexem_type(list_first(l_final),"dir::line")){
        l_final = list_next(l_final);
    }

    char buffer[1024] = {0};
    while( !list_is_empty( list_lexem ) && !list_is_empty(l_final)) {
        lexem = list_first( list_lexem );
        if( lexem_type( lexem, "dir::line" ) ) {

            l_final = list_next(l_final);
            while(!list_is_empty(l_final) && !lexem_type(list_first(l_final),"dir::line")){
                l_final = list_next(l_final);
            }

            if(!list_is_empty(l_final)){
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
            }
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

    // Sélection de la bonne fonction selon le type de l'objet
    switch(obj->type) {
        case PYOBJ_NONE:
        case PYOBJ_TRUE:
        case PYOBJ_FALSE:
        case PYOBJ_NULL:
            return pyobj_write_constant(fp,obj);
            break;
    
        case PYOBJ_INT:
        case PYOBJ_FLOAT:
        case PYOBJ_BINARY_FLOAT:
        case PYOBJ_COMPLEX:
        case PYOBJ_BINARY_COMPLEX:
            return pyobj_write_number(fp,obj);
            break;


        case PYOBJ_STRING:
        case PYOBJ_ASCII:
        case PYOBJ_UNICODE:
        case PYOBJ_INTERNED:
        case PYOBJ_SHORT_ASCII:
        case PYOBJ_SHORT_ASCII_INTERNED:
        case PYOBJ_STRINGREF:
            return pyobj_write_string(fp,obj);
            break;


        case PYOBJ_LIST:
        case PYOBJ_TUPLE:
            return pyobj_write_list_tuple(fp,obj);
            break;

        case PYOBJ_CODE:
            return pyobj_write_code(fp,obj);
            break;
        default:
            fprintf(stderr, "Erreur : Type d'objet inconnu (%c)\n", obj->type);
            return -1; // Type de nombre non prise en charge
            break;
        
    }

    return 0; // Sérialisation réussie
}

int write_byte(FILE *fp, unsigned char byte) {
    if (fwrite(&byte, sizeof(unsigned char), 1, fp) ){
        return 0;
    }
    return -1;
}

int write_int32(FILE *fp, int32_t value) {
    unsigned char bytes[4];
    bytes[0] = (value & 0xFF);
    bytes[1] = (value >> 8) & 0xFF;
    bytes[2] = (value >> 16) & 0xFF;
    bytes[3] = (value >> 24) & 0xFF;
    if ( fwrite( bytes, sizeof(unsigned char), 4, fp ) ) {
        return 0;
    }
    return -1;
}

int write_double(FILE *fp, double value) {
    if ( fwrite(&value, sizeof(double), 1, fp) ){
        return 0;
    }
    return -1;
}

int pyobj_write_constant( FILE *fp, pyobj_t obj ) {
    if( NULL == fp || NULL == obj ) {
        return -1;
    }
    return write_byte(fp, obj->type);
}

int pyobj_write_number( FILE *fp, pyobj_t obj ) {
    if( NULL == fp || NULL == obj ) {
        return -1;
    }

    switch(obj->type) {
        case PYOBJ_INT:
            return write_int32(fp,obj->py.number.integer);
            break;
        case PYOBJ_FLOAT:
        case PYOBJ_BINARY_FLOAT:
            return write_double(fp,obj->py.number.real);
            break;
        case PYOBJ_COMPLEX:
        case PYOBJ_BINARY_COMPLEX:
            if(obj->py.number.complex.imag==0){
                if(obj->py.number.complex.imag==(int)obj->py.number.complex.imag){
                    return write_int32(fp,obj->py.number.complex.imag);
                }
                return write_double(fp,obj->py.number.complex.real);
            }
           
            return write_double(fp,obj->py.number.complex.real);
            return write_double(fp,obj->py.number.complex.imag);
            break;

        default:
            return -1; // Type de nombre non prise en charge
            break;
    }

    return 0; // Sérialisation réussie
}

int pyobj_write_string( FILE *fp, pyobj_t obj ) {
    if( NULL == fp || NULL == obj ) {
        return -1;
    }
    // Écrire le type de l'objet
    if(write_byte(fp,obj->type)==-1){
        return -1; //Echec de'ecriture du type
    }
    switch(obj->type) {
        // Chaînes de caractères normales
        case PYOBJ_STRING:
        case PYOBJ_ASCII:
        case PYOBJ_UNICODE:
        case PYOBJ_INTERNED:
        // Écrire la longueur de la chaîne sur 4 octets
            int32_t length = (int32_t)obj->py.string.length;
            if ( write_int32(fp,length) ){
                return -1;
            }
            // Écrire le contenu de la chaîne
            if ( !fwrite( obj->py.string.buffer, sizeof(char), length, fp) ) {
                printf("Erreur : Impossible d'écrire la chaîne de caractères.\n");
                return -1;
            }
            break;

        // Chaînes courtes (SHORT_ASCII, SHORT_ASCII_INTERNED)
        case PYOBJ_SHORT_ASCII:
        case PYOBJ_SHORT_ASCII_INTERNED:
            // Vérifier si la longueur dépasse 255 caractères
            if(obj->py.string.length >255){
                fprintf(stderr, "Erreur : Chaîne trop longue pour un format court.\n");
                return -1;
            }

            // Écrire la longueur de la chaîne sur 1 octet
            if(write_byte(fp,(unsigned char)obj->py.string.length)==1){
                return -1;
            }
            // Écrire le contenu de la chaîne
            if (fwrite(obj->py.string.buffer,sizeof(char),obj->py.string.length,fp) != (size_t)obj->py.string.length){
                return -1;
            }
            break;

        //Référence à une chaîne internée
        case PYOBJ_STRINGREF:
        // L'indice de la chaîne internée (écrit sur 4 octets)
            if(write_int32(fp, obj->py.number.integer) == -1) {
                return -1;
            }
            break;

        default:
            fprintf(stderr, "Erreur : Type de chaîne non pris en charge (%c).\n", obj->type);
            return -1; // Type de nombre non prise en charge
        
    }
    return 0; // Sérialisation réussie
}

int pyobj_write_list_tuple( FILE *fp, pyobj_t list ) {
    if( NULL == fp || NULL == list ) {
        return -1;
    }
    if( write_byte( fp, list->type ) == -1 ) { // Écriture du type de l'objet
        return -1;
    }
    int len = list->py.list.size;
    unsigned char byte[4];
    byte[0] = (len & 0xFF);
    byte[1] = (len >> 8) & 0xFF;
    byte[2] = (len >> 16) & 0xFF;
    byte[3] = (len >> 24) & 0xFF;
    if( !fwrite(byte, sizeof(unsigned char), 4, fp) ) { // Écriture de la taille de la liste
        return -1;
    }
    if( len == 0 ) {
        return 0;
    }
    if( write_byte( fp, PYOBJ_INTERNED ) == -1 ) { // Écriture du type de l'élément
        return -1;
    }
    for( int i = 0; i < len; i++ ) {
        pyobj_t obj = list->py.list.value[i];
        if( pyobj_write( fp, obj ) == -1 ) {
            return -1;
        }
    }
    return 0;
}

int pyobj_write_code( FILE *fp, pyobj_t code ) {
    if( NULL == fp || NULL == code ) {
        return -1;
    }
    if( code->type != PYOBJ_CODE ) { // Écriture du type de l'objet
        return -1;
    }

    // en-tête du fichier binaire : version_pyvm (2o), magic (2o), timestamp (4o)
    unsigned char byte[8];
    byte[0] = (code->py.codeblock->version_pyvm & 0xFF);
    byte[1] = (code->py.codeblock->version_pyvm >> 8) & 0xFF;
    byte[2] = (code->py.codeblock->binary.header.magic & 0xFF);
    byte[3] = (code->py.codeblock->binary.header.magic >> 8) & 0xFF;
    time_t timestamp = time(NULL);
    uint32_t timestamp32 = (uint32_t)timestamp;
    byte[4] = (timestamp32 & 0xFF);
    byte[5] = (timestamp32 >> 8) & 0xFF;
    byte[6] = (timestamp32 >> 16) & 0xFF;
    byte[7] = (timestamp32 >> 24) & 0xFF;
    if( !fwrite(byte, sizeof(unsigned char), 8, fp) ) {
        return -1;
    }

    // marqueur de début de code
    if ( write_byte( fp, code->type ) == -1 ) {
        return -1;
    }

    // en-tête de l'objet Python : arg_count (4o), local_count (4o), stack_size (4o), flags (4o)   
    if ( write_int32( fp, code->py.codeblock->header.arg_count ) == -1 ) return -1;
    if ( write_int32( fp, code->py.codeblock->header.local_count ) == -1 ) return -1;
    if ( write_int32( fp, code->py.codeblock->header.stack_size ) == -1 ) return -1;
    if ( write_int32( fp, code->py.codeblock->header.flags ) == -1 ) return -1;

    // corps de l'objet Python : bytedcode (STRING), constants (TUPLE), names (TUPLE), varnames (TUPLE), freevars (TUPLE), cellvars (TUPLE)
    if ( pyobj_write_string( fp, code->py.codeblock->binary.content.bytecode ) == -1 ) return -1;
    // if ( pyobj_write_list_tuple( fp, code->py.codeblock->binary.content.consts ) == -1 ) return -1;
    // if ( pyobj_write_list_tuple( fp, code->py.codeblock->binary.content.names ) == -1 ) return -1;
    // if ( pyobj_write_list_tuple( fp, code->py.codeblock->binary.content.varnames ) == -1 ) return -1;
    // if ( pyobj_write_list_tuple( fp, code->py.codeblock->binary.content.freevars ) == -1 ) return -1;
    // if ( pyobj_write_list_tuple( fp, code->py.codeblock->binary.content.cellvars ) == -1 ) return -1;

    // // fin de l'objet de code Python : filename (STRING), name (STRING), firstlineno (4o), lnotab (STRING)
    // if ( pyobj_write_string( fp, code->py.codeblock->binary.trailer.filename ) == -1 ) return -1;
    // if ( pyobj_write_string( fp, code->py.codeblock->binary.trailer.name ) == -1 ) return -1;
    // if ( write_int32( fp, code->py.codeblock->binary.trailer.firstlineno ) == -1 ) return -1;
    // if ( pyobj_write_string( fp, code->py.codeblock->binary.trailer.lnotab ) == -1 ) return -1;
    
    return 0;
}

