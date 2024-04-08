#define INF (1UL << 32)

#ifdef VECTOR
#define __queue_v
#endif // VECTOR

#ifdef LIST
#define __queue_l
#endif // LIST
#include "terminal.h"

typedef struct Terminal {
	size_t tl;
	Queue *queue;
} Terminal;


int 
TerminalInit(Terminal *self) {
	if (self == NULL) {
		return ERROR;
	}

	self->tl = 0;
#ifdef VECTOR
	self->queue = QueueConstruct(CAPACITY, sizeof(Person), NULL, 
			(void (*)(void *)) PersonClean, 
			(void (*)(const void *)) PersonPrint);
#endif // VECTOR

#ifdef LIST
	self->queue = QueueConstruct();
#endif // LIST

	if (self->queue == NULL) {
		return ERROR;
	}

	return EXIT_SUCCESS;
}


void 
TerminalDeinit(Terminal *self) {
	if (self == NULL) {
		return;
	}

	self->tl = 0;
	QueueDestruct(self->queue);
	self->queue = NULL;
}


int 
TerminalArrive(Terminal *self, Person *p) {
	if (self == NULL || p == NULL) {
		return ERROR;
	}
	
#ifdef VECTOR
	int code = QueuePush(self->queue, p);
#endif // VECTOR

#ifdef LIST
	int code = QueuePush(self->queue, p, sizeof(Person), NULL, 
			(void (*)(void *)) PersonClean, 
			(void (*)(const void *)) PersonPrint);
#endif // LIST

	size_t size = QueueGetSize(self->queue);
	if (code == EXIT_SUCCESS && size == 1) {
		self->tl = (self->tl < p->ta ? p->ta + p->ts : self->tl + p->ts);
	}

	return code;
}


int 
TerminalLeave(Terminal *self) {
	if (self == NULL) {
		return ERROR;
	}

	int code = QueuePop(self->queue);
	if (code == EXIT_SUCCESS) {
		Person *p = (Person *) QueuePeek(self->queue);
		if (p != NULL) {
			self->tl += p->ts;
		}
	}
	
	return code;
}


void
TerminalPrint(Terminal *self) {
	QueuePrint(self->queue);
}


size_t
TerminalGetSize(Terminal *self) {
	return QueueGetSize(self->queue);
}


size_t 
TerminalGetTL(Terminal *self) {
	if (QueueGetSize(self->queue) == 0) {
		return INF;
	} else {
		return self->tl;
	}
}


size_t 
TerminalSizeOf() {
	return sizeof(Terminal);
}
