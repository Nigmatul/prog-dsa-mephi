#ifndef __airport_h
#define __airport_h

#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "ordered_list.h"
#include "terminal.h"
#include "person.h"
#include "bool.h"
#include "errors.h"

typedef struct Airport Airport;

Airport * AirportConstruct(size_t size, size_t attempts);
void AirportDestruct(Airport *self);

int AirportProcess(Airport *self, OrderedList *list);
void AirportPrint(Airport *self, size_t time);

#endif // __airport_h
