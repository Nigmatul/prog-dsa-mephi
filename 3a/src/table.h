#ifndef __table_h
#define __table_h

#include <stdlib.h>
#include <stdio.h>
#include <inttypes.h>

#include "additional.h"

#define PATTERN "^[0-9]{1,17};[0-9]{1,17}$"

typedef struct KeySpace KeySpace;
typedef struct Table Table;

Table *	TableConstruct();
void TableDestruct(Table *self);

void TableClean(Table *self);

int32_t TableInsert(Table *self, uint64_t key, uint64_t info);

int32_t TableRemoveKey(Table *self, uint64_t key);
int32_t TableRemove(Table *self, uint64_t key, uint64_t release); 

Table * TableFind(const Table *self, uint64_t key);

int32_t TableGarbageCollect(Table *self);

int32_t TablePrint(const Table *self);

int32_t TableImport(Table *self, const char *filename);

#endif // __table_h
