#include "person.h"

void 
PersonClean(Person *p) {
	if (p != NULL && p->id != NULL) {
		free(p->id);
		p->ta = 0;
		p->ts = 0;
	}
}


void
PersonPrint(Person *p) {
	printf("%s ", p->id);
}
