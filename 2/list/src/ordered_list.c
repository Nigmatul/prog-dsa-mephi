#include "ordered_list.h"

OrderedList * 
OrderedListConstruct() {
	return (OrderedList *) calloc(1, sizeof(OrderedList));
}


void 
OrderedListDestruct(OrderedList *self) {
	if (self == NULL) {
		return;
	}

	OrderedListClean(self);
	free(self);
}


void
OrderedListClean(OrderedList *self) {
	if (self != NULL && self->head != NULL) {
		Node *curr = self->head;
		Node *prev = NULL;
		
		while (curr != NULL) {
			prev = curr;
			curr = curr->next;
			PersonClean(prev->p);
			free(prev);
		}
				
		self->head = NULL;
		self->tail = NULL;
	}
}


int 
OrderedListInsert(OrderedList *self, Person *p) {
	if (self == NULL || p == NULL) {
		return ERROR;
	}

	Node *curr = self->head;
	Node *prev = NULL;

	while (curr != NULL && p->ta >= curr->p->ta) {
		prev = curr;
		curr = curr->next;
	}

	Node *node = (Node *) calloc(1, sizeof(Node));
	if (node == NULL) {
		return ERROR;
	}
	node->p = p;
	node->next = curr;
	if (prev != NULL) {
		prev->next = node;
	} else {
		self->head = node;
	}

	if (curr == NULL) {
		self->tail = node;
	}

	return EXIT_SUCCESS;
}


int
OrderedListRemove(OrderedList *self, Person *p) {
	if (self == NULL || p == NULL) {
		return ERROR;
	}

	Node *curr = self->head;
	Node *prev = NULL;

	while (curr != NULL && curr->p != p) {
		prev = curr;
		curr = curr->next;
	}

	if (curr == NULL) {
		return ERROR;
	}

	if (curr == self->head) {
		self->head = curr->next;
	}

	if (curr == self->tail) {
		self->tail = prev;
	}

	if (prev != NULL) {
		prev->next = curr->next;
	}
	

	if (curr->p != NULL) {
		free(curr->p);
	}
	free(curr);
	
	return EXIT_SUCCESS;
}
