/**
 * @file test-regexp-read.c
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

// EXAMPLES :


void test_re_read_basic( ) {
  test_suite( "Basic tests for function re_read" );
  
  list_t regexp = re_read("a");
  test_assert(regexp != NULL, "Valid regexp 'a' should not return NULL");
  test_assert(list_length(regexp) == 1, "Regexp 'a' should return a list of 1 element");
  test_oracle_start(stdout);
  re_print(regexp);
  test_oracle_check("Printing 'a'", "One in \"a\", one time.");
  list_delete(regexp,chargroup_delete_cb);

  regexp = re_read("a*b");
  test_assert(regexp != NULL, "Valid regexp 'a*b' should not return NULL");
  test_assert(list_length(regexp) == 2, "Regexp 'a*b' should return a list of 2 elements");
  test_oracle_start(stdout);
  re_print(regexp);
  test_oracle_check("Printing 'a*b'", "One in \"a\", zero or more times.\nOne in \"b\", one time.");
  list_delete(regexp,chargroup_delete_cb);
  
  regexp = re_read("a*b.c");
  test_assert(regexp != NULL, "Valid regexp 'a*b.c' should not return NULL");
  test_assert(list_length(regexp) == 4, "Regexp 'a*b.c' should return a list of 4 elements");
  test_oracle_start(stdout);
  re_print(regexp);
  test_oracle_check("Printing 'a*b.c'", "One in \"a\", zero or more times.\nOne in \"b\", one time.\nOne in \"€€€€€€€€€\\t\\n€€€€€€€€€€€€€€€€€€€€€ !\"#$%%&'()*+,-./0123456789:;<=>?@ABCDEFGHIJKLMNOPQRSTUVWXYZ[\\]^_`abcdefghijklmnopqrstuvwxyz{|}~€\", one time.\nOne in \"c\", one time.");
  list_delete(regexp,chargroup_delete_cb);

  regexp = re_read("a*b.c*def");
  test_assert(regexp != NULL, "Valid regexp 'a*b.c' should not return NULL");
  test_assert(list_length(regexp) == 7, "Regexp 'a*b.c*def' should return a list of 7 elements");
  test_oracle_start(stdout);
  re_print(regexp);
  test_oracle_check("Printing 'a*b.c*def'", "One in \"a\", zero or more times.\nOne in \"b\", one time.\nOne in \"€€€€€€€€€\\t\\n€€€€€€€€€€€€€€€€€€€€€ !\"#$%%&'()*+,-./0123456789:;<=>?@ABCDEFGHIJKLMNOPQRSTUVWXYZ[\\]^_`abcdefghijklmnopqrstuvwxyz{|}~€\", one time.\nOne in \"c\", zero or more times.\nOne in \"d\", one time.\nOne in \"e\", one time.\nOne in \"f\", one time.");
  list_delete(regexp,chargroup_delete_cb);

  regexp = re_read("a*b\\.c\\*def");
  test_assert(regexp != NULL, "Valid regexp 'a*b\\.c\\*def' should not return NULL");
  test_assert(list_length(regexp) == 8, "Regexp 'a*b\\.c\\*def' should return a list of 8 elements");
  test_oracle_start(stdout);
  re_print(regexp);
  test_oracle_check("Printing 'a*b\\.c\\*def'","One in \"a\", zero or more times.\nOne in \"b\", one time.\nOne in \".\", one time.\nOne in \"c\", one time.\nOne in \"*\", one time.\nOne in \"d\", one time.\nOne in \"e\", one time.\nOne in \"f\", one time.");
  list_delete(regexp,chargroup_delete_cb);
}

void test_re_read_single_chargroup() {
    test_suite("Tests for function re_read when having a single chargroup");

    list_t regexp = re_read("b*");
    test_assert(regexp != NULL, "Regexp 'b*' should not return NULL");
    test_assert(list_length(regexp) == 1, "Regexp 'b*' should return a list of 1 element");
    test_oracle_start(stdout);
    re_print(regexp);
    test_oracle_check("Printing 'b*'", "One in \"b\", zero or more times.");
    list_delete(regexp,chargroup_delete_cb);

    regexp = re_read("\\n");
   test_assert(regexp != NULL, "Regexp '\\n' should not return NULL");
    test_assert(list_length(regexp) == 1, "Regexp '\\n' should return a list of 1 element");
    test_oracle_start(stdout);
    re_print(regexp);
    test_oracle_check("Printing '\\n'", "One in \"\\n\", one time.");
    list_delete(regexp,chargroup_delete_cb);

    regexp = re_read("b.");
    test_assert(regexp != NULL, "Regexp 'b.' should not return NULL");
    test_assert(list_length(regexp) == 2, "Regexp 'b.' should return a list of 2 elements");
    test_oracle_start(stdout);
    re_print(regexp);
    test_oracle_check("Printing 'b.'", "One in \"b\", one time.\nOne in \"€€€€€€€€€\\t\\n€€€€€€€€€€€€€€€€€€€€€ !\"#$%%&'()*+,-./0123456789:;<=>?@ABCDEFGHIJKLMNOPQRSTUVWXYZ[\\]^_`abcdefghijklmnopqrstuvwxyz{|}~€\", one time.");
    list_delete(regexp,chargroup_delete_cb);

    regexp = re_read("ab.");
    test_assert(regexp != NULL, "Regexp 'ab.' should not return NULL");
    test_assert(list_length(regexp) == 3, "Regexp 'ab.' should return a list of 3 elements");
    test_oracle_start(stdout);
    re_print(regexp);
    test_oracle_check("Printing 'ab.'", "One in \"a\", one time.\nOne in \"b\", one time.\nOne in \"€€€€€€€€€\\t\\n€€€€€€€€€€€€€€€€€€€€€ !\"#$%%&'()*+,-./0123456789:;<=>?@ABCDEFGHIJKLMNOPQRSTUVWXYZ[\\]^_`abcdefghijklmnopqrstuvwxyz{|}~€\", one time.");
    list_delete(regexp,chargroup_delete_cb);

    regexp = re_read("ab*");
    test_assert(regexp != NULL, "Regexp 'ab*' should not return NULL");
    test_assert(list_length(regexp) == 2, "Regexp 'ab*' should return a list of 2 elements");
    test_oracle_start(stdout);
    re_print(regexp);
    test_oracle_check("Printing 'ab*'", "One in \"a\", one time.\nOne in \"b\", zero or more times.");
    list_delete(regexp,chargroup_delete_cb);
}

void test_re_read_all_operators_postfix() {
  test_suite( "Tests for function re_read with operators +, *, ?" );
  
   list_t regexp = re_read("b?");
    test_assert(regexp != NULL, "Regexp 'b?' should not return NULL");
    test_assert(list_length(regexp) == 1, "Regexp 'b?' should return a list of 1 element");
    test_oracle_start(stdout);
    re_print(regexp);
    test_oracle_check("Printing 'b?'", "One in \"b\", zero or one time.");
    list_delete(regexp,chargroup_delete_cb);

    regexp = re_read("b.?");
    test_assert(regexp != NULL, "Regexp 'b.?' should not return NULL");
    test_assert(list_length(regexp) == 2, "Regexp 'b.?' should return a list of 2 elements");
    test_oracle_start(stdout);
    re_print(regexp);
    test_oracle_check("Printing 'b.?'", "One in \"b\", one time.\nOne in \"€€€€€€€€€\\t\\n€€€€€€€€€€€€€€€€€€€€€ !\"#$%%&'()*+,-./0123456789:;<=>?@ABCDEFGHIJKLMNOPQRSTUVWXYZ[\\]^_`abcdefghijklmnopqrstuvwxyz{|}~€\", zero or one time.");
    list_delete(regexp,chargroup_delete_cb);

    regexp = re_read("a+b.");
    test_assert(regexp != NULL, "Regexp 'a+b.' should not return NULL");
    test_assert(list_length(regexp) == 3, "Regexp 'a+b.' should return a list of 3 elements");
    test_oracle_start(stdout);
    re_print(regexp);
    test_oracle_check("Printing 'a+b.'", "One in \"a\", one or more times.\nOne in \"b\", one time.\nOne in \"€€€€€€€€€\\t\\n€€€€€€€€€€€€€€€€€€€€€ !\"#$%%&'()*+,-./0123456789:;<=>?@ABCDEFGHIJKLMNOPQRSTUVWXYZ[\\]^_`abcdefghijklmnopqrstuvwxyz{|}~€\", one time.");
    list_delete(regexp,chargroup_delete_cb);

    regexp = re_read("a+b*c?");
    test_assert(regexp != NULL, "Regexp 'a+b*c?' should not return NULL");
    test_assert(list_length(regexp) == 3, "Regexp 'a+b*c?' should return a list of 3 elements");
    test_oracle_start(stdout);
    re_print(regexp);
    test_oracle_check("Printing 'a+b*c?", "One in \"a\", one or more times.\nOne in \"b\", zero or more times.\nOne in \"c\", zero or one time.");
    list_delete(regexp,chargroup_delete_cb);
}

void test_re_read_with_brackets() {
  test_suite( "Tests for function re_read with brackets [ and ]" );
  
    list_t regexp = re_read("[a]");
    test_assert(regexp != NULL, "Regexp '[a]' should not return NULL");
    test_assert(list_length(regexp) == 1, "Regexp '[a]' should return a list of 1 element");
    test_oracle_start(stdout);
    re_print(regexp);
    test_oracle_check("Printing '[a]'", "One in \"a\", one time.");
    list_delete(regexp,chargroup_delete_cb);

    regexp = re_read("[abc]");
    test_assert(regexp != NULL, "Regexp '[abc]' should not return NULL");
    test_assert(list_length(regexp) == 1, "Regexp '[abc]' should return a list of 1 element");
    test_oracle_start(stdout);
    re_print(regexp);
    test_oracle_check("Printing '[abc]'", "One in \"abc\", one time.");
    list_delete(regexp,chargroup_delete_cb);

    regexp = re_read("[abc]+");
    test_assert(regexp != NULL, "Regexp '[abc]+' should not return NULL");
    test_assert(list_length(regexp) == 1, "Regexp '[abc]+' should return a list of 1 element");
    test_oracle_start(stdout);
    re_print(regexp);
    test_oracle_check("Printing '[abc]+'", "One in \"abc\", one or more times.");
    list_delete(regexp,chargroup_delete_cb);

    regexp = re_read("[a-f]");
    test_assert(regexp != NULL, "Regexp '[a-f]' should not return NULL");
    test_assert(list_length(regexp) == 1, "Regexp '[a-f]' should return a list of 1 element");
    test_oracle_start(stdout);
    re_print(regexp);
    test_oracle_check("Printing '[a-f]'", "One in \"abcdef\", one time.");
    list_delete(regexp,chargroup_delete_cb);

    regexp = re_read("[0-9]+");
    test_assert(regexp != NULL, "Regexp '[0-9]' should not return NULL");
    test_assert(list_length(regexp) == 1, "Regexp '[0-9]' should return a list of 1 element");
    test_oracle_start(stdout);
    re_print(regexp);
    test_oracle_check("Printing '[0-9]'", "One in \"0123456789\", one or more times.");
    list_delete(regexp,chargroup_delete_cb);

    regexp = re_read("[0-9a-fA-F]");
    test_assert(regexp != NULL, "Regexp '[0-9a-fA-F]' should not return NULL");
    test_assert(list_length(regexp) == 1, "Regexp '[0-9a-fA-F]' should return a list of 1 element");
    test_oracle_start(stdout);
    re_print(regexp);
    test_oracle_check("Printing '[0-9a-fA-F]'", "One in \"0123456789ABCDEFabcdef\", one time.");
    list_delete(regexp,chargroup_delete_cb);

    regexp = re_read("[0-9a-fA-F]ab");
    test_assert(regexp != NULL, "Regexp '[0-9a-fA-F]ab' should not return NULL");
    test_assert(list_length(regexp) == 3, "Regexp '[0-9a-fA-F]ab' should return a list of 3 element");
    test_oracle_start(stdout);
    re_print(regexp);
    test_oracle_check("Printing '[0-9a-fA-F]ab'", "One in \"0123456789ABCDEFabcdef\", one time.\nOne in \"a\", one time.\nOne in \"b\", one time.");
    list_delete(regexp,chargroup_delete_cb);

    regexp = re_read("[0-9a-fA-F].ab");
    test_assert(regexp != NULL, "Regexp '[0-9a-fA-F].ab' should not return NULL");
    test_assert(list_length(regexp) == 4, "Regexp '[0-9a-fA-F].ab' should return a list of 4 element");
    test_oracle_start(stdout);
    re_print(regexp);
    test_oracle_check("Printing '[0-9a-fA-F].ab'", "One in \"0123456789ABCDEFabcdef\", one time.\nOne in \"€€€€€€€€€\\t\\n€€€€€€€€€€€€€€€€€€€€€ !\"#$%%&'()*+,-./0123456789:;<=>?@ABCDEFGHIJKLMNOPQRSTUVWXYZ[\\]^_`abcdefghijklmnopqrstuvwxyz{|}~€\", one time.\nOne in \"a\", one time.\nOne in \"b\", one time.");
    list_delete(regexp,chargroup_delete_cb);
}

void test_re_read_with_chapeau () {
  test_suite( "Tests for function re_read with chapeau ^" );

    list_t regexp = re_read("^a");
    test_assert(regexp != NULL, "Regexp '^a' should not return NULL");
    test_assert(list_length(regexp) == 1, "Regexp '^a' should return a list of 1 element");
    test_oracle_start(stdout);
    re_print(regexp);
    test_oracle_check("Printing '^a'", "One not in \"a\", one time.");
    list_delete(regexp,chargroup_delete_cb);

    regexp = re_read("^[a-g]");
    test_assert(regexp != NULL, "Regexp '^[a-g]' should not return NULL");
    test_assert(list_length(regexp) == 1, "Regexp '^[a-g]' should return a list of 1 element");
    test_oracle_start(stdout);
    re_print(regexp);
    test_oracle_check("Printing '^[a-g]'", "One not in \"abcdefg\", one time.");
    list_delete(regexp,chargroup_delete_cb);

    regexp = re_read("[G-J]+^b*");
    test_assert(regexp != NULL, "Regexp '[G-J]+^b*' should not return NULL");
    test_assert(list_length(regexp) == 2, "Regexp '[G-J]+^b*' should return a list of 2 elements");
    test_oracle_start(stdout);
    re_print(regexp);
    test_oracle_check("Printing '[G-J]+^b*'", "One in \"GHIJ\", one or more times.\nOne not in \"b\", zero or more times.");
    list_delete(regexp,chargroup_delete_cb);

    regexp = re_read("^[a-d1-5].+^b?");
    test_assert(regexp != NULL, "Regexp '^[a-d1-5].+^b?' should not return NULL");
    test_assert(list_length(regexp) == 3, "Regexp '^[a-d1-5].+^b?' should return a list of 3 elements");
    test_oracle_start(stdout);
    re_print(regexp);
    test_oracle_check("Printing '^[a-d1-5].+^b?'", "One not in \"12345abcd\", one time.\nOne in \"€€€€€€€€€\\t\\n€€€€€€€€€€€€€€€€€€€€€ !\"#$%%&'()*+,-./0123456789:;<=>?@ABCDEFGHIJKLMNOPQRSTUVWXYZ[\\]^_`abcdefghijklmnopqrstuvwxyz{|}~€\", one or more times.\nOne not in \"b\", zero or one time.");
    list_delete(regexp,chargroup_delete_cb);
}

void test_re_read_complex_cases () {
  test_suite( "Tests for function re_read with particular cases" );

    list_t regexp = re_read("[a\\-z]\\+");
    test_assert(regexp != NULL, "Regexp '[a\\-z]\\+' should not return NULL");
    test_assert(list_length(regexp) == 2, "Regexp '[a\\-z]\\+' should return a list of 2 elements");
    test_oracle_start(stdout);
    re_print(regexp);
    test_oracle_check("Printing '[a\\-z]\\+'", "One in \"-az\", one time.\nOne in \"+\", one time.");
    list_delete(regexp,chargroup_delete_cb);

    regexp = re_read("[a-z0-9\\-\\n]");
    test_assert(regexp != NULL, "Regexp '[a-z0-9\\-\\n]' should not return NULL");
    test_assert(list_length(regexp) == 1, "Regexp '[a-z0-9\\-\\n]' should return a list of 1 elements");
    test_oracle_start(stdout);
    re_print(regexp);
    test_oracle_check("Printing '[a-z0-9\\-\\n]'", "One in \"\\n-0123456789abcdefghijklmnopqrstuvwxyz\", one time.");
    list_delete(regexp,chargroup_delete_cb);

    regexp = re_read("[\\+\\-]?[0-9]+");
    test_assert(regexp != NULL, "Regexp '[\\+\\-]?[0-9]+' should not return NULL");
    test_assert(list_length(regexp) == 2, "^Regexp '[\\+\\-]?[0-9]+' should return a list of 2 elements");
    test_oracle_start(stdout);
    re_print(regexp);
    test_oracle_check("Printing '[\\+\\-]?[0-9]+", "One in \"+-\", zero or one time.\nOne in \"0123456789\", one or more times.");
    list_delete(regexp,chargroup_delete_cb); 

    regexp = re_read("^[a-f\\-q-w\\+]+q^t*[x]?");
    test_assert(regexp != NULL, "Regexp '^[a-f\\-q-w\\+]+q^t*[x]?' should not return NULL");
    test_assert(list_length(regexp) == 4, "^Regexp '[a-f\\-q-w\\+]+q^t*[x]?' should return a list of 4 elements");
    test_oracle_start(stdout);
    re_print(regexp);
    test_oracle_check("Printing '^[a-f\\-q-w\\+]+q^t*[x]?'", "One not in \"+-abcdefqrstuvw\", one or more times.\nOne in \"q\", one time.\nOne not in \"t\", zero or more times.\nOne in \"x\", zero or one time.");
    list_delete(regexp,chargroup_delete_cb); 
}

void test_re_read_invalid() {
    test_suite("Tests for invalid regular expressions");

    list_t regexp = re_read("*");
    test_assert(regexp == NULL, "Invalid regexp '*' should return NULL");
    list_delete(regexp,chargroup_delete_cb);

    regexp = re_read("*a");
    test_assert(regexp == NULL, "Invalid regexp '*a' should return NULL");
    list_delete(regexp,chargroup_delete_cb);

    regexp = re_read("+a");
    test_assert(regexp == NULL, "Invalid regexp '+a' should return NULL");
    list_delete(regexp,chargroup_delete_cb);

    regexp = re_read("b**");
    test_assert(regexp == NULL, "Invalid regexp 'b**' should return NULL");
    list_delete(regexp,chargroup_delete_cb);

    regexp = re_read("b?+");
    test_assert(regexp == NULL, "Invalid regexp 'b?+' should return NULL");
    list_delete(regexp,chargroup_delete_cb);

    regexp = re_read("[abc");
    test_assert(regexp == NULL, "Invalid regexp '[abc' should return NULL");
    list_delete(regexp,chargroup_delete_cb);

    regexp = re_read("abc]");
    test_assert(regexp == NULL, "Invalid regexp 'abc]' should return NULL");
    list_delete(regexp,chargroup_delete_cb);

    regexp = re_read("a[");
    test_assert(regexp == NULL, "Invalid regexp 'a[' should return NULL");
    list_delete(regexp,chargroup_delete_cb);

    regexp = re_read("a[bc*");
    test_assert(regexp == NULL, "Invalid regexp 'a[bc*' should return NULL");
    list_delete(regexp,chargroup_delete_cb);

    regexp = re_read("STORE-FAST");
    test_assert(regexp == NULL, "Invalid regexp 'STORE-FAST' should return NULL");
    list_delete(regexp,chargroup_delete_cb);

    regexp = re_read("^");
    test_assert(regexp == NULL, "Invalid regexp '^' should return NULL");
    list_delete(regexp,chargroup_delete_cb);

    regexp = re_read("^+");
    test_assert(regexp == NULL, "Invalid regexp '^+' should return NULL");
    list_delete(regexp,chargroup_delete_cb);

    regexp = re_read("^o^");
    test_assert(regexp == NULL, "Invalid regexp '^o^' should return NULL");
    list_delete(regexp,chargroup_delete_cb); 

    regexp = re_read("\\z");
    test_assert(regexp == NULL, "Invalid regexp '\\z' should return NULL");
    list_delete(regexp,chargroup_delete_cb); 

    regexp = re_read("[a-z+]");
    test_assert(regexp == NULL, "Invalid regexp '[a-z+]' should return NULL");
    list_delete(regexp,chargroup_delete_cb); 
}

int main ( int argc, char *argv[] ) {

  unit_test( argc, argv );

  test_re_read_basic();
  test_re_read_single_chargroup();
  test_re_read_all_operators_postfix();
  test_re_read_with_brackets();
  test_re_read_with_chapeau();
  test_re_read_complex_cases();
  test_re_read_invalid();


  exit( EXIT_SUCCESS );
}
