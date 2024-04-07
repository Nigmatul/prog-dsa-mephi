#ifndef __queue_h
#define __queue_h

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#include "errors.h"

typedef struct Queue Queue;

#ifdef __queue_v
Queue * QueueConstruct(size_t capacity, size_t item_size, 
			   void (*itemCopy)(void *dest, const void *src), 
			   void (*itemClean)(void *item),
			   void (*itemPrint)(const void *item));

int QueuePush(Queue *self, const void *value);
#endif // __queue_v

#ifdef __queue_l
Queue * QueueConstruct();

int QueuePush(Queue *self, const void *value, size_t item_size,
		  void (*itemCopy)(void *dest, const void *src), 
		  void (*itemClean)(void *item),
		  void (*itemPrint)(const void *item));
#endif // __queue_l

void QueueDestruct(Queue *self);
void QueueClean(Queue *self);

int QueuePop(Queue *self);
void * QueuePeek(const Queue *self);

size_t QueueGetSize(const Queue *self);
void QueuePrint(const Queue *self);

#endif // __queue_h
