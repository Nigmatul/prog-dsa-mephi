#ifndef __btree_h
#define __btree_h

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "bool.h"
#include "errors.h"
#include "myio.h"
#include "queue.h"

#define DEGREE 2

#define COMMAND_LEN 27
#define HIDDEN ".tmp.dot"
#define PATTERN "^[0-9]{1,17}$"

/*---| PROFILING |---*/
#define LOAD 100
#define ROUNDS 100
#define BOARDER 100000
/*-------------------*/

typedef struct btree btree_t;
typedef struct node node_t;

/*----------| CONSTRUCTORS |----------*/
btree_t *btree_construct();
node_t *node_construct();
/*------------------------------------*/

/*----------| DESTRUCTORS |----------*/
int32_t btree_destruct(btree_t *self);
int32_t node_destruct(node_t *self);
/*-----------------------------------*/

/*----------| CLEANERS |----------*/
int32_t btree_clean(btree_t *self);
int32_t node_clean(node_t *self);
/*--------------------------------*/

/*----------| MAIN FUNCTIONS |----------*/
int32_t btree_insert(btree_t *self, uint64_t key, const char *string);
int32_t btree_remove(btree_t *self, uint64_t data);

node_t *btree_find(const btree_t *self, uint64_t key);
node_t *btree_find_min(node_t *start);
node_t *btree_find_max(node_t *start);
uint64_t btree_find_floor(const btree_t *self, uint64_t key);
uint64_t btree_find_ceiling(const btree_t *self, uint64_t key);

int32_t btree_traverse(const node_t *self);

int32_t btree_print(const btree_t *self); // TODO
int32_t btree_print_graphviz(const btree_t *self, const char *filename);

int32_t btree_txt_import(btree_t *self, const char *filename);

int32_t btree_profiling_find(btree_t *self);
int32_t btree_profiling_insert(btree_t *self);
int32_t btree_profiling_remove(btree_t *self);
int32_t btree_profiling_traverse(btree_t *self);
/*--------------------------------------*/

/*----------| ADDITIONAL FUNCTIONS |----------*/
int32_t btree_split(btree_t *self, node_t *node);

int32_t btree_merge(btree_t *self, node_t *node, uint32_t index);
node_t *btree_pull(node_t *node, uint32_t index);
int32_t btree_shift(node_t *node, uint64_t index);

int32_t btree_print_keys(const node_t *self, FILE *ostream);

int32_t btree_print_node(const node_t *self, uint32_t level);
int32_t btree_node_print_graphviz(const node_t *node, FILE *ostream);

int32_t btree_contains(const node_t *self, uint64_t key);
/*--------------------------------------------*/

/*----------| GETTERS |----------*/
node_t *get_root(const btree_t *self);
int32_t get_leaf(const node_t *self);
uint32_t get_size(const node_t *self);
uint64_t get_key(const node_t *self, uint32_t index);
queue_t *get_qs(const node_t *self, uint32_t index);

node_t *get_link_i(const node_t *self, uint32_t index);
node_t *get_link_k(const node_t *self, uint64_t key);

node_t *get_parent(const node_t *self);

uint32_t get_index_key(const node_t *self, uint64_t key);
uint32_t get_index_link(const node_t *self, const node_t *node);
/*-------------------------------*/

/*----------| SETTERS |----------*/
int32_t set_root(btree_t *self, node_t *node);
int32_t set_leaf(node_t *self, int32_t leaf);
int32_t set_size(node_t *self, uint32_t size);
int32_t set_key(node_t *self, uint64_t key, uint32_t index);
int32_t set_qs(node_t *self, queue_t *q, uint32_t index);
int32_t set_link(node_t *self, node_t *link, uint32_t index);
int32_t set_parent(node_t *self, node_t *parent);
/*-------------------------------*/

#endif // __btree_h
