#include "queue.h"

typedef struct node {
  char *string;
  struct node *next;
} node_t;

typedef struct queue {
  size_t size;
  node_t *tail;
} queue_t;

queue_t *queue_construct() { return (queue_t *)calloc(1, sizeof(queue_t)); }

int32_t queue_destruct(queue_t *self) {
  if (self == NULL) {
    return BadArgumentError;
  }

  queue_clean(self);
  free(self);

  return EXIT_SUCCESS;
}

node_t *queue_node_construct() { return (node_t *)calloc(1, sizeof(node_t)); }

int32_t queue_node_destruct(node_t *self) {
  if (self == NULL) {
    return BadArgumentError;
  }

  if (queue_node_get_string(self) != NULL) {
    free(queue_node_get_string(self));
  }
  free(self);

  return EXIT_SUCCESS;
}

int32_t queue_clean(queue_t *self) {
  if (self == NULL) {
    return BadArgumentError;
  }

  node_t *prev = NULL;
  node_t *curr = queue_get_head(self);
  queue_node_set_next(queue_get_tail(self), NULL);

  while (curr != NULL) {
    prev = curr;
    curr = queue_node_get_next(curr);
    queue_node_destruct(prev);
  }

  queue_set_tail(self, NULL);
  queue_set_size(self, 0);

  return EXIT_SUCCESS;
}

int32_t queue_push(queue_t *self, const char *string) {
  if (self == NULL || string == NULL) {
    return BadArgumentError;
  }

  char *str = strdup(string);
  if (str == NULL) {
    return MemoryAllocationError;
  }

  node_t *node = queue_node_construct();
  if (node == NULL) {
    free(str);
    return MemoryAllocationError;
  }

  queue_node_set_string(node, str);

  if (self->size == 0) {
    queue_node_set_next(node, node);
    queue_set_tail(self, node);
  } else {
    queue_node_set_next(node, queue_get_head(self));
    queue_node_set_next(queue_get_tail(self), node);
    queue_set_tail(self, node);
  }

  queue_set_size(self, queue_get_size(self) + 1);

  return EXIT_SUCCESS;
}

int32_t queue_pop(queue_t *self) {
  if (self == NULL) {
    return BadArgumentError;
  }

  if (queue_get_size(self) == 0) {
    return EXIT_SUCCESS;
  }

  node_t *head = queue_get_head(self);
  node_t *head_next = queue_node_get_next(head);

  queue_node_destruct(head);

  if (queue_get_size(self) == 1) {
    queue_set_tail(self, NULL);
  } else {
    queue_node_set_next(queue_get_tail(self), head_next);
  }
  queue_set_size(self, queue_get_size(self) - 1);

  return EXIT_SUCCESS;
}

char *queue_peek(const queue_t *self) {
  if (self == NULL || self->size == 0) {
    return NULL;
  }

  return queue_node_get_string(queue_get_head(self));
}

/*----------| GETTERS |----------*/
uint64_t queue_get_size(const queue_t *self) {
  if (self == NULL) {
    return 0;
  }

  return self->size;
}

node_t *queue_get_head(const queue_t *self) {
  if (self == NULL || self->tail == NULL) {
    return NULL;
  }

  return self->tail->next;
}

node_t *queue_get_tail(const queue_t *self) {
  if (self == NULL) {
    return NULL;
  }

  return self->tail;
}

char *queue_index(const queue_t *self, uint64_t index) {
  if (self == NULL || self->tail == NULL) {
    return NULL;
  }

  index = index % self->size;
  node_t *node = self->tail->next;
  for (uint64_t i = 0; i < index; i++) {
    node = node->next;
  }

  return node->string;
}

char *queue_node_get_string(const node_t *self) {
  if (self == NULL) {
    return NULL;
  }

  return self->string;
}

node_t *queue_node_get_next(const node_t *self) {
  if (self == NULL) {
    return NULL;
  }

  return self->next;
}
/*-------------------------------*/

/*----------| SETTERS |----------*/
int32_t queue_set_size(queue_t *self, uint64_t size) {
  if (self == NULL) {
    return BadArgumentError;
  }

  self->size = size;

  return EXIT_SUCCESS;
}

int32_t queue_set_tail(queue_t *self, node_t *tail) {
  if (self == NULL) {
    return BadArgumentError;
  }

  self->tail = tail;

  return EXIT_SUCCESS;
}

int32_t queue_node_set_string(node_t *self, char *string) {
  if (self == NULL) {
    return BadArgumentError;
  }

  self->string = string;

  return EXIT_SUCCESS;
}

int32_t queue_node_set_next(node_t *self, node_t *next) {
  if (self == NULL) {
    return BadArgumentError;
  }

  self->next = next;

  return EXIT_SUCCESS;
}
/*-------------------------------*/
