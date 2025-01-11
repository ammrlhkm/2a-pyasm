/**
 * @file test-regexp.c
 * @author François Cayre <cayre@uvolante.org>
 * @brief Unit tests for regexps.
 *
 * Unit tests for regexps.
 */

#include <pyas/regexp.h>
#include <unitest/unitest.h>

/*

  The purpose of this file is to get you started for testing your regexp engine.

  From a purely combinatorial perspective, designing an exhaustive set of tests
  for regexp matching is impossible because (1) a regexp implements a
  deterministic finite automaton and (2) the size of the set of C-strings is:
  $$\sum_{i=1}^{2^48} 256^i$$
  (on an amd64 machine, just like the one you are probably using right now).

  That's the main reason why we shall focus on positive tests below.

  Yet, your little regexp engine will be constructed by *incrementally* adding
  support for various operators: we tell you how to match a constant regexp (one
  that does not contain any regexp operator) and a regexp containing `.` and/or
  `*` operators -- and you will add support for regexp operators `+` and `?`,
  etc.

  Also, remember that we are only supposed to match a regexp against the *start*
  of `source`!

  Now we need some systematic way of writing our tests for the operators. We
  propose the following strategy:
  - First we ensure core positive/negative properties of an operator (e.g., `*`
    operator must have a preceding char, etc.),
  - Then we ensure its behaviour is correct whether it appears (1) at the
    beginning, (2) in the middle, and (3) at the end of a regexp.

  Then it remains to test the behaviour of the legal combinations that were not
  covered by the above. In the present situation with the sole `.` and `*`
  operators available, the only remaining, uncovered legal combination is `.*`.

  That's because `*.` should have been covered in the tests above by "continuity
  by concatenation" (between a regexp that ends in `*` and another that starts
  in `.`), but `.*` was not tested already as the operators were tested
  separately and `*` refers to its preceding character.

  This gives us a blueprint for our testing strategy:
  1. pre/post-conditions;
  2. constant regexps;
  3. regexps containing `.`;
  4. regexps containing `*`;
  5. regexps containing `.*`.


  Obviously, any extension of these tests should be *justified* along the same
  lines. Similarly, the logic of any new group of tests for any new module
  should be *justified* in some way.

*/

static void re_pre_post( void ) {
  /* No relevant post-condition was identified, except return values. */

  test_suite( "Pre-conditions" );

  char      *end;
  list_t re = re_read("\0");
  test_suite( "Interface robustness" );

  test_assert( !re_match( re, NULL, &end, list_length(re) ),

               "Matching fails when source is NULL" );

  test_assert(  re_match( re, "a", &end, list_length(re) ),

                "The NULL regexp always matches" );
  list_delete(re, chargroup_delete_cb);

  re = re_read(NULL);
  test_assert(  re_match( re, "a", &end, list_length(re) ),

                "The empty regexp always matches" );

  test_assert(  re_match( re, "a", NULL, list_length(re) ),

                "Parameter `end` is optional" );
  list_delete(re, chargroup_delete_cb);
}

static void re_constant( void ) {
  char      *end;

  test_suite( "Constant regexps" );

  list_t re = re_read("abc");
  test_assert( !re_match( re, "ab", NULL, list_length(re) ),

               "The whole regexp must not match" );
  list_delete(re, chargroup_delete_cb);

  re = re_read("a");
  test_assert(  re_match( re, "abc", &end, list_length(re) ),

                "Can match a single char" );

  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( "  And suffix is OK", "bc" );
  list_delete(re, chargroup_delete_cb);

  re = re_read("ab");
  test_assert(  re_match( re, "abc", &end, list_length(re) ),

                "Can match prefix string" );

  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( "  And suffix is OK", "c" );
  list_delete(re, chargroup_delete_cb);

  re = re_read("abc");
  test_assert(  re_match( re, "abc", &end, list_length(re) ),

                "Can match last string" );

  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( "  And suffix is empty", "" );
  list_delete(re, chargroup_delete_cb);
}

static void re_dot( void ) {
  char      *end;
  list_t re = re_read(".");

  test_suite( "`.` core properties" );

  test_assert( !re_match( re, "", NULL, list_length(re) ),

               "The empty source does *not* match `.`" );
  
  test_assert(  re_match( re, "z", NULL, list_length(re) ) && re_match( re, "abc", &end, list_length(re) ),

                "Any character matches `.`" );

  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( "  And suffix is OK", "bc" );

  list_delete(re, chargroup_delete_cb);

  test_suite( "`.` continuity" );

  re = re_read(".ip");

  test_assert(  re_match( re, "zipend", &end, list_length(re) ),

                "Can match `.` at start of regexp" );

  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( "  And suffix is OK", "end" );

  list_delete(re, chargroup_delete_cb);

  re = re_read("z.p");

  test_assert(  re_match( re, "zipend", &end, list_length(re) ),

                "Can match `.` inside regexp" );

  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( "  And suffix is OK", "end" );

  list_delete(re, chargroup_delete_cb);

  re = re_read("zi.");

  test_assert(  re_match( re, "zipend", &end, list_length(re) ),

                "Can match `.` at end of regexp" );

  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( "  And suffix is OK", "end" );

  list_delete(re, chargroup_delete_cb);

  return;
}

static void re_star( void ) {
  char      *end;
  list_t re = re_read("*");

  test_suite( "`*` core properties" );

  test_assert( !re_match( re, "aaaa", &end, list_length(re) ),

               "Cannot match `*` at start of regexp" );

  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( "  And end == source", "aaaa" );

  list_delete(re, chargroup_delete_cb);

  re = re_read("a**");

  test_assert( !re_match( re, "aaaabb", &end, list_length(re) ),

               "Cannot match `*` without preceding char" );

  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( "  And end == source", "aaaabb" );

  list_delete(re, chargroup_delete_cb);

  re = re_read("a*");

  test_assert(  re_match( re, "", NULL, list_length(re) ),

                "Can match the empty source" );

  test_assert(  re_match( re, "baaaaa", &end, list_length(re) ),

                "Can match zero character" );

  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( "  And end == source", "baaaaa" );

  test_assert(  re_match( re, "abb", &end, list_length(re) ),

                "Can match one character" );

  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( "  And suffix is OK", "bb" );

  test_assert(  re_match( re, "aaaaaaabb", &end, list_length(re) ),

                "Can match several characters" );

  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( "  And suffix is OK", "bb" );

  list_delete(re, chargroup_delete_cb);

  test_suite( "`*` continuity" );

  re = re_read("z*ip");

  test_assert(  re_match( re, "zipend", &end, list_length(re) ),

                "Can match `*` at start of regexp" );

  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( " And suffix is OK", "end" );

  list_delete(re, chargroup_delete_cb);

  re = re_read("zi*p");

  test_assert(  re_match( re, "zipend", &end, list_length(re) ),

                "Can match `*` inside regexp" );

  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( "  And suffix is OK", "end" );

  list_delete(re, chargroup_delete_cb);

  re = re_read("zip*");

  test_assert(  re_match( re, "zipend", &end, list_length(re) ),

                "Can match `*` at end of regexp" );

  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( "  And suffix is OK", "end" );

  list_delete(re, chargroup_delete_cb);

  return;
}


static void re_dot_star( void ) {
  char      *end;
  list_t re = re_read(".*");

  test_suite( "`.*` properties" );

  test_assert(  re_match( re, "", &end, list_length(re) ) && !*end,
                "`.*` matches the empty string" );

  test_assert(  re_match( re, "any string ;-)", &end, list_length(re) ) && !*end,
                "[Theorem] `.*` is the set of finite strings" );

  list_delete(re, chargroup_delete_cb);

  re = re_read("abc.*");

  test_assert(  re_match( re, "abcdef", &end, list_length(re) ) && !*end,
                "`prefix.*` can match any prefix" );

  list_delete(re, chargroup_delete_cb);

  re = re_read(".*def");

  test_assert(  re_match( re, "abcdef", &end, list_length(re) ) && !*end,
                "`.*suffix` can match any suffix" );

  list_delete(re, chargroup_delete_cb);

  re = re_read("abc.*def");

  test_assert(  re_match( re, "abcABSORBMEdefend", &end, list_length(re) ),

                "[Corollary] `.*` is absorbant" );

  test_oracle_start( stdout );
  printf( "%s" , end );
  test_oracle_check( "  And suffix is OK", "end" );

  list_delete(re, chargroup_delete_cb);

  return;
}

static void re_plus (void) {
  char     *end;

  test_suite( "`+` core properties" );

  list_t re = re_read("+");
  test_assert( !re_match( re, "aaaa", &end, list_length(re) ),

               "Cannot match `+` at start of regexp" );
  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( "  And end == source", "aaaa" );
  list_delete(re, chargroup_delete_cb);

  re = re_read("a++");
  test_assert( !re_match( re, "aaaabb", &end, list_length(re) ),

               "Cannot match `+` without preceding char" );
  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( "  And end == source", "aaaabb" );
  list_delete(re, chargroup_delete_cb);

  re = re_read("a+");
  test_assert( !re_match( re, "", NULL, list_length(re) ),

               "Cannot match the empty source" );
  test_assert( !re_match( re, "baaaaa", &end, list_length(re) ),

                "Can match zero character" );
  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( "  And end == source", "baaaaa" );
  test_assert( !re_match( re, "bb", &end, list_length(re) ),

                "Can match zero character" );
  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( "  And suffix is OK", "bb" );
  test_assert(  re_match( re, "abb", &end, list_length(re) ),

                "Can match one character" );
  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( "  And suffix is OK", "bb" );
  test_assert(  re_match( re, "aaaaaaabb", &end, list_length(re) ),

                "Can match several characters" );
  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( "  And suffix is OK", "bb" );
  list_delete(re, chargroup_delete_cb);

  test_suite( "`+` continuity" );

  re = re_read("z+ip");
  test_assert(  re_match( re, "zipend", &end, list_length(re) ),

                "Can match `+` at start of regexp" );
  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( " And suffix is OK", "end" );
  list_delete(re, chargroup_delete_cb);

  re = re_read("zi+p");
  test_assert(  re_match( re, "zipend", &end, list_length(re) ),

                "Can match `+` inside regexp" );
  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( "  And suffix is OK", "end" );
  list_delete(re, chargroup_delete_cb);

  re = re_read("zip+");
  test_assert(  re_match( re, "zipend", &end, list_length(re) ),

                "Can match `+` at end of regexp" );
  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( "  And suffix is OK", "end" );
  list_delete(re, chargroup_delete_cb);

  return;
}

static void re_question (void) {
  char     *end;

  test_suite( "`?` core properties" );

  list_t re = re_read("?");
  test_assert( !re_match( re, "aaaa", &end, list_length(re) ),

               "Cannot match `?` at start of regexp" );
  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( "  And end == source", "aaaa" );
  list_delete(re, chargroup_delete_cb);

  re = re_read("a??");
  test_assert( !re_match( re, "aaaabb", &end, list_length(re) ),

               "Cannot match `?` without preceding char" );
  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( "  And end == source", "aaaabb" );
  list_delete(re, chargroup_delete_cb);

  re = re_read("a?");
  test_assert( re_match( re, "", NULL, list_length(re) ),

               "Can match the empty source" );
  test_assert(  re_match( re, "baaaaa", &end, list_length(re) ),

                "Can match zero character" );
  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( "  And end == source", "baaaaa" );
  test_assert(  re_match( re, "abb", &end, list_length(re) ),

                "Can match one character" );
  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( "  And suffix is OK", "bb" );
  test_assert(  re_match( re, "aaaaaaabb", &end, list_length(re) ),

                "Can match one character" );
  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( "  And suffix is OK", "aaaaaabb" );
  list_delete(re, chargroup_delete_cb);

  test_suite( "`?` continuity" );

  re = re_read("z?ip");
  test_assert(  re_match( re, "zipend", &end, list_length(re) ),

                "Can match `?` at start of regexp" );
  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( " And suffix is OK", "end" );
  list_delete(re, chargroup_delete_cb);

  re = re_read("zi?p");
  test_assert(  re_match( re, "zipend", &end, list_length(re) ),

                "Can match `?` inside regexp" );
  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( "  And suffix is OK", "end" );
  list_delete(re, chargroup_delete_cb);

  re = re_read("zip?");
  test_assert(  re_match( re, "zipend", &end, list_length(re) ),

                "Can match `?` at end of regexp" );
  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( "  And suffix is OK", "end" );
  list_delete(re, chargroup_delete_cb);

  return;
}

static void re_bracket (void) {
  char     *end;

  test_suite( "`[]` core properties" );

  list_t re = re_read("]");
  test_assert( !re_match( re, "aaaa", &end, list_length(re) ),

               "Cannot match `]` without `[`" );
  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( "  And end == source", "aaaa" );
  list_delete(re, chargroup_delete_cb);

  re = re_read("a[");

  test_assert( !re_match( re, "aaaabb", &end, list_length(re) ),

               "Cannot match `[` without `]`" );
  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( "  And end == source", "aaaabb" );
  list_delete(re, chargroup_delete_cb);

  re = re_read("[a]");
  test_assert( !re_match( re, "", NULL, list_length(re) ),

               "Cannot match the empty source" );
  test_assert(  !re_match( re, "baaaaa", &end, list_length(re) ),

                "Can match zero character" );
  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( "  And end == source", "baaaaa" );
  test_assert(  re_match( re, "abb", &end, list_length(re) ),

                "Can match one character" );
  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( "  And suffix is OK", "bb" );
  test_assert(  re_match( re, "aaaaaaabb", &end, list_length(re) ),

                "Can match one character" );
  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( "  And suffix is OK", "aaaaaabb" );
  list_delete(re, chargroup_delete_cb);

  re = re_read("[a-f]");
  test_assert( re_match( re, "abcdef", &end, list_length(re) ),

               "Can match one character" );
  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( "  And end == source", "bcdef" );
  test_assert( re_match( re, "fabcde", &end, list_length(re) ),

               "Can match one character" );
  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( "  And end == source", "abcde" );
  test_assert( !re_match( re, "g", &end, list_length(re) ),

               "Can match zero character" );
  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( "  And end == source", "g" );
  list_delete(re, chargroup_delete_cb);

  test_suite( "`[]` continuity" );

  re = re_read("[a-z]ip");
  test_assert(  re_match( re, "zipend", &end, list_length(re) ),

                "Can match `[]` at start of regexp" );
  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( " And suffix is OK", "end" );
  list_delete(re, chargroup_delete_cb);

  re = re_read("z[a-z]p");
  test_assert(  re_match( re, "zipend", &end, list_length(re) ),

                "Can match `[]` inside regexp" );
  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( "  And suffix is OK", "end" );
  list_delete(re, chargroup_delete_cb);

  re = re_read("zi[a-z]");
  test_assert(  re_match( re, "zipend", &end, list_length(re) ),

                "Can match `[]` at end of regexp" );
  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( "  And suffix is OK", "end" );
  list_delete(re, chargroup_delete_cb);

  return;
}

static void re_negate (void) {
  char     *end;

  test_suite( "`^` core properties" );

  list_t re = re_read("^");
  test_assert( !re_match( re, "aaaa", &end, list_length(re) ),

               "Cannot match `^` without succeeding char" );
  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( "  And end == source", "aaaa" );
  list_delete(re, chargroup_delete_cb);

  re = re_read("a^");
  test_assert( !re_match( re, "aaaabb", &end, list_length(re) ),

               "Cannot match `^` without succeeding char" );
  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( "  And end == source", "aaaabb" );
  list_delete(re, chargroup_delete_cb);

  re = re_read("^abbbbb");

  test_assert( !re_match( re, "", NULL, list_length(re) ),

               "Can match the empty source" );
  test_assert( !re_match( re, "abbbbb", &end, list_length(re) ),

                "Can match zero character" );
  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( "  And end == source", "abbbbb" );
  test_assert( !re_match( re, "baa", &end, list_length(re) ),

                "Can match one character" );
  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( "  And suffix is OK", "aa" );
  test_assert(  re_match( re, "bbbbbbbb", &end, list_length(re) ),

                "Can match several characters" );
  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( "  And suffix is OK", "bb" );
  list_delete(re, chargroup_delete_cb);

  test_suite( "`^` continuity" );

  re = re_read("^aip");
  test_assert(  re_match( re, "zipend", &end, list_length(re) ),

                "Can match `^` at start of regexp" );
  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( " And suffix is OK", "end" );
  list_delete(re, chargroup_delete_cb);

  re = re_read("z^ap");
  test_assert(  re_match( re, "zipend", &end, list_length(re) ),

                "Can match `^` inside regexp" );
  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( "  And suffix is OK", "end" );
  list_delete(re, chargroup_delete_cb);

  re = re_read("zi^a");
  test_assert(  re_match( re, "zipend", &end, list_length(re) ),

                "Can match `[]` at end of regexp" );
  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( "  And suffix is OK", "end" );
  list_delete(re, chargroup_delete_cb);

  return;
}

static void re_basic (void) {
  char     *end;

  test_suite( "basic regexp" );

  list_t re = re_read("a+b?c*");
  test_assert( re_match( re, "aabcccccbeef", &end, list_length(re) ),

               "Can match several characters" );
  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( "  And end == source", "beef" );
  list_delete(re, chargroup_delete_cb);

  // re = re_read("0x[0-9a-fA-f]*");
  // test_assert(  re_match( re, "0x1234", &end, list_length(re) ),

  //               "Can match several characters" );
  // test_oracle_start( stdout );
  // printf( "%s", end );
  // test_oracle_check( "  And end == source", "" );
  // test_assert(  re_match( re, "0xmn", &end, list_length(re) ),

  //               "Can match several characters" );
  // test_oracle_start( stdout );
  // printf( "%s", end );
  // test_oracle_check( "  And suffix is OK", "mn" );
  // test_assert( re_match( re, "0xbeefui", &end, list_length(re) ),

  //               "Can match several characters" );
  // test_oracle_start( stdout );
  // printf( "%s", end );
  // test_oracle_check( "  And suffix is OK", "ui" );  
  // list_delete(re, chargroup_delete_cb);

  re = re_read("#^\n*");
  test_assert(  re_match( re, "# This is a comment\\nThis is not a comment\\n", &end, list_length(re) ),

                "Can match several characters" );
  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( "  And end == source", "This is not a comment\\n" );
  list_delete(re, chargroup_delete_cb);
}

static void re_complex(void) {
  char     *end;

  test_suite( "complex regexp" );

  list_t re = re_read("[\\-\\+]?[0-9]+\\.?[0-9]*");
  test_assert( re_match( re, "1234", &end, list_length(re) ),

               "Can match several characters" );
  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( "  And end == source", "" );
  test_assert( !re_match( re, "-+1234", &end, list_length(re) ),

               "Can match one character" );
  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( "  And end == source", "+1234" );  
  test_assert( re_match( re, "-1234.321", &end, list_length(re) ),

               "Can match several characters" );
  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( "  And end == source", "" );  
  list_delete(re, chargroup_delete_cb);

  re = re_read("a*^bc?^d+");
  test_assert( re_match( re, "accdefg", &end, list_length(re) ),

               "Can match several characters" );
  test_oracle_start( stdout );
  printf( "%s", end );
  test_oracle_check( "  And end == source", "defg" );
  list_delete(re, chargroup_delete_cb);
}

int main ( int argc, char *argv[] ) {

  unit_test( argc, argv );

  // re_pre_post();
  // re_constant();
  // re_dot();
  // re_star();
  // re_dot_star();
  // re_plus();
  // re_question();
  // re_bracket();
  // re_negate();
  re_basic();
  // re_complex();

  exit( EXIT_SUCCESS );
}