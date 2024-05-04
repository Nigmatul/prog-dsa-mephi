#ifndef __io_h
#define __io_h

#include <inttypes.h>
#include <stdio.h>

#include "additional.h"
#include "table.h"

int32_t d_table_clean(table_t *self);

int32_t d_table_insert(table_t *self);
int32_t d_table_remove(table_t *self);
int32_t d_table_find(table_t *self);

int32_t d_table_print(table_t *self);

int32_t d_table_binimport(table_t *self);
int32_t d_table_binexport(table_t *self);

#endif // __io_h
