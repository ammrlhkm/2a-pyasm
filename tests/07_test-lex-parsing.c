/**
 * @file test-lex-parsing.c
 * @author Stefan Papaghiuc <stefan.papaghiuc@grenoble-inp.org>
 * @brief Unit tests for the 4 functions using lexems for parsing.
 *
 * Unit tests for lexems-functions needed for parsing.
 */

#include <pyas/lexem.h>
#include <pyas/lex.h>
#include <unitest/unitest.h>

static void test_lexem_peek() {
    test_suite("Test de la fonction lexem_peek");

    list_t lexems=list_new();
    test_assert(!lexem_peek(&lexems),
                "Renvoie NULL pour une liste vide");

    lexems=list_add_first(lexem_new("blank"," ",7,0),lexems);
    test_assert(!lexem_peek(&lexems),
                "Renvoie NULL pour une liste de lexemes inutiles");

    lexems=list_add_first(lexem_new("newline"," ",6,15),lexems);
    test_oracle_start(stdout);
    lexem_print(lexem_peek(&lexems));
    test_oracle_check("Renvoie le prochain lexeme utile lorsqu'il est en tête"," [6:1:newline]  ");

    lexems=list_add_first(lexem_new("comment","# Hello World !",6,0),lexems);
    test_oracle_start(stdout);
    lexem_print(lexem_peek(&lexems));
    test_oracle_check("Renvoie le prochain lexeme utile lorsqu'il n'est pas en tête"," [6:15:newline]  ");

    lexems=list_add_first(lexem_new("newline"," ",5,11),lexems);
    lexems=list_add_first(lexem_new("symbol","LOAD_CONST",5,1),lexems);
    lexems=list_add_first(lexem_new("blank"," ",5,0),lexems);
    test_oracle_start(stdout);
    lexem_print(lexem_peek(&lexems));
    test_oracle_check("Renvoie le prochain lexeme utile lorsqu'il n'est pas en tête et qu'il y'en a plusieurs",
                        " [5:1:symbol] LOAD_CONST");
    
    list_delete(lexems,lexem_delete);
}

int main (int argc, char* argv[]) {
    unit_test(argc,argv);

    test_lexem_peek();
    /* test_lexem_advance();
    test_next_lexem_is();
    test_print_parse_error(); */

    exit(EXIT_SUCCESS);
}