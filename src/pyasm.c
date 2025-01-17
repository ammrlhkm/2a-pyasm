/**
 * @file pyasm.c
 * @author Muhammad Ammar <muhammad-ammar.lukman-hakim@grenoble-inp.fr> et Kakou Serges_williams  <serges-williams.kakou@grenoble-inp.fr> 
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

    pyobj_t pyobj_bytecode = code->py.codeblock->binary.content.bytecode;
    pyobj_t pyobj_lnotab = code->py.codeblock->binary.trailer.lnotab;
    printf("[%s]\tbytecode:", __func__);
    for( int i = 0; i < pyobj_bytecode->py.list.size; i++ ) {
        printf(" %6X", pyobj_bytecode->py.list.value[i]->py.number.integer);
    }
    printf("\n");
    printf("[%s]\tlnotab:", __func__);
    for( int i = 0; i < pyobj_lnotab->py.list.size; i++ ) {
        if ( i == pyobj_lnotab->py.list.size - 1 ) 
        printf(" %d", pyobj_lnotab->py.list.value[i]->py.number.integer);
        else printf(" %d,", pyobj_lnotab->py.list.value[i]->py.number.integer);
    }
    printf("\n");
    pyobj_free( pyobj_lexem );
    return 0;
}

int pyasm_generate_bytecode ( pyobj_t code, list_t list_lexem ) {
    pyobj_t pyobj_bytecode = pyobj_new(PYOBJ_LIST);
    lexem_t lexem;
    int octet, bytecode;

    while( !list_is_empty( list_lexem ) ) {
        bytecode = 0;
        lexem = list_first( list_lexem );
        if( lexem_type( lexem, "insn" ) ) {     // stocker l'opcode associé
            char *regexp_type = lexem_get_type( lexem );
            char *opcode = regexp_type + strlen(regexp_type) - 2;       // récupère les 2 derniers caractères
            octet = (int)strtol( opcode, NULL, 16 );
            bytecode = (bytecode << 8) | octet;                         // décalage de 8 bits vers la gauche
        }
        if( lexem_type( lexem, "insn::1" ) ) {  // stocker le paramètre en position 2 et 3 (codé sur 16 bits little endian)
            list_lexem = list_next( list_lexem );
            lexem = list_first( list_lexem );
            char* param = lexem_get_regexp( lexem );
            octet = (int)strtol( param, NULL, 0 );
            bytecode = (bytecode << 16) | ((octet & 0xFF) << 8 ) | ((octet & 0xFF00) >> 8);
        }
        if( bytecode != 0 ) {                   // si bytecode est différent de 0 == si on a trouvé un opcode
            pyobj_t pyobj_byte = pyobj_new(PYOBJ_INT);
            pyobj_byte->py.number.integer = bytecode;
            pyobj_bytecode = pyobj_list_add( pyobj_bytecode, pyobj_byte );    
        }    
        list_lexem = list_next( list_lexem );
    }
    code->py.codeblock->binary.content.bytecode = pyobj_bytecode;
    return 0;
}

int pyasm_generate_lnotab ( pyobj_t code, list_t list_lexem ) {
    pyobj_t pyobj_lnotab = pyobj_new(PYOBJ_LIST);
    lexem_t lexem;
    int line_before, line_after, delta_line, delta_octet;    // delta_line = line after - line before
    line_before = line_after = 0;

    while( !list_is_empty( list_lexem ) ) {
        lexem = list_first( list_lexem );
        if( lexem_type( lexem, "dir::line" ) ) {
            list_lexem = list_next( list_lexem );
            lexem = list_first( list_lexem );
            line_after = (int) strtol( lexem_get_regexp( lexem ), NULL, 0 );
            delta_line = line_after - line_before;
            printf("[%s]\tline_before: %d, line_after: %d, delta_line: %d\n", __func__, line_before, line_after, delta_line);
            pyobj_t pyobj_line = pyobj_new(PYOBJ_INT);
            pyobj_line->py.number.integer = delta_line;
            pyobj_lnotab = pyobj_list_add( pyobj_lnotab, pyobj_line );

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
            printf("[%s]\tdelta_octet: %d\n", __func__, delta_octet);
            pyobj_t pyobj_octet = pyobj_new(PYOBJ_INT);
            pyobj_octet->py.number.integer = delta_octet;
            pyobj_lnotab = pyobj_list_add( pyobj_lnotab, pyobj_octet );
        } else list_lexem = list_next( list_lexem );
        line_before = line_after;
    }
    code->py.codeblock->binary.trailer.lnotab = pyobj_lnotab;
    return 0;
}

int pyobj_write ( FILE *fp, pyobj_t obj ) {
    if( NULL == fp || NULL == obj ) {
        return -1;
    }
    return 0;
}

int write_byte(FILE *fp, unsigned char byte) {
    if (fwrite(&byte, sizeof(unsigned char), 1, fp) == 1 ){
        return 0;
    }
    return -1;
}

// Écriture sécurisée d'un entier 32 bits (little-endian)
int write_int32(FILE *fp, int32_t value) {
    unsigned char bytes[4];
    bytes[0] = (value & 0xFF);
    bytes[1] = (value >> 8) & 0xFF;
    bytes[2] = (value >> 16) & 0xFF;
    bytes[3] = (value >> 24) & 0xFF;
    if ( fwrite( bytes, sizeof(unsigned char), 4, fp ) == 1 ) {
        return 0;
    }
    return -1;
}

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
    return write_byte(fp, obj->type);
}

int pyobj_write_number( FILE *fp, pyobj_t obj ) {
    if( NULL == fp || NULL == obj ) {
        return -1;
    }

    switch(obj->type) {
        case PYOBJ_INT:
            return write_int32(fp,obj->py.number.integer);
        case PYOBJ_FLOAT:
        case PYOBJ_BINARY_FLOAT:
            return write_double(fp,obj->py.number.real);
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

        default:
            return -1; // Type de nombre non prise en charge
        
    }

    return 0; // Sérialisation réussie
}

int pyobj_write_string( FILE *fp, pyobj_t obj ) {
    if( NULL == fp || NULL == obj ) {
        return -1;
    }
    // Écrire le type de l'objet
    if(write_byte(fp,obj->type)==1){
        return -1; //Echec de'ecriture du type
    }
    switch(obj->type) {
        // Chaînes de caractères normales
        case PYOBJ_STRING:
        case PYOBJ_ASCII:
        case PYOBJ_UNICODE:
        case PTOBJ_INTERNED:
        // Écrire la longueur de la chaîne sur 4 octets
            if (write_byte(fp,obj->py.string.length)==1){
                return -1;
            }
            // Écrire le contenu de la chaîne
            if (fwrite(obj->py.string.buffer,sizeof(char),obj->py.string.length,fp) != (size_t)obj->py.string.length){
                return -1;
            }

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
        //Référence à une chaîne internée

        case PYOBJ_STRINGREF:
        // L'indice de la chaîne internée (écrit sur 4 octets)
            if(write_int32(fp, obj->py.number.integer) == -1) {
                    return -1;
                }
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
    if( fwrite(byte, sizeof(unsigned char), 4, fp) == 0 ) { // Écriture de la taille de la liste
        return -1;
    }
    if( len == 0 ) {
        return 0;
    }
    if( write_byte( fp, PTOBJ_INTERNED ) == -1 ) { // Écriture du type de l'élément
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
    if( fwrite(byte, sizeof(unsigned char), 8, fp) == 0 ) {
        return -1;
    }

    // marqueur de début de code
    if ( write_byte( fp, code->type ) == -1 ) {
        return -1;
    }

    // en-tête du fichier binaire : arg_count (4o), local_count (4o), stack_size (4o), flags (4o)
    if ( write_int32( fp, code->py.codeblock->header.arg_count ) == -1 ) {
        return -1;
    }
    if ( write_int32( fp, code->py.codeblock->header.local_count ) == -1 ) {
        return -1;
    }
    if ( write_int32( fp, code->py.codeblock->header.stack_size ) == -1 ) {
        return -1;
    }
    if ( write_int32( fp, code->py.codeblock->header.flags ) == -1 ) {
        return -1;
    }


    return 0;
}

