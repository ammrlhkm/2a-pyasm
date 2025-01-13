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

static void test_lexem_peek() {}

int main (int argc, char* argv[]) {
    unit_test(argc,argv);

    test_lexem_peek();
    test_lexem_advance();
    test_next_lexem_is();
    test_print_parse_error();

    exit(EXIT_SUCCESS);
}