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
  chargroup_add_char(cg, '.');

 chargroup_set_operator_star(cg);

  test_assert( chargroup_has_char(cg, 'a'), "can set a char in a chargroup #3");
  test_assert( chargroup_has_char(cg, '1'), "can set a char in a chargroup #4");
  test_assert( chargroup_has_char(cg, '*'), "can set a char in a chargroup #5");
  test_assert( chargroup_has_char(cg, '.'), "can set a char in a chargroup #6");
  test_assert( chargroup_has_char(cg, '\\'), "can set a char in a chargroup #7");
  test_assert( ! chargroup_has_char(cg, '0') , "can set a char in a chargroup #8");
  test_assert( chargroup_has_char(cg, '%') , "can set a char in a chargroup #8");
  test_assert( chargroup_has_char(cg, '"') , "can set a char in a chargroup #8");
  test_assert( chargroup_has_operator_star(cg) , "can setup * operator");
  test_assert( chargroup_has_operator_plus(cg) , "can setup + operator");
  test_assert( chargroup_has_operator_question(cg) , "can setup ? operator");


  test_oracle_start( stdout );
  chargroup_print(cg);
  test_oracle_check( "Can print a chargoup with multiple chars", "One in .?i+\"\\n\"%%*.1\\ab\", zero or more times." );

  chargroup_add_all_chars(cg);

  test_oracle_start( stdout );
  chargroup_print(cg);
  test_oracle_check( "Can print a chargoup with all chars - op *", "One in \"€€€€€€€€€\\t\\n€€€€€€€€€€€€€€€€€€€€€ !\"#$%%&'()*+,-./0123456789:;<=>?@ABCDEFGHIJKLMNOPQRSTUVWXYZ[\\]^_`abcdefghijklmnopqrstuvwxyz{|}~€\", zero or more times." );
  test_oracle_check( "Can print a chargoup with all chars - op +", "One in \"€€€€€€€€€\\t\\n€€€€€€€€€€€€€€€€€€€€€ !\"#$%%&'()*+,-./0123456789:;<=>?@ABCDEFGHIJKLMNOPQRSTUVWXYZ[\\]^_`abcdefghijklmnopqrstuvwxyz{|}~€\", at least one time." );
  test_oracle_check( "Can print a chargoup with all chars - op ?", "One in \"€€€€€€€€€\\t\\n€€€€€€€€€€€€€€€€€€€€€ !\"#$%%&'()*+,-./0123456789:;<=>?@ABCDEFGHIJKLMNOPQRSTUVWXYZ[\\]^_`abcdefghijklmnopqrstuvwxyz{|}~€\", zero ore one time." );
}


int main ( int argc, char *argv[] ) {

  unit_test( argc, argv );


  chargroup_core( );
}