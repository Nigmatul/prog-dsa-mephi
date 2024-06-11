#include "btree.h"

#define NODE_MAX 2 * DEGREE - 1
#define NODE_MIN DEGREE - 1

typedef struct btree {
  node_t *root;
} btree_t;

typedef struct node {
  int32_t leaf;
  uint32_t size;
  uint64_t key[2 * DEGREE - 1];
  queue_t *qs[2 * DEGREE - 1];
  node_t *link[2 * DEGREE];
  node_t *parent;
} node_t;

/*----------| CONSTRUCTORS |----------*/
btree_t *btree_construct() { return (btree_t *)calloc(1, sizeof(btree_t)); }
node_t *node_construct() { return (node_t *)calloc(1, sizeof(node_t)); }
/*------------------------------------*/

/*----------| DESTRUCTORS |----------*/
int32_t btree_destruct(btree_t *self) {
  if (self == NULL) {
    return BadArgumentError;
  }

  btree_clean(self);
  free(self);

  return EXIT_SUCCESS;
}

int32_t node_destruct(node_t *self) {
  if (self == NULL) {
    return BadArgumentError;
  }

  node_clean(self);
  free(self);

  return EXIT_SUCCESS;
}
/*-----------------------------------*/

/*----------| CLEANERS |----------*/
int32_t btree_clean(btree_t *self) {
  if (self == NULL) {
    return BadArgumentError;
  }

  node_t *node = get_root(self);
  set_root(self, NULL);
  while (node != NULL) {
    if (get_leaf(node) == True) {
      node_t *tmp = node;
      node = get_parent(node);
      node_destruct(tmp);
      continue;
    }

    uint32_t size = get_size(node);
    int32_t flag = False;
    for (uint32_t i = 0; i < size + 1; i++) {
      node_t *tmp = get_link_i(node, i);
      if (tmp != NULL) {
        set_link(node, NULL, i);
        node = tmp;
        flag = True;
        break;
      }
    }

    if (flag == False) {
      set_leaf(node, True);
    }
  }
  return EXIT_SUCCESS;
}

int32_t node_clean(node_t *self) {
  if (self == NULL) {
    return BadArgumentError;
  }

  uint32_t size = get_size(self);
  queue_t *q = NULL;
  for (uint32_t i = 0; i < size; i++) {
    set_key(self, 0, i);

    q = get_qs(self, i);
    queue_destruct(q);
    set_qs(self, NULL, i);

    set_link(self, NULL, i);
  }

  set_leaf(self, False);
  set_size(self, 0);
  set_parent(self, NULL);

  return EXIT_SUCCESS;
}
/*--------------------------------*/

/*----------| MAIN FUNCTIONS |----------*/
int32_t btree_insert(btree_t *self, uint64_t key, const char *string) {
  if (self == NULL || string == NULL) {
    return BadArgumentError;
  }

  node_t *node = get_root(self);

  if (node == NULL) {
    node = node_construct();
    if (node == NULL) {
      return MemoryAllocationError;
    }
    set_leaf(node, True);
    set_root(self, node);
  }

  while (node != NULL) {
    if (btree_contains(node, key) == True) {
      /* <node> simply contains key -> queue exists -> do push */
      uint32_t index = get_index_key(node, key);
      if (queue_push(get_qs(node, index), string) == MemoryAllocationError) {
        return MemoryAllocationError;
      }
      return EXIT_SUCCESS;
    }

    if (get_size(node) == NODE_MAX) {
      /* key is not in <node> and <node> is full -> splitting -> going to parent
       * -> choosing child */
      if (btree_split(self, node) == MemoryAllocationError) {
        return MemoryAllocationError;
      }
      node = get_parent(node);
      node = get_link_k(node, key);
      continue;
    }

    if (get_leaf(node) == True) {
      /* if <node> is leaf and it's not full -> inserting */
      uint32_t size = get_size(node);

      queue_t *q = queue_construct();
      if (q == NULL) {
        return MemoryAllocationError;
      }

      if (queue_push(q, string) == MemoryAllocationError) {
        queue_destruct(q);
        return MemoryAllocationError;
      }

      uint32_t i = 0;
      while (i < size && key < get_key(node, size - i - 1)) {
        /* Shifting keys and queues to free space for new key */
        set_key(node, get_key(node, size - i - 1), size - i);
        set_qs(node, get_qs(node, size - i - 1), size - i);
        set_qs(node, NULL, size - i - 1);
        i++;
      }
      set_key(node, key, size - i);
      set_qs(node, q, size - i);

      set_size(node, size + 1);

      return EXIT_SUCCESS;
    }

    node = get_link_k(node, key);
  }

  return EXIT_SUCCESS;
}

int32_t btree_remove(btree_t *self, uint64_t key) {
  if (self == NULL) {
    return BadArgumentError;
  }

  if (btree_find(self, key) == NULL) {
    return NotFoundError;
  }

  node_t *node = get_root(self);
  while (node != NULL) {
    uint32_t index = get_index_key(node, key);
    uint32_t node_sz = get_size(node);
    node_t *next = NULL;

    /* Cases 1 and 2 when <key> is in the <node> */
    if (btree_contains(node, key) == True) {
      queue_t *q = get_qs(node, index);
      uint64_t q_size = queue_get_size(q);

      if (q_size > 1) {
        /* If element has copies then just remove oldest version with queue */
        queue_pop(q);
        return EXIT_SUCCESS;
      }

      /* Case 1.1 */
      if (get_leaf(node) == True) {
        /* Case when we jumped into node that is leaf and it's size == 1 is
         * possible only in the root (because we follow rule that in child nodes
         * at least <DEGREE> elems) */
        if (node_sz == 1) {
          node_destruct(node);
          set_root(self, NULL);
          return EXIT_SUCCESS;
        }

        /* If we are in the leaf and we skipped case when q_size > 1 then we
         * delete key and it's queue */
        queue_destruct(q);
        set_qs(node, NULL, index);

        /* And shift keys and qs */
        for (uint32_t i = index; i < node_sz - 1; i++) {
          set_key(node, get_key(node, i + 1), i);
          set_qs(node, get_qs(node, i + 1), i);
          set_qs(node, NULL, i + 1);
        }

        set_size(node, node_sz - 1);

        /* NOTE! We can simply remove key in the code above because on each step
         * supports rool that when we jump in child it's size > NODE_MIN */
        return EXIT_SUCCESS;
      }

      /* Case 2.1 */
      next = btree_pull(node, index);
      if (next != NULL) {
        key = get_key(node, index);
        node = next;
        continue;
      }

      /* Case 2.2 */
      next = get_link_i(node, index);
      btree_merge(self, node, index);
      node = next;
      continue;
    }

    /* Find in which child stores <key> */
    next = get_link_k(node, key);

    /* Case 3.1 */
    if (get_size(next) > NODE_MIN) {
      node = next;
      continue;
    }

    /* Case 3.2 */
    uint32_t next_i = get_index_link(node, next);
    if (btree_shift(node, next_i) == EXIT_SUCCESS) {
      node = next;
      continue;
    }

    node_t *left = (next_i == 0 ? NULL : get_link_i(node, next_i - 1));
    /* If <node> is the far left then left == NULL -> merging with right
     * else merging with left */
    if (left != NULL) {
      btree_merge(self, node, next_i - 1);
      node = left;
    } else {
      btree_merge(self, node, next_i);
      node = next;
    }
  }

  return EXIT_SUCCESS;
}

node_t *btree_find(const btree_t *self, uint64_t key) {
  if (self == NULL) {
    return NULL;
  }

  node_t *node = get_root(self);

  while (node != NULL && btree_contains(node, key) == False) {
    node = get_link_k(node, key);
  }

  return node;
}

node_t *btree_find_min(node_t *start) {
  if (start == NULL) {
    return NULL;
  }

  while (get_link_i(start, 0) != NULL) {
    start = get_link_i(start, 0);
  }

  return start;
}

node_t *btree_find_max(node_t *start) {
  if (start == NULL) {
    return NULL;
  }

  uint32_t size = get_size(start);
  while (get_link_i(start, size) != NULL) {
    start = get_link_i(start, size);
    size = get_size(start);
  }

  return start;
}

uint64_t btree_find_floor(const btree_t *self, uint64_t key) {
  if (self == NULL) {
    return 0;
  }

  uint64_t result = 0;
  node_t *node = get_root(self);
  while (node != NULL) {
    int32_t flag = False;
    uint32_t size = get_size(node);

    for (uint32_t i = 0; i < size && !flag; i++) {
      if (key > get_key(node, size - i - 1)) {
        result = get_key(node, size - i - 1);
        node = get_link_i(node, size - i);
        flag = True;
      }
    }

    if (!flag) {
      node = get_link_i(node, 0);
    }
  }

  return result;
}

uint64_t btree_find_ceiling(const btree_t *self, uint64_t key) {
  if (self == NULL) {
    return 0;
  }

  uint64_t result = 0;
  node_t *node = get_root(self);
  while (node != NULL) {
    int32_t flag = False;
    uint32_t size = get_size(node);

    for (uint32_t i = 0; i < size && !flag; i++) {
      if (key < get_key(node, i)) {
        result = get_key(node, i);
        node = get_link_i(node, i);
        flag = True;
      }
    }

    if (!flag) {
      node = get_link_i(node, size);
    }
  }

  return result;
}

int32_t btree_traverse(const node_t *self) {
  if (self == NULL) {
    return BadArgumentError;
  }

  for (uint64_t i = 0; i < get_size(self); i++) {
    node_t *link = get_link_i(self, i);
    btree_traverse(link);
    printf("%lu ", get_key(self, i));
  }

  btree_traverse(get_link_i(self, get_size(self)));
  return EXIT_SUCCESS;
}

int32_t btree_print(const btree_t *self) {
  if (self == NULL || get_root(self) == NULL) {
    return BadArgumentError;
  }

  if (get_size(get_root(self)) == 0) {
    return EXIT_SUCCESS;
  }

  printf("\n");
  btree_print_node(get_root(self), 0);

  return EXIT_SUCCESS;
}

int32_t btree_print_graphviz(const btree_t *self, const char *filename) {
  if (self == NULL || filename == NULL) {
    return BadArgumentError;
  }

  FILE *ostream = fopen(HIDDEN, "w");
  if (ostream == NULL) {
    return FileOpenError;
  }

  node_t *root = get_root(self);

  fprintf(ostream, "digraph {\n");
  fprintf(ostream, "\trankdir=\"TB\"\n");

  btree_node_print_graphviz(root, ostream);

  fprintf(ostream, "}\n");
  fclose(ostream);

  char *command = calloc(COMMAND_LEN + strlen(filename) + 1, sizeof(char));
  sprintf(command, "dot -T png " HIDDEN " -o %s.png", filename);

  int32_t code = system(command);
  free(command);

  return code;
}

int32_t btree_txt_import(btree_t *self, const char *filename) {
  if (self == NULL || filename == NULL) {
    return BadArgumentError;
  }

  FILE *istream = fopen(filename, "r");
  if (istream == NULL) {
    return FileOpenError;
  }

  int32_t code = EXIT_SUCCESS;
  char *str_key = NULL;
  char *str_data = NULL;

  uint64_t key = 0;
  while ((str_key = readline(istream, NULL)) != NULL &&
         (str_data = readline(istream, NULL)) != NULL) {

    if (check_line(str_key, PATTERN) == EXIT_SUCCESS) {
      sscanf(str_key, "%lu", &key);

      code = btree_insert(self, key, str_data);
    }

    free(str_key);
    free(str_data);

    if (code == MemoryAllocationError) {
      fclose(istream);
      return code;
    }
  }

  fclose(istream);

  return EXIT_SUCCESS;
}

int32_t btree_profiling_find(btree_t *self) {
  if (self == NULL) {
    return BadArgumentError;
  }

  FILE *ostream = fopen("profiling_find.txt", "w");
  if (ostream == NULL) {
    return FileOpenError;
  }

  srand(time(0));
  uint64_t avg = 0;

  for (uint64_t i = 10000; i <= BOARDER; i += 10000) {
    uint64_t total = 0;

    for (uint64_t j = 0; j < ROUNDS; j++) {
      btree_clean(self);

      for (uint64_t k = 0; k < i; k++) {
        uint64_t key = rand();
        btree_insert(self, key, "<NULL>");
      }

      uint64_t randoms[LOAD];
      for (uint64_t k = 0; k < LOAD; k++) {
        randoms[k] = rand();
      }

      clock_t start, diff;
      uint64_t time = 0;
      start = clock();
      for (uint64_t k = 0; k < LOAD; k++) {
        btree_find(self, randoms[k]);
      }
      diff = clock() - start;
      time = diff * 1000000 / CLOCKS_PER_SEC; // microseconds
      total += time;
    }

    avg = (i == 0 ? 0 : total / ROUNDS);
    fprintf(ostream, "%lu\n", avg);
    printf("Done %lu!\n", i);
  }

  fclose(ostream);

  return EXIT_SUCCESS;
}

int32_t btree_profiling_insert(btree_t *self) {
  if (self == NULL) {
    return BadArgumentError;
  }

  FILE *ostream = fopen("profiling_insert.txt", "w");
  if (ostream == NULL) {
    return FileOpenError;
  }

  srand(time(0));
  uint64_t avg = 0;

  for (uint64_t i = 10000; i <= BOARDER; i += 10000) {
    uint64_t total = 0;

    for (uint64_t j = 0; j < ROUNDS; j++) {
      btree_clean(self);

      for (uint64_t k = 0; k < i; k++) {
        uint64_t key = rand();
        btree_insert(self, key, "<NULL>");
      }

      uint64_t randoms[LOAD];
      for (uint64_t k = 0; k < LOAD; k++) {
        randoms[k] = rand();
      }

      clock_t start, diff;
      uint64_t time = 0;
      start = clock();
      for (uint64_t k = 0; k < LOAD; k++) {
        btree_insert(self, randoms[k], "<NULL>");
      }
      diff = clock() - start;
      time = diff * 1000000 / CLOCKS_PER_SEC; // microseconds
      total += time;
    }

    avg = (i == 0 ? 0 : total / ROUNDS);
    fprintf(ostream, "%lu\n", avg);
    printf("Done %lu!\n", i);
  }

  fclose(ostream);

  return EXIT_SUCCESS;
}

int32_t btree_profiling_remove(btree_t *self) {
  if (self == NULL) {
    return BadArgumentError;
  }

  FILE *ostream = fopen("profiling_remove.txt", "w");
  if (ostream == NULL) {
    return FileOpenError;
  }

  srand(time(0));
  uint64_t avg = 0;

  for (uint64_t i = 10000; i <= BOARDER; i += 10000) {
    uint64_t total = 0;

    for (uint64_t j = 0; j < ROUNDS; j++) {
      btree_clean(self);

      for (uint64_t k = 0; k < i; k++) {
        uint64_t key = rand();
        btree_insert(self, key, "<NULL>");
      }

      uint64_t randoms[LOAD];
      for (uint64_t k = 0; k < LOAD; k++) {
        randoms[k] = rand();
      }

      clock_t start, diff;
      uint64_t time = 0;
      start = clock();
      for (uint64_t k = 0; k < LOAD; k++) {
        btree_remove(self, randoms[k]);
      }
      diff = clock() - start;
      time = diff * 1000000 / CLOCKS_PER_SEC; // microseconds
      total += time;
    }

    avg = (i == 0 ? 0 : total / ROUNDS);
    fprintf(ostream, "%lu\n", avg);
    printf("Done %lu!\n", i);
  }

  fclose(ostream);

  return EXIT_SUCCESS;
}

int32_t btree_profiling_traverse(btree_t *self) {
  if (self == NULL) {
    return BadArgumentError;
  }

  FILE *ostream = fopen("profiling_traverse.txt", "w");
  if (ostream == NULL) {
    return FileOpenError;
  }

  srand(time(0));
  uint64_t avg = 0;

  for (uint64_t i = 10000; i <= BOARDER; i += 10000) {
    uint64_t total = 0;

    for (uint64_t j = 0; j < ROUNDS; j++) {
      btree_clean(self);

      for (uint64_t k = 0; k < i; k++) {
        uint64_t key = rand();
        btree_insert(self, key, "<NULL>");
      }

      clock_t start, diff;
      uint64_t time = 0;
      start = clock();
      for (uint64_t k = 0; k < LOAD; k++) {
        btree_traverse(get_root(self));
      }
      diff = clock() - start;
      time = diff * 1000000 / CLOCKS_PER_SEC; // microseconds
      total += time;
    }

    avg = (i == 0 ? 0 : total / ROUNDS);
    fprintf(ostream, "%lu\n", avg);
    printf("Done %lu!\n", i);
  }

  fclose(ostream);

  return EXIT_SUCCESS;
}
/*--------------------------------------*/

/*----------| ADDITIONAL FUNCTIONS |----------*/
int32_t btree_split(btree_t *self, node_t *node) {
  if (self == NULL || node == NULL) {
    return BadArgumentError;
  }

  if (get_size(node) < NODE_MAX) {
    return BadArgumentError;
  }

  node_t *new = node_construct();
  if (new == NULL) {
    return MemoryAllocationError;
  }
  set_leaf(new, get_leaf(node));
  set_size(new, NODE_MIN);

  if (get_parent(node) == NULL) {
    /* if <node> is root */
    node_t *new_parent = node_construct();
    if (new_parent == NULL) {
      node_destruct(new);
      return MemoryAllocationError;
    }

    set_root(self, new_parent);
    set_parent(node, new_parent);
    set_link(new_parent, node, 0);
  }

  for (uint32_t i = 0; i < NODE_MIN; i++) {
    /* Copying keys and queues from <node> to <new> */
    set_key(new, get_key(node, i + DEGREE), i);
    set_qs(new, get_qs(node, i + DEGREE), i);
    set_qs(node, NULL, i + DEGREE);
  }

  if (get_leaf(node) == False) {
    for (uint32_t i = 0; i < DEGREE; i++) {
      /* Copying links from <node> to <new> */
      node_t *child = get_link_i(node, i + DEGREE);
      set_parent(child, new);

      set_link(new, get_link_i(node, i + DEGREE), i);
      set_link(node, NULL, i + DEGREE);
    }
  }

  node_t *parent = get_parent(node);
  uint32_t size = get_size(parent);
  uint32_t index = get_index_link(parent, node);

  for (uint32_t i = 0; i < size - index; i++) {
    /* Shifting keys and queues in parent to free space for medium from child */
    set_key(parent, get_key(parent, size - i - 1), size - i);
    set_qs(parent, get_qs(parent, size - i - 1), size - i);
    set_qs(parent, NULL, size - i - 1);
  }

  for (uint32_t i = 0; i < size - index; i++) {
    /* Shifting link in parent */
    set_link(parent, get_link_i(parent, size - i), size - i + 1);
  }

  /* Setting <parent> link[index + 1] point to <new> */
  set_link(parent, new, index + 1);
  /* Setting <new> point to parent <parent> */
  set_parent(new, parent);

  /* Moving child's medium to parent */
  set_key(parent, get_key(node, NODE_MIN), index);
  set_qs(parent, get_qs(node, NODE_MIN), index);
  set_qs(node, NULL, NODE_MIN);

  set_size(node, NODE_MIN);
  set_size(parent, size + 1);

  return EXIT_SUCCESS;
}

int32_t btree_merge(btree_t *self, node_t *node, uint32_t index) {
  /* There <index> is index of key in <node> */
  if (self == NULL || node == NULL) {
    return BadArgumentError;
  }

  node_t *left = get_link_i(node, index);
  node_t *right = get_link_i(node, index + 1);

  if (get_size(left) > NODE_MIN || get_size(right) > NODE_MIN) {
    /* Check whether we can do remove without merging (extra check) */
    return BadArgumentError;
  }

  for (uint32_t i = 0; i < NODE_MIN; i++) {
    /* Copying keys and queues from <right> to <left> */
    set_key(left, get_key(right, i), i + DEGREE);
    set_qs(left, get_qs(right, i), i + DEGREE);
    set_qs(right, NULL, i);
  }

  if (get_leaf(right) == False) {
    for (uint32_t i = 0; i < DEGREE; i++) {
      /* Copying links from <right> to <left> */
      node_t *child = get_link_i(right, i);
      set_parent(child, left);

      set_link(left, get_link_i(right, i), i + DEGREE);
      set_link(right, NULL, i);
    }
  }

  /* Moving key from <node> to the middle in <left> */
  set_key(left, get_key(node, index), NODE_MIN);
  set_qs(left, get_qs(node, index), NODE_MIN);
  set_qs(node, NULL, index);

  set_size(left, NODE_MAX);
  uint32_t size = get_size(node);

  for (uint32_t i = index; i < size - 1; i++) {
    /* Shifting keys and queues to the left in <node> */
    set_key(node, get_key(node, i + 1), i);
    set_qs(node, get_qs(node, i + 1), i);
    set_qs(node, NULL, i + 1);
  }

  for (uint32_t i = index + 1; i < size; i++) {
    /* Shifting links to the left in <node> */
    set_link(node, get_link_i(node, i + 1), i);
    set_link(node, NULL, i + 1);
  }

  set_size(node, --size);
  node_destruct(right);

  if (get_parent(node) == NULL && size == 0) {
    /* If <node> is root */
    node_destruct(node);
    set_root(self, left);
    set_parent(left, NULL);
  }

  return EXIT_SUCCESS;
}

node_t *btree_pull(node_t *node, uint32_t index) {
  /* There <index> is index of key in <node> */
  if (node == NULL || get_leaf(node) == True) {
    return NULL;
  }

  node_t *left = get_link_i(node, index);
  node_t *right = get_link_i(node, index + 1);

  node_t *next = NULL;

  node_t *side = NULL;
  uint32_t side_sz = 0;
  uint32_t i_side = 0;
  /* If <left> or <right> is > than NODE_MIN, then pulling elem from it */
  if (get_size(left) > NODE_MIN) {
    next = left;
    side = btree_find_max(left);
    side_sz = get_size(left);
    i_side = side_sz - 1;
  } else if (get_size(right) > NODE_MIN) {
    next = right;
    side = btree_find_min(right);
    side_sz = get_size(right);
    i_side = 0;
  }

  /* If at least one of <left> or <right> is > NODE_MIN */
  if (side != NULL) {
    queue_destruct(get_qs(node, index));

    set_key(node, get_key(side, i_side), index);
    set_qs(node, get_qs(side, i_side), index);
    set_qs(side, NULL, i_side);
    /* Guaranteed that <side> is leaf so we don't need to shift links */
  }
  /* If exitted successfully then changing <key> value in remove() to value in
   * <node> with <index>*/
  return next;
}

int32_t btree_shift(node_t *node, uint64_t index) {
  /* There <index> is index of C_i child of <node> */
  if (node == NULL) {
    return BadArgumentError;
  }

  if (get_leaf(node) == True) {
    return BadArgumentError;
  }

  uint32_t node_sz = get_size(node);

  node_t *middle = get_link_i(node, index);
  node_t *left = (index == 0 ? NULL : get_link_i(node, index - 1));
  node_t *right = (index == node_sz ? NULL : get_link_i(node, index + 1));

  node_t *side = NULL;
  uint32_t side_sz = 0;
  uint32_t i_sep = 0;
  /* ^ index of key that will be shifted from <node> to <middle> */
  uint32_t i_link = 0;
  /* ^ index of link that will be moved from <side> to <middle> */
  uint32_t i_side = 0;
  /* ^ index of key that will be shifted from <side> to <node> */

  if (get_size(left) > NODE_MIN) {
    side = left;
    side_sz = get_size(left);
    i_sep = index - 1;
    i_link = side_sz;
    i_side = side_sz - 1;
  } else if (get_size(right) > NODE_MIN) {
    side = right;
    side_sz = get_size(right);
    i_sep = index;
    i_link = 0;
    i_side = 0;
  }

  if (side != NULL) {
    uint32_t middle_sz = get_size(middle);

    /* Moving <key> and <q> from <node> to <middle> */
    set_key(middle, get_key(node, i_sep), NODE_MIN);
    set_qs(middle, get_qs(node, i_sep), NODE_MIN);
    set_qs(node, NULL, i_sep);
    set_size(middle, middle_sz + 1);

    /* Moving link from <side> to <middle> */
    if (get_leaf(middle) == False) {
      set_link(middle, get_link_i(side, i_link), DEGREE);
      set_link(side, NULL, i_link);
    }

    /* Moving <key> and <q> from <side> to <node> */
    set_key(node, get_key(side, i_side), i_sep);
    set_qs(node, get_qs(side, i_side), i_sep);
    set_qs(side, NULL, i_side);

    /* Shifting keys and qs to the left in <side> */
    for (uint32_t i = i_side; i < side_sz - 1; i++) {
      set_key(side, get_key(side, i + 1), i);
      set_qs(side, get_qs(side, i + 1), i);
      set_qs(side, NULL, i + 1);
    }

    /* Shifting links to the left in <side> */
    if (get_leaf(side) == False) {
      for (uint32_t i = i_link; i < side_sz; i++) {
        set_link(side, get_link_i(side, i + 1), i);
        set_link(side, NULL, i + 1);
      }
    }
    set_size(side, side_sz - 1);

    return EXIT_SUCCESS;
  }

  /* If exitted successfully then just going to middle */
  return EXIT_FAILURE;
}

int32_t btree_print_keys(const node_t *self, FILE *ostream) {
  if (self == NULL || ostream == NULL) {
    return BadArgumentError;
  }

  uint32_t size = get_size(self);
  fprintf(ostream, "[");
  for (uint32_t i = 0; i < size - 1; i++) {
    fprintf(ostream, "%lu, ", get_key(self, i));
  }
  fprintf(ostream, "%lu]", get_key(self, size - 1));

  return EXIT_SUCCESS;
}

int32_t btree_print_node(const node_t *self, uint32_t level) {
  if (self == NULL) {
    return BadArgumentError;
  }

  for (uint32_t i = 0; i < level; i++) {
    printf("---");
  }
  printf("<%u>", level);
  btree_print_keys(self, stdout);
  printf("\n");

  for (uint32_t i = 0; i <= get_size(self); i++) {
    btree_print_node(get_link_i(self, i), level + 1);
  }
  return 0;
}

int32_t btree_node_print_graphviz(const node_t *node, FILE *ostream) {
  if (node == NULL || ostream == NULL) {
    return BadArgumentError;
  }

  uint32_t size = get_size(node);
  fprintf(ostream, "\"");
  btree_print_keys(node, ostream);
  fprintf(ostream, "\"\n");
  for (uint32_t i = 0; i < size + 1; i++) {
    if (get_link_i(node, i) != NULL) {
      fprintf(ostream, "\"");
      btree_print_keys(node, ostream);
      fprintf(ostream, "\"");

      fprintf(ostream, "->");

      fprintf(ostream, "\"");
      btree_print_keys(get_link_i(node, i), ostream);
      fprintf(ostream, "\"\n");
    }
  }

  for (uint32_t i = 0; i < size + 1; i++) {
    btree_node_print_graphviz(get_link_i(node, i), ostream);
  }

  return EXIT_SUCCESS;
}

int32_t btree_contains(const node_t *self, uint64_t key) {
  if (self == NULL) {
    return False;
  }

  for (uint32_t i = 0; i < get_size(self); i++) {
    if (key == get_key(self, i)) {
      return True;
    }
  }

  return False;
}
/*--------------------------------------------*/

/*----------| GETTERS |----------*/
node_t *get_root(const btree_t *self) {
  if (self == NULL) {
    return NULL;
  }

  return self->root;
}

int32_t get_leaf(const node_t *self) {
  if (self == NULL) {
    return False;
  }

  return self->leaf;
}

uint32_t get_size(const node_t *self) {
  if (self == NULL) {
    return 0;
  }

  return self->size;
}

uint64_t get_key(const node_t *self, uint32_t index) {
  if (self == NULL || index >= self->size) {
    return 0;
  }

  return self->key[index];
}

queue_t *get_qs(const node_t *self, uint32_t index) {
  if (self == NULL || index >= self->size) {
    return NULL;
  }

  return self->qs[index];
}

node_t *get_link_i(const node_t *self, uint32_t index) {
  if (self == NULL || index > self->size) {
    return 0;
  }
  /* Get link by index */
  return self->link[index];
}

node_t *get_link_k(const node_t *self, uint64_t key) {
  if (self == NULL) {
    return NULL;
  }

  uint32_t size = get_size(self);

  if (size == 0) {
    return NULL;
  }

  for (uint32_t i = 0; i < size; i++) {
    if (key < get_key(self, i)) {
      return get_link_i(self, i);
    }
  }
  /* Get "next" element */
  return get_link_i(self, size);
}

node_t *get_parent(const node_t *self) {
  if (self == NULL) {
    return NULL;
  }

  return self->parent;
}

uint32_t get_index_key(const node_t *self, uint64_t key) {
  if (self == NULL) {
    return 0;
  }

  for (uint32_t i = 0; i < get_size(self); i++) {
    if (key == get_key(self, i)) {
      return i;
    }
  }

  return 0;
}

uint32_t get_index_link(const node_t *self, const node_t *node) {
  if (self == NULL) {
    return 0;
  }

  for (uint32_t i = 0; i < get_size(self) + 1; i++) {
    if (node == get_link_i(self, i)) {
      return i;
    }
  }
  /* <self> == parent, <node> == child */
  /* Get index of <node> in <self> */
  return 0;
}
/*-------------------------------*/

/*----------| SETTERS |----------*/
int32_t set_root(btree_t *self, node_t *node) {
  if (self == NULL) {
    return BadArgumentError;
  }

  self->root = node;

  return EXIT_SUCCESS;
}

int32_t set_leaf(node_t *self, int32_t leaf) {
  if (self == NULL) {
    return BadArgumentError;
  }

  self->leaf = leaf;

  return EXIT_SUCCESS;
}

int32_t set_size(node_t *self, uint32_t size) {
  if (self == NULL) {
    return BadArgumentError;
  }

  self->size = size;

  return EXIT_SUCCESS;
}

int32_t set_key(node_t *self, uint64_t key, uint32_t index) {
  if (self == NULL) {
    return BadArgumentError;
  }

  self->key[index] = key;

  return EXIT_SUCCESS;
}

int32_t set_qs(node_t *self, queue_t *q, uint32_t index) {
  if (self == NULL) {
    return BadArgumentError;
  }

  self->qs[index] = q;

  return EXIT_SUCCESS;
}

int32_t set_link(node_t *self, node_t *link, uint32_t index) {
  if (self == NULL) {
    return BadArgumentError;
  }

  self->link[index] = link;

  return EXIT_SUCCESS;
}

int32_t set_parent(node_t *self, node_t *parent) {
  if (self == NULL) {
    return BadArgumentError;
  }

  self->parent = parent;

  return EXIT_SUCCESS;
}
/*-------------------------------*/
