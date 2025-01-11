/**
 * @file test-list.c
 * @author François Cayre <francois.cayre@grenoble-inp.fr>
 * @brief Driver for list of lexems.
 *
 * Tests unitaires pour les "listes de lexems"
 */

#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#include <pyas/all.h>
#include <unitest/unitest.h>

// examples
// test_assert( 4 != sum( array, 2 ),
//              "Negative test that passes" );
//
// test_abort( sum( NULL, 3 ),
//             "Can check for abort()'s (pre-/post-conditions)" );
//
// /* Sometimes, you want to check something that you print: */
// test_oracle_start( stdout );
// use_sum( array, 4 );
// test_oracle_check( "An inline oracle that passes", "The sum is: 10\n" );


void chargroup_core( ) {
  test_suite( "Core tests for module chargroup" );

  chargroup_t cg = NULL;

  test_abort( chargroup_print(NULL), "Printing a NULL chargroup aborts");

  cg = chargroup_new();
  test_assert( NULL != cg, "A new hargrpoup is not null");
  test_assert( ! chargroup_has_char(cg, 'a') , "A new chargrpoup has no char");
  test_assert( ! chargroup_has_char(cg, '#') , "A new chargrpoup has no char");

  chargroup_add_char(cg, 'b');
  test_assert( ! chargroup_has_char(cg, 'a') , "adding a char is OK");
  test_assert( chargroup_has_char(cg, 'b') , "adding a char is OK");

  test_oracle_start( stdout );
  chargroup_print(cg);
  test_oracle_check( "Printing a chargroup with one char is OK", "One in \"b\", one time." );




  chargroup_add_char(cg, 'a');
  chargroup_add_char(cg, '*');
  chargroup_add_char(cg, '1');
  chargroup_add_char(cg, '\\'); // le caractère anti-slash
  chargroup_add_char(cg, '.');
  chargroup_add_char(cg, '\n');
  chargroup_add_char(cg, '%');
  chargroup_add_char(cg, '"');
  chargroup_add_char(cg, '+');
  chargroup_add_char(cg, 'i');
  chargroup_add_char(cg, '?');
  chargroup_add_char(cg, 'c');  // Decommenter pour + et ?

 chargroup_set_operator_star(cg);

  test_assert( chargroup_has_char(cg, 'a'), "can set a char in a chargroup #3");
  test_assert( chargroup_has_char(cg, '1'), "can set a char in a chargroup #4");
  test_assert( chargroup_has_char(cg, '*'), "can set a char in a chargroup #5");
  test_assert( chargroup_has_char(cg, '.'), "can set a char in a chargroup #6");
  test_assert( chargroup_has_char(cg, '\\'), "can set a char in a chargroup #7");
  test_assert( ! chargroup_has_char(cg, '0') , "can set a char in a chargroup #8");
  test_assert( chargroup_has_char(cg, '%') , "can set a char in a chargroup #9");
  test_assert( chargroup_has_char(cg, '"') , "can set a char in a chargroup #10");
  test_assert( chargroup_has_char(cg, '+'), "can set a char in a chargroup #11");
  test_assert( chargroup_has_char(cg, 'i'), "can set a char in a chargroup #12");
  test_assert( chargroup_has_char(cg, '?'), "can set a char in a chargroup #13");
  test_assert( chargroup_has_char(cg, 'c'), "can set a char in a chargroup #14");
  test_assert( chargroup_has_operator_star(cg) , "can setup * operator");

 chargroup_set_operator_plus(cg);

  test_assert( chargroup_has_operator_plus(cg) , "can setup + operator");

 chargroup_set_operator_question(cg);

  test_assert( chargroup_has_operator_question(cg) , "can setup ? operator");  // Decommenter pour + et ?


  test_oracle_start( stdout );
  chargroup_print(cg);
  test_oracle_check( "Can print a chargoup with multiple chars", "One in \"\\n\"%%*+.1?\\abci\", zero or one time." );

  chargroup_add_all_chars(cg);

  test_oracle_start( stdout );
  chargroup_print(cg);
  test_oracle_check( "Can print a chargoup with all chars - op ?", "One in \"€€€€€€€€€\\t\\n€€€€€€€€€€€€€€€€€€€€€ !\"#$%%&'()*+,-./0123456789:;<=>?@ABCDEFGHIJKLMNOPQRSTUVWXYZ[\\]^_`abcdefghijklmnopqrstuvwxyz{|}~€\", zero or one time." ); // Decommenter pour + et ?

  test_oracle_start( stdout );
  chargroup_set_operator_star(cg);
  chargroup_print(cg);
  test_oracle_check( "Can print a chargoup with all chars - op *", "One in \"€€€€€€€€€\\t\\n€€€€€€€€€€€€€€€€€€€€€ !\"#$%%&'()*+,-./0123456789:;<=>?@ABCDEFGHIJKLMNOPQRSTUVWXYZ[\\]^_`abcdefghijklmnopqrstuvwxyz{|}~€\", zero or more times." );

  test_oracle_start( stdout );
  chargroup_set_operator_plus(cg);
  chargroup_print(cg);
  test_oracle_check( "Can print a chargoup with all chars - op +", "One in \"€€€€€€€€€\\t\\n€€€€€€€€€€€€€€€€€€€€€ !\"#$%%&'()*+,-./0123456789:;<=>?@ABCDEFGHIJKLMNOPQRSTUVWXYZ[\\]^_`abcdefghijklmnopqrstuvwxyz{|}~€\", one or more times." );
  chargroup_delete(cg);
}


void chargroup_combination_tests() {
    test_suite("Combination tests for chargroup with operators and []");

    chargroup_t cg = NULL;

    // Test 1 : [a-z]* (lettres minuscules)
    cg = chargroup_new();
    test_assert(NULL != cg, "New chargroup should not be NULL");

    for (char c = 'a'; c <= 'z'; c++) {
        chargroup_add_char(cg, c);
    }
    chargroup_set_operator_star(cg);

    test_assert(chargroup_has_char(cg, 'a'), "[a-z]* should contain 'a'");
    test_assert(chargroup_has_char(cg, 'z'), "[a-z]* should contain 'z'");
    test_assert(!chargroup_has_char(cg, 'A'), "[a-z]* should NOT contain 'A'");
    test_assert(chargroup_has_operator_star(cg), "[a-z]* should have operator '*'");

    test_oracle_start(stdout);
    chargroup_print(cg);
    test_oracle_check("Print [a-z]*", "One in \"abcdefghijklmnopqrstuvwxyz\", zero or more times.");

    chargroup_delete(cg);

    // Test 2 : [A-Z]+ (lettres majuscules avec +)
    cg = chargroup_new();
    test_assert(NULL != cg, "New chargroup should not be NULL");

    for (char c = 'A'; c <= 'Z'; c++) {
        chargroup_add_char(cg, c);
    }
    chargroup_set_operator_plus(cg);

    test_assert(chargroup_has_char(cg, 'A'), "[A-Z]+ should contain 'A'");
    test_assert(chargroup_has_char(cg, 'Z'), "[A-Z]+ should contain 'Z'");
    test_assert(!chargroup_has_char(cg, 'a'), "[A-Z]+ should NOT contain 'a'");
    test_assert(chargroup_has_operator_plus(cg), "[A-Z]+ should have operator '+'");

    test_oracle_start(stdout);
    chargroup_print(cg);
    test_oracle_check("Print [A-Z]+", "One in \"ABCDEFGHIJKLMNOPQRSTUVWXYZ\", one or more times.");

    chargroup_delete(cg);

    // Test 3 : [0-9]? (chiffres avec ?)
    cg = chargroup_new();
    test_assert(NULL != cg, "New chargroup should not be NULL");

    for (char c = '0'; c <= '9'; c++) {
        chargroup_add_char(cg, c);
    }
    chargroup_set_operator_question(cg);

    test_assert(chargroup_has_char(cg, '0'), "[0-9]? should contain '0'");
    test_assert(chargroup_has_char(cg, '9'), "[0-9]? should contain '9'");
    test_assert(!chargroup_has_char(cg, 'a'), "[0-9]? should NOT contain 'a'");
    test_assert(chargroup_has_operator_question(cg), "[0-9]? should have operator '?'");

    test_oracle_start(stdout);
    chargroup_print(cg);
    test_oracle_check("Print [0-9]?", "One in \"0123456789\", zero or one time.");

    chargroup_delete(cg);

    // Test 4 : [a-zA-Z0-9]* (combinaison lettres et chiffres)
    cg = chargroup_new();
    test_assert(NULL != cg, "New chargroup should not be NULL");

    for (char c = 'a'; c <= 'z'; c++) {
        chargroup_add_char(cg, c);
    }
    for (char c = 'A'; c <= 'Z'; c++) {
        chargroup_add_char(cg, c);
    }
    for (char c = '0'; c <= '9'; c++) {
        chargroup_add_char(cg, c);
    }
    chargroup_set_operator_star(cg);

    test_assert(chargroup_has_char(cg, 'a'), "[a-zA-Z0-9]* should contain 'a'");
    test_assert(chargroup_has_char(cg, 'Z'), "[a-zA-Z0-9]* should contain 'Z'");
    test_assert(chargroup_has_char(cg, '5'), "[a-zA-Z0-9]* should contain '5'");
    test_assert(!chargroup_has_char(cg, '!'), "[a-zA-Z0-9]* should NOT contain '!'");
    test_assert(chargroup_has_operator_star(cg), "[a-zA-Z0-9]* should have operator '*'");

    test_oracle_start(stdout);
    chargroup_print(cg);
    test_oracle_check("Print [a-zA-Z0-9]*", "One in \"0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz\", zero or more times.");

    chargroup_delete(cg);
}  // Decommenter pour []

void chargroup_negation_tests() {
    test_suite(" Tests for chargroup with operators and préfix ^");

    chargroup_t cg = NULL;

    // Test 1 : ^b* 
    cg = chargroup_new();
    test_assert(NULL != cg, "New chargroup should not be NULL");

    chargroup_set_operator_chapeau(cg);
    chargroup_add_char(cg,'b');
    chargroup_negate_char(cg);
    chargroup_set_operator_star(cg);

    test_assert(chargroup_has_operator_chapeau(cg), " ^b* should have operator '^'");
    test_assert(!chargroup_has_char(cg, 'b'), " ^b* should not contain 'b'");
    test_assert(chargroup_has_operator_star(cg), " ^b* should have operator '*'");

    test_oracle_start(stdout);
    chargroup_print(cg);
    test_oracle_check("Print ^b* ", "One not in \"b\", zero or more times.");

    chargroup_delete(cg);

    // Test 2 : ^[a-f]+ 
    cg = chargroup_new();
    test_assert(NULL != cg, "New chargroup should not be NULL");

    chargroup_set_operator_chapeau(cg);
    for (char c = 'a'; c <= 'f'; c++) {
        chargroup_add_char(cg, c);
    }
    chargroup_negate_char(cg);
    chargroup_set_operator_plus(cg);

    test_assert(chargroup_has_operator_chapeau(cg), " ^[a-f]+ should have operator '^'");
    test_assert(!chargroup_has_char(cg, 'a'), " ^[a-f]+ should not contain 'a'");
    test_assert(!chargroup_has_char(cg, 'f'), " ^[a-f]+ should not contain 'f'");
    test_assert(chargroup_has_operator_plus(cg), " ^[a-f]+ should have operator '+'");

    test_oracle_start(stdout);
    chargroup_print(cg);
    test_oracle_check("Print ^[a-f]+ ", "One not in \"abcdef\", one or more times.");

    chargroup_delete(cg);

} // Decommenter pour ^

// Envoi des données vers un fichier texte
/*void file_txt(void){
    // Test 1 *
    char* filename = "../test-data/howto/test1*.txt";
    FILE* file = fopen("filename","w");
    if (!file){
        perror("Erreur lors de l'ouverture du ficher pour écriture");
        exit(EXIT_FAILURE);
    }
    // Redirige le stdout vers le fichier
    if (dup2(stdout,1)){
        perror("Erreur lors de la redirection de la sortie");
        fclose(file);
        exit(EXIT_FAILURE);
    }
    fclose(file);
}*/

int main ( int argc, char *argv[] ) {

  unit_test( argc, argv );


  chargroup_core( );
  chargroup_combination_tests();  // Decommenter pour []
  chargroup_negation_tests(); //Decommenter pour ^

  //file_txt();
}