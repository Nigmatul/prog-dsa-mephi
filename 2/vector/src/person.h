#ifndef __person_h
#define __person_h

#include <stdlib.h>
#include <stdio.h>

typedef struct Person {
	char *id;
	size_t ta, ts;
} Person;


void PersonClean(Person *p);
void PersonPrint(Person *p);

#endif // __person_h
