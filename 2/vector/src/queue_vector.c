#define __queue_v
#include "queue.h"


typedef struct Queue {
	size_t head, tail;

	size_t size;
	size_t capacity;
	size_t item_size;
	void (*itemCopy)(void *dest, const void *src);
	void (*itemClean)(void *item);
	void (*itemPrint)(const void *item);
	void *items;
} Queue;


Queue *
QueueConstruct(size_t capacity, size_t item_size, 
			   void (*itemCopy)(void *dest, const void *src), 
			   void (*itemClean)(void *item),
			   void (*itemPrint)(const void *item)) {
	if (item_size == 0) {
return NULL;
	}

	Queue *self = (Queue *) calloc(1, sizeof(Queue));
	if (self == NULL) {
		return NULL;
	}

	self->head = 0;
	self->tail = 0;

	self->size = 0;
	self->capacity = capacity;
	self->item_size = item_size;
	self->itemClean = itemClean;
	self->itemCopy = itemCopy;
	self->itemPrint = itemPrint;
	self->items = (void *) calloc(capacity, item_size);
	if (self->items == NULL && self->capacity != 0) {
		free(self);
		self = NULL;
	}

	return self;
}


void 
QueueDestruct(Queue *self) {
	if (self == NULL) {
		return;
	}
		
	QueueClean(self);
	
	if (self->items != NULL) {
		free(self->items);
	}
	
	free(self);
}


void
QueueClean(Queue *self) {
	if (self != NULL) {
		if (self->items != NULL && self->itemClean != NULL) {
			for (size_t i = self->head; i < self->size; i++) {
				void *item = (char *) self->items + (i % self->capacity) * self->item_size;
				self->itemClean(item);
			}
		}
		
		self->head = 0;
		self->tail = 0;

		self->size = 0;
	}
}


int 
QueuePush(Queue *self, const void *value) {
	if (self == NULL || value == NULL || self->size + 1 > self->capacity) {
		return ERROR;
	}

	void *dest = (char *) self->items + self->tail * self->item_size;
	const void *src = value;

	if (self->itemCopy != NULL) {
		self->itemCopy(dest, src);
	} else {
		memcpy(dest, src, self->item_size);
	}

	self->tail = (self->tail + 1) % self->capacity;
	self->size++;
	
	return EXIT_SUCCESS;
}


int
QueuePop(Queue *self) {
	if (self == NULL || self->size == 0) {
		return ERROR;
	}

	if (self->itemClean != NULL) {
		void *item = (char *) self->items + self->head * self->item_size;
		self->itemClean(item);
	}

	self->head = (self->head + 1) % self->capacity;
	self->size--;

	return EXIT_SUCCESS;
}


void * 
QueuePeek(const Queue *self) {
	if (self == NULL || self->size == 0) {
		return NULL;
	}

	return (char *) self->items + self->head * self->item_size;
}


size_t
QueueGetSize(const Queue *self) {
	if (self == NULL) {
		return 0;
	}

	return self->size;
}


void
QueuePrint(const Queue *self) {
	if (self == NULL || self->size == 0) {
		printf("\n");
		return;
	}

	size_t size = self->size + self->head;
	for (size_t i = self->head; i < size; i++) {
		void *item = (char *) self->items + (i % self->capacity) * self->item_size;
		self->itemPrint(item);
	}
	printf("\n");
}
