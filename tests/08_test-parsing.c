/**
 * @file test-parse.c
 * @author Muhammad Ammar Lukman Hakim <muhammad-ammar.lukman-hakim@grenoble-inp.org>
 * @brief Unit tests for parse.
 *
 * Unit tests for parse.
 */

#include <pyas/parse.h>
#include <unitest/unitest.h>

static void test_parse_basic() {
    test_suite("Basic parses");
}

int main (int argc, char* argv[]) {
    unit_test(argc,argv);

    test_parse_basic();

    exit(EXIT_SUCCESS);
}