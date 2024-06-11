#ifndef __queue_h
#define __queue_h

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "bool.h"
#include "errors.h"

typedef struct queue queue_t;
typedef struct node node_t;

queue_t *queue_construct();
int32_t queue_destruct(queue_t *self);

node_t *queue_node_construct();
int32_t queue_node_destruct(node_t *self);

int32_t queue_clean(queue_t *self);

int32_t queue_push(queue_t *self, const char *string);
int32_t queue_pop(queue_t *self);
char *queue_peek(const queue_t *self);

/*----------| GETTERS |----------*/
uint64_t queue_get_size(const queue_t *self);
node_t *queue_get_head(const queue_t *self);
node_t *queue_get_tail(const queue_t *self);
char *queue_index(const queue_t *self, uint64_t index);

char *queue_node_get_string(const node_t *self);
node_t *queue_node_get_next(const node_t *self);
/*-------------------------------*/

/*----------| SETTERS |----------*/
int32_t queue_set_size(queue_t *self, uint64_t size);
int32_t queue_set_tail(queue_t *self, node_t *tail);

int32_t queue_node_set_string(node_t *self, char *string);
int32_t queue_node_set_next(node_t *self, node_t *next);
/*-------------------------------*/
#endif // __queue_h
