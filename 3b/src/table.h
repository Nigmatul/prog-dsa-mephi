#ifndef __table_h
#define __table_h

#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>

#include "additional.h"

#define PATTERN "^[0-9]{1,17};[0-9]{1,17}$"
#define BINFORMAT ".GIA"
#define BASEOFFSET strlen(BINFORMAT) + sizeof(uint64_t)
#define MEMBSIZE sizeof(uint64_t) * 2

enum { EMPTY = 0, BUSY = 1, DELETED = 2 };

/*----------| Binary output |----------*/
/*
 *         uint64_t         uint64_t
 *            \               /
 * 		|.GIA|csize|value1|key1_length|key1|value2|key2_length|key2| ...
 *    	/           \                 /
 * 	BINFORMAT    uint64_t          string
 *
 */

typedef struct item {
  uint64_t data;
} item_t;

typedef struct keyspace keyspace_t;
typedef struct table table_t;

table_t *table_construct(uint64_t msize, uint64_t step);
void table_destruct(table_t *self);

void table_clean(table_t *self);

int32_t table_insert(table_t *self, const char *key, uint64_t data);
int32_t table_remove(table_t *self, const char *key);

const keyspace_t *table_find(const table_t *self, const char *key);

int32_t table_rehash(table_t *self);

/*----------| IO |----------*/
int32_t table_print(const table_t *self);
int32_t keyspace_print(const keyspace_t *self);
int32_t table_binimport(table_t *self, const char *filename);
int32_t table_binexport(const table_t *self, const char *filename);
/*--------------------------*/

/*-----| SETTERS (FOR USER) |-----*/
int32_t set_data(table_t *self, const char *key, uint64_t data);
/*------------------------------- */

/*-----| GETTERS (FOR USER) |-----*/
uint64_t get_data(const table_t *self, const char *key);
uint64_t get_csize(const table_t *self);
uint64_t get_msize(const table_t *self);
uint64_t get_step(const table_t *self);
uint64_t get_seed(const table_t *self);

int8_t get_state(const keyspace_t *self);
const char *get_key(const keyspace_t *self);
// ^^^Может ли пользователь освободить строку?
uint64_t ks_get_data(const keyspace_t *self);
/*--------------------------------*/

#endif // __table_h
