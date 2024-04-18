#ifndef __table_h
#define __table_h

#include <stdlib.h>
#include <stdio.h>
#include <inttypes.h>

#include "additional.h"

#define PATTERN "^[0-9]{1,17};[0-9]{1,17}$"

typedef struct Item Item;
typedef struct KeySpace KeySpace;
typedef struct Table Table;

Table *	TableConstruct();
void TableDestruct(Table *self);

void TableClean(Table *self);

int32_t TableInsert(Table *self, uint64_t key, uint64_t data);

int32_t TableRemoveKey(Table *self, uint64_t key);
int32_t TableRemove(Table *self, uint64_t key, uint64_t release); 

uint64_t TableFindLastRel(const Table *self, uint64_t key);
KeySpace * TableFindElement(const Table *self, uint64_t key, uint64_t release);
Table * TableFindAll(const Table *self, uint64_t key);

int32_t TableGarbageCollect(Table *self);

int32_t TablePrint(const Table *self);

int32_t TableImport(Table *self, const char *filename);

uint64_t TableCountElements(const Table *self, uint64_t key);

int32_t KeySpaceSetBusy(KeySpace *item, int8_t busy); 
int32_t KeySpaceSetKey(KeySpace *item, uint64_t key);
int32_t KeySpaceSetRel(KeySpace *item, uint64_t release);
int32_t KeySpaceSetInfo(KeySpace *item, Item *info);

int8_t KeySpaceGetBusy(KeySpace *item);
uint64_t KeySpaceGetKey(KeySpace *item);
uint64_t KeySpaceGetRel(KeySpace *item);
Item * KeySpaceGetInfo(KeySpace *item);

#endif // __table_h
