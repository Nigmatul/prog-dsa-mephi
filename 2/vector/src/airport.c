#include "airport.h"
#define INF (1UL << 32)

typedef struct Airport {
	size_t min_tl;
	size_t attempts;
	size_t size;
	Terminal *terminals;
} Airport;


int AirportArrive(Airport *self, OrderedList *list, size_t time);

int AirportSelect(Airport *self, Person *p);
int AirportSelectRandom(Airport *self, Person *p);
int AirportSelectRoundRobin(Airport *self, Person *p);

int AirportLeave(Airport *self, size_t time);

size_t AirportMinTL(Airport *self);
int AirportIsServing(Airport *self);


Airport * 
AirportConstruct(size_t size, size_t attempts) {
	Airport *self = (Airport *) calloc(1, sizeof(Airport));
	if (self == NULL) {
		return NULL;
	}

	self->attempts = attempts;
	self->size = size;
	self->terminals = (Terminal *) calloc(size, TerminalSizeOf());
	if (self->terminals == NULL && self->size != 0) {
		free(self);
		return NULL;
	}

	for (size_t i = 0; i < self->size; i++) {
		Terminal *t = (Terminal *) ((char *) self->terminals + i * TerminalSizeOf());
		if (TerminalInit(t) != EXIT_SUCCESS) {
			AirportDestruct(self);
			self = NULL;
			break;
		}
	}

	return self;
}


void
AirportDestruct(Airport *self) {
	if (self == NULL) {
		return;
	}

	if (self->terminals != NULL) {
		for (size_t i = 0; i < self->size; i++) {
			Terminal *t = (Terminal *) ((char *) self->terminals + i * TerminalSizeOf());
			TerminalDeinit(t);
		}
		free(self->terminals);
	}
	free(self);
}


int
AirportProcess(Airport *self, OrderedList *list) {
	if (self == NULL || self->terminals == NULL || list == NULL) {
		return ERROR;
	}
	
	srand(time(0));
	while (list->head != NULL || AirportIsServing(self) == True) {
		size_t ta = (list->head != NULL ? list->head->p->ta : INF);
		size_t tl = (self->min_tl != 0 ? self->min_tl : INF);

		if (ta == tl) {
			AirportLeave(self, tl);
			AirportArrive(self, list, ta);	
			AirportPrint(self, ta);
		} else if (ta < tl) {
			int code = AirportArrive(self, list, ta);

			if (code == ERROR) {
				AirportLeave(self, tl);
				AirportArrive(self, list, tl);
				AirportPrint(self, tl);
			} else {
				AirportPrint(self, ta);
			}
		} else {
			AirportLeave(self, tl);
			AirportPrint(self, tl);
		}

	}

	return EXIT_SUCCESS;
}


int
AirportArrive(Airport *self, OrderedList *list, size_t time) {
	if (self == NULL || self->terminals == NULL || list == NULL) {
		return ERROR;
	}
	
	int code = ERROR;

	while (list->head != NULL && list->head->p->ta <= time) {
		Person *tmp = list->head->p;
		if (AirportSelect(self, tmp) != EXIT_SUCCESS) {
			break;
		}
		code = EXIT_SUCCESS;
		OrderedListRemove(list, tmp);
	}

	return code;
}


int
AirportSelect(Airport *self, Person *p) {
	if (self == NULL || p == NULL) {
		return ERROR;
	}

	if (AirportSelectRandom(self, p) == EXIT_SUCCESS) {
		self->min_tl = AirportMinTL(self);
		return EXIT_SUCCESS;
	} 

	if (AirportSelectRoundRobin(self, p) == EXIT_SUCCESS) {
		self->min_tl = AirportMinTL(self);
		return EXIT_SUCCESS;
	}

	return ERROR;
}


int
AirportSelectRandom(Airport *self, Person *p) {
	if (self == NULL || self->terminals == NULL || p == NULL) {
		return ERROR;
	}

	for (size_t i = 0; i < self->attempts; i++) {
		size_t index = rand() % self->size;
		Terminal *t = (Terminal *) ((char *) self->terminals + index * TerminalSizeOf());
		if (TerminalArrive(t, p) == EXIT_SUCCESS) {
			return EXIT_SUCCESS;
		}
	}
	return ERROR;
}


int
AirportSelectRoundRobin(Airport *self, Person *p) {
	if (self == NULL || self->terminals == NULL || p == NULL) {
		return ERROR;
	}

	for (size_t i = 0; i < self->size; i++) {
		Terminal *t = (Terminal *) ((char *) self->terminals + i * TerminalSizeOf());
		if (TerminalArrive(t, p) == EXIT_SUCCESS){
			return EXIT_SUCCESS;		
		}
	}
	return ERROR;
}


int
AirportLeave(Airport *self, size_t time) {
	if (self == NULL || self->terminals == NULL) {
		return ERROR;
	}

	for (size_t i = 0; i < self->size; i++) {
		Terminal *t = (Terminal *) ((char *) self->terminals + i * TerminalSizeOf());
		if (TerminalGetTL(t) == time) {
			TerminalLeave(t);
		}
	}

	self->min_tl = AirportMinTL(self);

	return EXIT_SUCCESS;
}


void
AirportPrint(Airport *self, size_t tl) {
	printf("\n<---%ld--->\n", tl);
	for (size_t i = 0; i < self->size; i++) {
		printf("№%ld ", i);
		Terminal *t = (Terminal *) ((char *) self->terminals + i * TerminalSizeOf());
		TerminalPrint(t);
	}
	printf("<---%ld--->\n", tl);
}


size_t
AirportMinTL(Airport *self) {
	if (self == NULL || self->terminals == NULL) {
		return 0;
	}

	size_t min_tl = INF;
	for (size_t i = 0; i < self->size; i++) {
		Terminal *t = (Terminal *) ((char *) self->terminals + i * TerminalSizeOf());
		size_t tmp = TerminalGetTL(t);
		min_tl = (tmp < min_tl && tmp > 0 ? tmp : min_tl);
	}
	
	return min_tl;
}


int
AirportIsServing(Airport *self) {
	for (size_t i = 0; i < self->size; i++) {
		Terminal *t = (Terminal *) ((char *) self->terminals + i * TerminalSizeOf());
		if (TerminalGetSize(t) != 0) {
			return True;
		}
	}
	return False;
}
