#ifndef __io_h
#define __io_h

#include <stdio.h>
#include <inttypes.h>

#include "table.h"
#include "additional.h"

int32_t D_TableInsert(Table *self);

int32_t D_TableRemoveKey(Table *self); 
int32_t D_TableRemove(Table *self); 

int32_t D_TableFind(Table *self);

int32_t D_TableGarbageCollect(Table *self);

int32_t D_TablePrint(Table *self);

int32_t D_TableImport(Table *self);

#endif // __io_h
