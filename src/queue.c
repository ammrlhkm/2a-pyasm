/**
 * @file queue.c
 * @author François Cayre <francois.cayre@grenoble-inp.fr>
 * @brief Queue.
 *
 * Queue.
 */

#include <assert.h>
#include <stdio.h>
#include <stdlib.h> /* NULL */

#include <pyas/queue.h>

struct link_t {
  struct link_t *next;
  void          *content;
};

queue_t queue_new( void ) {
  return NULL;
}

int     queue_empty( queue_t q ) {
  return queue_new() == q;
}

queue_t enqueue( queue_t q, void* object ) {
  struct link_t *new = calloc(1, sizeof(*new));
  if(new==NULL){return NULL;}
  new->content=object;

  if(queue_empty(q)){
    new->next=new;
    return new;
  }

  new->next=q->next;
  q->next=new;
  return new;
}

list_t queue_to_list( queue_t q ) {
  list_t l = list_new();
  if(queue_empty(q)){
    return l;
  }
  l = q->next;
  q->next = NULL;
  return l;
}
