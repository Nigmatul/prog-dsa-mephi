#define __queue_l
#include "queue.h"


typedef struct Node {
	void *item;
	size_t item_size;
	void (*itemCopy)(void *dest, const void *src);
	void (*itemClean)(void *item);
	void (*itemPrint)(const void *item);
	struct Node *next;
} Node;

typedef struct Queue {
	Node *tail;
	size_t size;
} Queue;


Queue * 
QueueConstruct() {
	return (Queue *) calloc(1, sizeof(Queue));
}


void 
QueueDestruct(Queue *self) {
	if (self == NULL) {
		return;
	}
	
	QueueClean(self);
	free(self);
}


void
QueueClean(Queue *self) {
	if (self != NULL && self->tail != NULL) {
		Node *curr = self->tail->next;
		Node *prev = NULL;
		self->tail->next = NULL;
		
		while (curr != NULL) {
			prev = curr;
			curr = curr->next;
			prev->itemClean(prev->item); // TODO check if itemClean != NULL
			free(prev);
		}
				
		self->tail = NULL;
		self->size = 0;
	}
}


int 
QueuePush(Queue *self, const void *value, size_t item_size,
		  void (*itemCopy)(void *dest, const void *src), 
		  void (*itemClean)(void *item),
		  void (*itemPrint)(const void *item)) {
	if (self == NULL || value == NULL || itemPrint == NULL) {
		return ERROR;
	}

	Node *node = (Node *) calloc(1, sizeof(Node));
	if (node == NULL) {
		return ERROR;
	}

	node->item = (void *) calloc(1, item_size);
	if (node->item == NULL) {
		free(node);
		return ERROR;
	}

	node->item_size = item_size;
	node->itemCopy = itemCopy;
	node->itemClean = itemClean;
	node->itemPrint = itemPrint;

	if (node->itemCopy != NULL) {
		node->itemCopy(node->item, value);
	} else {
		memcpy(node->item, value, node->item_size);
	}
	
	if (self->size == 0) {
		node->next = node;
		self->tail = node;
	} else {
		node->next = self->tail->next;
		self->tail->next = node;
		self->tail = node;
	}
	self->size++;

	return EXIT_SUCCESS;
}


int
QueuePop(Queue *self) {
	if (self == NULL || self->size == 0) {
		return ERROR;
	}
	
	Node *head = self->tail->next;
	Node *head_next = head->next;

	if (head->itemClean != NULL) {
		head->itemClean(head->item);
	}

	if (head->item != NULL) {
		free(head->item);
	}
	free(head);

	if (self->size == 1) {
		self->tail = NULL;
	} else {
		self->tail->next = head_next;
	}
	self->size--;

	return EXIT_SUCCESS;
}


void * 
QueuePeek(const Queue *self) {
	if (self == NULL || self->size == 0) {
		return NULL;
	}

	return (void *) self->tail->next->item;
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

	Node *head = self->tail->next;
	for (size_t i = 0; i < self->size; i++) {
		head->itemPrint(head->item);
		head = head->next;
	}
	printf("\n");
}
