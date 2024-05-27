#ifndef __bintree_h
#define __bintree_h

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "additional.h"

#define MAX_LEVELS 10
#define ELEMS_IN_LINE 10
#define COMMAND_LEN 27
#define HIDDEN ".tmp.dot"
#define PATTERN "^[0-9]{1,17}$"
#define LOAD 1000
#define ROUNDS 500
#define BOARDER 1000000

enum { LEFT = 0, RIGHT = 1 };

typedef struct info {
  uint64_t data;
} info_t;

typedef struct bintree bintree_t;
typedef struct node node_t;

bintree_t *bintree_construct();
int32_t bintree_destruct(bintree_t *self);
int32_t bintree_clean(bintree_t *self);

int32_t bintree_insert(bintree_t *self, uint64_t key, uint64_t data);
int32_t bintree_remove(bintree_t *self, uint64_t data, uint64_t index);

node_t *bintree_find(const bintree_t *self, uint64_t key, uint64_t index);
node_t *bintree_successor(const node_t *node);
node_t *bintree_predecessor(const node_t *node);

node_t *bintree_findmin(const bintree_t *self);
node_t *bintree_findmax(const bintree_t *self);
node_t *bintree_ind_ceiling(const bintree_t *self, uint64_t key);
node_t *bintree_find_floor(const bintree_t *self, uint64_t key);
uint64_t bintree_find_index(const bintree_t *self, const node_t *node);

int32_t bintree_print(const bintree_t *self);
int32_t bintree_subtree_print(const node_t *node, uint32_t level, uint8_t side);
int32_t bintree_print_at(const node_t *node);

int32_t bintree_print_graphviz(const bintree_t *self, const char *filename);
int32_t bintree_thread_print_graphviz(const bintree_t *self, FILE *ostream);
int32_t bintree_node_print_graphviz(const bintree_t *self, const node_t *node,
                                    FILE *ostream);

int32_t bintree_txt_import(bintree_t *self, const char *filename);
int32_t bintree_txt_export(const bintree_t *self, const char *filename);

int32_t bintree_bin_import(bintree_t *self, const char *filename);
int32_t bintree_bin_export(const bintree_t *self, const char *filename);

int32_t bintree_profiling_find(bintree_t *self);
int32_t bintree_profiling_insert(bintree_t *self);
int32_t bintree_profiling_remove(bintree_t *self);
int32_t bintree_profiling_traverse(bintree_t *self);

int32_t bintree_extra_task(bintree_t *self, const char *filename);

int32_t clean_info(node_t *self);
node_t *get_root(const bintree_t *self);
uint64_t get_key(const node_t *self);
info_t *get_info(const node_t *self);
uint64_t get_data(const node_t *self);
node_t *get_parent(const node_t *self);
node_t *get_left(const node_t *self);
node_t *get_right(const node_t *self);
node_t *get_pred(const node_t *self);
node_t *get_succ(const node_t *self);

int32_t set_root(bintree_t *self, node_t *node);
int32_t set_key(node_t *self, uint64_t key);
int32_t set_info(node_t *self, info_t *info);
int32_t set_data(node_t *self, uint64_t data);
int32_t set_parent(node_t *self, node_t *parent);
int32_t set_left(node_t *self, node_t *left);
int32_t set_right(node_t *self, node_t *right);
int32_t set_pred(node_t *self, node_t *pred);
int32_t set_succ(node_t *self, node_t *succ);
#endif // __bintree_h
