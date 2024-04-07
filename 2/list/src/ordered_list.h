#ifndef __ordered_list
#define __ordered_list

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#include "errors.h"
#include "person.h"

typedef struct Node {
	Person *p;
	struct Node *next;
} Node;


typedef struct OrderedList {
	Node *head;
	Node *tail;
} OrderedList;


OrderedList * OrderedListConstruct();
void OrderedListDestruct(OrderedList *self);
void OrderedListClean(OrderedList *self);

int OrderedListInsert(OrderedList *self, Person *p);
int OrderedListRemove(OrderedList *self, Person *p);

#endif // __ordered_list
