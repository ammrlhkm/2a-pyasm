/**
 * @file chargroup.c
 * @author NC
 * @brief manipulation des gropupes de caractères
 */

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include <ctype.h>

#include <pyas/chargroup.h>

chargroup_t chargroup_new() {
  chargroup_t cg = NULL;
  cg = calloc(1, sizeof(*cg));
  if( NULL == cg) {
    fprintf(stderr, "[%s] : error while allocating memory for chargroup_t\n", __FUNCTION__);
    exit(1);
  }
  return cg;
}

void chargroup_delete(chargroup_t cg) {
  assert( NULL != cg );
  free(cg);
}

void chargroup_print(chargroup_t cg) {
  assert( NULL != cg );
  if (chargroup_has_operator_chapeau(cg)) {
    printf("One not in \"");
    chargroup_negate_char(cg);
  } else {
    printf("One in \"");
  }

  for(int i = 0 ; i < 128 ; i++) {
    if( cg->set[i] ) {
      if( isgraph( i ) ) {
        printf("%c", i);
      } else if(i == '\n') {
        printf("\\n");
      } else if(i == '\t') {
        printf("\\t");
      } else if(i == ' ') {
        printf(" ");
      } else {
        printf("€");
      }
    }
  }
  printf("\", ");
  if( cg->op_post == NONE ) {
    printf("one time.\n");
  } else if( cg->op_post == STAR ) {
    printf("zero or more times.\n");
  } else if( cg->op_post == PLUS ) {
    printf("one or more times.\n");
  } else if ( cg->op_post == QUESTION ) {
    printf("zero or one time.\n");
  } 
}

void chargroup_add_char(chargroup_t cg, char c) {
  assert( NULL != cg );
  assert( c >= 0 );
  cg->set[ (int)c ]  = 1;
}

void chargroup_add_all_chars(chargroup_t cg) {
  assert( NULL != cg );
  for(int i = 0; i < 128 ; i++) {
    cg->set[i] = 1;
  }
}

int chargroup_has_char(chargroup_t cg, char c) {
  assert( NULL != cg );
  assert( c >= 0 );
  return cg->set[ (int)c ];
}

int chargroup_has_all_char(chargroup_t cg) {
  assert( NULL != cg );
  for(int i = 0 ; i < 128 ; i++) {
    if( !cg->set[i] ) {
      return 0;
    }
  }
  return 1;
}

int chargroup_has_operator_none(chargroup_t cg) {
  assert( NULL != cg );
  return cg->op_post == NONE;
}

void chargroup_set_operator_star(chargroup_t cg) {
  assert( NULL != cg );
  cg->op_post = STAR;
}

int chargroup_has_operator_star(chargroup_t cg) {
  assert( NULL != cg );
  return cg->op_post == STAR;
}

void chargroup_set_operator_plus(chargroup_t cg) {
  assert( NULL != cg );
  cg->op_post = PLUS;
}

int chargroup_has_operator_plus(chargroup_t cg) {
  assert( NULL != cg );
  return cg->op_post == PLUS;
}

void chargroup_set_operator_question(chargroup_t cg) {
  assert( NULL != cg );
  cg->op_post = QUESTION;
}

int chargroup_has_operator_question(chargroup_t cg) {
  assert( NULL != cg );
  return cg->op_post == QUESTION;
}

void chargroup_set_brackets(chargroup_t cg){
  assert(NULL!=cg);
  cg->brackets=1;
}

int chargroup_has_brackets(chargroup_t cg){
  assert(NULL!=cg);
  return cg->brackets;
}

void chargroup_set_operator_chapeau(chargroup_t cg) {
    assert(cg != NULL);
    cg->chapeau = 1;
}

int chargroup_has_operator_chapeau(chargroup_t cg) {
    assert(cg != NULL);
    return cg->chapeau;
}

void chargroup_negate_char(chargroup_t cg) {
  assert( NULL != cg );
  for(int i = 0 ; i < 128 ; i++) {
    cg->set[i] = !cg->set[i];
  }
}

// @TODO  coder
int chargroup_delete_cb(void * cg) {
  assert( NULL != cg );
  free(cg);
  return 0;
}

// @TODO  coder
int chargroup_print_cb(void * cg) {
  assert( NULL != cg );
  chargroup_print(cg);
  return 0;
}
