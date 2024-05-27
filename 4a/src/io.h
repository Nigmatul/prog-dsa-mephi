#ifndef __io_h
#define __io_h

#include <inttypes.h>
#include <stdio.h>

#include "additional.h"
#include "bintree.h"

int32_t d_bintree_clean(bintree_t *self);

int32_t d_bintree_insert(bintree_t *self);
int32_t d_bintree_remove(bintree_t *self);

int32_t d_bintree_find(bintree_t *self);
int32_t d_bintree_findmin(bintree_t *self);
int32_t d_bintree_findmax(bintree_t *self);
int32_t d_bintree_find_ceiling(bintree_t *self);
int32_t d_bintree_find_floor(bintree_t *self);

int32_t d_bintree_print(bintree_t *self);
int32_t d_bintree_print_at(bintree_t *self);
int32_t d_bintree_print_graphviz(bintree_t *self);

int32_t d_bintree_txt_import(bintree_t *self);
int32_t d_bintree_txt_export(bintree_t *self);

int32_t d_bintree_bin_import(bintree_t *self);
int32_t d_bintree_bin_export(bintree_t *self);

int32_t d_bintree_profiling(bintree_t *self);
int32_t d_bintree_extra_task(bintree_t *self);

#endif // __io_h
