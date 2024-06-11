#ifndef __dialog_h
#define __dialog_h

#include <inttypes.h>
#include <stdio.h>

#include "bool.h"
#include "btree.h"
#include "errors.h"
#include "myio.h"
#include "queue.h"

int32_t d_btree_clean(btree_t *self);

int32_t d_btree_insert(btree_t *self);
int32_t d_btree_remove(btree_t *self);

int32_t d_btree_find(btree_t *self);
int32_t d_btree_find_min(btree_t *self);
int32_t d_btree_find_max(btree_t *self);
int32_t d_btree_find_floor(btree_t *self);
int32_t d_btree_find_ceiling(btree_t *self);

int32_t d_btree_traverse(btree_t *self);

int32_t d_btree_print(btree_t *self);
int32_t d_btree_print_graphviz(btree_t *self);

int32_t d_btree_txt_import(btree_t *self);

int32_t d_btree_profiling(btree_t *self);
#endif // __dialog_h
