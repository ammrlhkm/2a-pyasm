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
    test_oracle_check("Renvoie le prochain lexeme utile lorsqu'il est en tête","[6:15:newline]  ");

    lexems=list_add_first(lexem_new("comment","# Hello World !",6,0),lexems);
    test_oracle_start(stdout);
    lexem_print(lexem_peek(&lexems));
    test_oracle_check("Renvoie le prochain lexeme utile lorsqu'il n'est pas en tête","[6:15:newline]  ");

    lexems=list_add_first(lexem_new("newline"," ",5,11),lexems);
    lexems=list_add_first(lexem_new("symbol","LOAD_CONST",5,1),lexems);
    lexems=list_add_first(lexem_new("blank"," ",5,0),lexems);
    test_oracle_start(stdout);
    lexem_print(lexem_peek(&lexems));
    test_oracle_check("Renvoie le prochain lexeme utile lorsqu'il n'est pas en tête et qu'il y'en a plusieurs",
                        "[5:1:symbol] LOAD_CONST");
    
    list_delete(lexems,lexem_delete);
}

static void test_lexem_advance() {
    test_suite("Test de la fonction lexem_advance");

    list_t lexems=list_new();
    test_assert(!lexem_advance(&lexems),"Une liste vide ne renvoie pas de lexeme");

    lexem_t l1=lexem_new("blank"," ",7,0);
    lexems=list_add_first(l1,lexems);
    test_assert(!lexem_advance(&lexems),
                "Renvoie NULL pour une liste de lexemes inutiles");

    lexem_t l2=lexem_new("newline"," ",6,15);
    lexems=list_add_first(l2,lexems);
    lexem_t t1=lexem_advance(&lexems);
    test_oracle_start(stdout);
    lexem_print(t1);
    test_oracle_check("Renvoie le prochain lexeme utile lorsqu'il est en tête", "[6:15:newline]  ");
    test_assert(list_length(lexems)==0,"Le lexeme inutile est supprimé de la liste");
    lexem_delete(t1);

    lexem_t l3=lexem_new("newline"," ",6,15);
    lexem_t l4=lexem_new("comment","# Hello World !",6,0);
    lexems=list_add_first(l3,lexems);
    lexems=list_add_first(l4,lexems);
    lexem_t t2=lexem_advance(&lexems);
    test_oracle_start(stdout);
    lexem_print(t2);
    test_oracle_check("Renvoie le prochain lexeme utile lorsqu'il n'est pas en tête","[6:15:newline]  ");
    test_assert(list_length(lexems)==0,"Le lexeme utile et les inutiles d'avant sont extraits de la liste");
    lexem_delete(t2);

    lexem_t l5=lexem_new("newline"," ",6,15);
    lexem_t l6=lexem_new("comment","# Hello World !",6,0);
    lexem_t l7=lexem_new("newline"," ",5,11);
    lexem_t l8=lexem_new("blank"," ",5,10);
    lexem_t l9=lexem_new("symbol","LOAD_CONST",5,0);
    lexems=list_add_first(l5,lexems);
    lexems=list_add_first(l6,lexems);
    lexems=list_add_first(l7,lexems);
    lexems=list_add_first(l8,lexems);
    lexems=list_add_first(l9,lexems);
    lexem_t t3=lexem_advance(&lexems);
    test_oracle_start(stdout);
    lexem_print(t3);
    test_oracle_check("Renvoie le prochain lexeme utile lorsqu'il y'en a plusieurs",
                        "[5:0:symbol] LOAD_CONST");
    test_assert(list_length(lexems)==4,"Uniquement le premier lexeme utile est extrait");
    lexem_delete(t3);
    lexem_t t4=lexem_advance(&lexems);
    test_oracle_start(stdout);
    lexem_print(t4);
    test_oracle_check("Renvoie le prochain lexeme utile lorsqu'il y'en a plusieurs",
                        "[5:11:newline]  ");
    test_assert(list_length(lexems)==2,"Le premier lexeme utile  et les inutiles d'avant sont extraits");
    lexem_delete(t4);

    list_delete(lexems,lexem_delete);
}

static void test_next_lexem_is() {
    test_suite("Test de la fonction next_lexem_is");

    list_t lexems=list_new();
    test_assert(next_lexem_is(&lexems,"comment")==0,
                "Renvoie 'faux' pour une liste vide");

    lexems=list_add_first(lexem_new("blank"," ",7,0),lexems);
    test_assert(next_lexem_is(&lexems,NULL)==0,
                "Renvoie 'faux' en absence de type en argument");
    test_assert(next_lexem_is(&lexems,"blank")==0,
                "Renvoie 'faux' si le type du premier lexeme est inutile");

    lexems=list_add_first(lexem_new("newline"," ",6,15),lexems);
    test_assert(next_lexem_is(&lexems,"newline")!=0,
                "Renvoie 'vrai' si le type du premier lexeme utile est pareil (premier en liste globale)");
    test_assert(next_lexem_is(&lexems,"integer::dec")==0,
                "Renvoie 'faux' si le type du premier lexeme utile n'est pas pareil (premier en liste globale)");

    lexems=list_add_first(lexem_new("number::float","3.14",6,11),lexems);
    lexems=list_add_first(lexem_new("blank"," ",6,10),lexems);
    lexems=list_add_first(lexem_new("string","\"abba\"",6,6),lexems);
    lexems=list_add_first(lexem_new("blank"," ",6,5),lexems);
    lexems=list_add_first(lexem_new("number::uint","2025",6,1),lexems);
    lexems=list_add_first(lexem_new("blank"," ",6,0),lexems);    
    test_assert(next_lexem_is(&lexems,"number::uint")!=0,
                "Renvoie 'vrai' si le type est celui du premier lexeme utile (pas premier dans la liste globale)");
    test_assert(next_lexem_is(&lexems,"string")==0,
                "Renvoie 'faux' si le type du premier lexeme utile n'est pas pareil (pas premier en liste globale)");
    
    list_delete(lexems,lexem_delete); 
}

static void test_print_parse_error() {
    test_suite("Test de la focntion print_parse_error");

    list_t lexems=list_new();

    lexems=list_add_first(lexem_new("comment","# I am a comment.",5,1),lexems);
    lexems=list_add_first(lexem_new("blank"," ",5,0),lexems);
    test_oracle_start(stderr);
    print_parse_error("Erreur",&lexems);
    test_oracle_check("L'affichage du message d'erreur est correct (absence lexemes utiles)",
                    "Erreur : Aucun lexème trouvé. \n");
    test_oracle_start(stderr);
    print_parse_error("Catastrophe",&lexems);
    test_oracle_check("L'affichage de la variation du message d'erreur est correct",
                    "Catastrophe : Aucun lexème trouvé. \n");             

    lexems=list_add_first(lexem_new("integer::hex","0xff",2,6),lexems);
    lexems=list_add_first(lexem_new("blank"," ",2,5),lexems);
    lexems=list_add_first(lexem_new("dir::line",".line",2,0),lexems); 
    test_oracle_start(stderr);
    print_parse_error("Erreur: la directive line attend un uint",&lexems);
    test_oracle_check("L'affichage du message d'erreur est correct (erreur de syntaxe)",
                    "Erreur: la directive line attend un uint à la ligne 2 et à la colonne 0. \n");

    list_delete(lexems,lexem_delete); 
}

int main (int argc, char* argv[]) {
    unit_test(argc,argv);

    test_lexem_peek();
    test_lexem_advance();
    test_next_lexem_is();
    test_print_parse_error();

    exit(EXIT_SUCCESS);
}