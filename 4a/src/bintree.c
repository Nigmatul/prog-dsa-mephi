#include "bintree.h"

typedef struct bintree {
  node_t *root;
} bintree_t;

typedef struct node {
  uint64_t key;
  info_t *info;
  node_t *parent;
  node_t *left;
  node_t *right;
  node_t *pred;
  node_t *succ;
} node_t;

bintree_t *bintree_construct() {
  bintree_t *self = (bintree_t *)calloc(1, sizeof(bintree_t));
  if (self == NULL) {
    return NULL;
  }

  return self;
}

int32_t bintree_destruct(bintree_t *self) {
  if (self == NULL) {
    return EBADARG;
  }

  bintree_clean(self);
  free(self);

  return EXIT_SUCCESS;
}

int32_t bintree_clean(bintree_t *self) {
  if (self == NULL) {
    return EBADARG;
  }

  node_t *prev = NULL;
  node_t *curr = bintree_findmin(self);

  while (curr != NULL) {
    prev = curr;
    curr = get_succ(curr);
    clean_info(prev);
    free(prev);
  }

  set_root(self, NULL);

  return EXIT_SUCCESS;
}

int32_t bintree_insert(bintree_t *self, uint64_t key, uint64_t data) {
  if (self == NULL) {
    return EBADARG;
  }

  node_t *prev = NULL;
  node_t *curr = get_root(self);

  while (curr != NULL) {
    prev = curr;
    if (key < get_key(curr)) {
      curr = get_left(curr);
    } else {
      curr = get_right(curr);
    }
  }

  curr = (node_t *)calloc(1, sizeof(node_t));
  if (curr == NULL) {
    return EALLOC;
  }

  info_t *info = (info_t *)calloc(1, sizeof(info_t));
  if (info == NULL) {
    free(curr);
    return EALLOC;
  }
  info->data = data;

  set_key(curr, key);
  set_info(curr, info);

  set_parent(curr, prev);
  if (prev == NULL) {
    set_root(self, curr);
  } else if (key < get_key(prev)) {
    set_pred(curr, prev->pred);
    set_succ(curr, prev);
    set_pred(prev, curr);
    set_left(prev, curr);
    set_succ(get_pred(curr), curr);
  } else {
    set_pred(curr, prev);
    set_succ(curr, prev->succ);
    set_succ(prev, curr);
    set_right(prev, curr);
    set_pred(get_succ(curr), curr);
  }

  return EXIT_SUCCESS;
}

int32_t bintree_remove(bintree_t *self, uint64_t key, uint64_t index) {
  if (self == NULL) {
    return EBADARG;
  }

  node_t *target = NULL;
  node_t *helper = NULL;

  node_t *found = bintree_find(self, key, index);
  if (found == NULL) {
    return ENFND;
  }

  clean_info(found);

  if (get_left(found) == NULL || get_right(found) == NULL) {
    target = found;
  } else {
    target = get_succ(found);
  }

  if (get_left(target) != NULL) {
    helper = get_left(target);
  } else {
    helper = get_right(target);
  }

  if (helper != NULL) {
    set_parent(helper, get_parent(target));
  }

  if (get_parent(target) == NULL) {
    set_root(self, helper);
  } else if (target == get_left(get_parent(target))) {
    set_left(get_parent(target), helper);
  } else {
    set_right(get_parent(target), helper);
  }

  if (target != found) {
    set_key(found, get_key(target));
    set_info(found, get_info(target));
  }

  set_succ(get_pred(target), target->succ);
  set_pred(get_succ(target), target->pred);
  free(target);

  return EXIT_SUCCESS;
}

node_t *bintree_find(const bintree_t *self, uint64_t key, uint64_t index) {
  if (self == NULL) {
    return NULL;
  }

  uint64_t cnt = 0;
  node_t *node = get_root(self);

  while (node != NULL && (key != get_key(node) || index != cnt)) {
    if (key < get_key(node)) {
      node = get_left(node);
    } else {
      if (key == get_key(node)) {
        cnt++;
      }
      node = get_right(node);
    }
  }

  return node;
}

node_t *bintree_successor(const node_t *node) {
  if (node == NULL) {
    return NULL;
  }

  return get_succ(node);
}

node_t *bintree_predecessor(const node_t *node) {
  if (node == NULL) {
    return NULL;
  }

  return get_pred(node);
}

node_t *bintree_findmin(const bintree_t *self) {
  if (self == NULL) {
    return NULL;
  }

  node_t *prev = NULL;
  node_t *curr = get_root(self);

  while (curr != NULL) {
    prev = curr;
    curr = get_left(curr);
  }

  return prev;
}

node_t *bintree_findmax(const bintree_t *self) {
  if (self == NULL) {
    return NULL;
  }

  node_t *prev = NULL;
  node_t *curr = get_root(self);

  while (curr != NULL) {
    prev = curr;
    curr = get_right(curr);
  }

  return prev;
}

node_t *bintree_find_ceiling(const bintree_t *self, uint64_t key) {
  if (self == NULL) {
    return NULL;
  }

  node_t *result = NULL;
  node_t *node = get_root(self);

  while (node != NULL) {
    if (key < get_key(node)) {
      result = node;
      node = get_left(node);
    } else {
      node = get_right(node);
    }
  }

  return result;
}

node_t *bintree_find_floor(const bintree_t *self, uint64_t key) {
  if (self == NULL) {
    return NULL;
  }

  node_t *result = NULL;
  node_t *node = get_root(self);

  while (node != NULL) {
    if (key > get_key(node)) {
      result = node;
      node = get_right(node);
    } else {
      node = get_left(node);
    }
  }

  return result;
}

uint64_t bintree_find_index(const bintree_t *self, const node_t *node) {
  if (self == NULL || node == NULL) {
    return 0;
  }

  uint64_t key = get_key(node);
  uint64_t cnt = 0;
  node_t *found = get_root(self);

  while (found != node) {
    if (key >= get_key(found)) {
      if (key == get_key(found)) {
        cnt++;
      }
      found = get_right(found);
    } else {
      found = get_left(found);
    }
  }

  return cnt;
}

int32_t bintree_print(const bintree_t *self) {
  if (self == NULL) {
    return EBADARG;
  }

  node_t *root = get_root(self);

  if (root != NULL) {
    printf("%lu\n", get_key(root));
    bintree_subtree_print(root->left, 0, LEFT);
    bintree_subtree_print(root->right, 0, RIGHT);
  } else {
    printf("\nTree is empty ¯\\_(^-^)_/¯\n");
  }

  return EXIT_SUCCESS;
}

int32_t bintree_subtree_print(const node_t *node, uint32_t level,
                              uint8_t side) {

  static uint8_t flags[MAX_LEVELS] = {0};

  node_t *par = get_parent(node);
  if (side == LEFT && get_right(par) == NULL) {
    flags[level] = !side;
  } else {
    flags[level] = side;
  }

  if (node == NULL)
    return EXIT_SUCCESS;

  uint32_t i;
  for (i = 0; i < level; i++) {
    printf("%s", flags[i] ? "    " : "│   ");
  }

  if (i <= level) {
    printf("%s", flags[i] ? "└── " : "├── ");
  }

  printf("%lu\n", get_key(node));

  bintree_subtree_print(node->left, level + 1, LEFT);
  bintree_subtree_print(node->right, level + 1, RIGHT);

  return EXIT_SUCCESS;
}

int32_t bintree_print_at(const node_t *node) {
  if (node == NULL) {
    return EBADARG;
  }

  uint32_t i = 0;
  const node_t *curr = node;

  while (curr != NULL) {
    printf((i + 1 == ELEMS_IN_LINE ? "%lu\n" : "%lu "), get_key(curr));
    curr = get_succ(curr);
    i = (i + 1) % ELEMS_IN_LINE;
  }
  printf("\n");

  return EXIT_SUCCESS;
}

int32_t bintree_print_graphviz(const bintree_t *self, const char *filename) {
  if (self == NULL || filename == NULL) {
    return EBADARG;
  }

  FILE *ostream = fopen(HIDDEN, "w");
  if (ostream == NULL) {
    return EFOPEN;
  }

  node_t *root = get_root(self);

  fprintf(ostream, "digraph {\n");
  fprintf(ostream, "\trankdir=\"TB\"\n");

  bintree_node_print_graphviz(self, root, ostream);
  bintree_thread_print_graphviz(self, ostream);

  fprintf(ostream, "}\n");
  fclose(ostream);

  char *command = calloc(COMMAND_LEN + strlen(filename) + 1, sizeof(char));
  sprintf(command, "dot -T png " HIDDEN " -o %s.png", filename);

  int32_t code = system(command);
  if (code != EXIT_SUCCESS) {
    fprintf(stderr, "<ERROR> Command failed or returned non-zero: %d", code);
  }

  free(command);

  return code;
}

int32_t bintree_node_print_graphviz(const bintree_t *self, const node_t *node,
                                    FILE *ostream) {

  if (self == NULL || node == NULL || ostream == NULL) {
    return EBADARG;
  }

  uint64_t c = bintree_find_index(self, node);
  node_t *l = get_left(node);
  node_t *r = get_right(node);

  if (l != NULL) {
    uint64_t i = bintree_find_index(self, l);
    fprintf(ostream, "\te%luv%lu->e%luv%lu\n", get_key(node), c, get_key(l), i);
  }

  if (r != NULL) {
    uint64_t i = bintree_find_index(self, r);
    fprintf(ostream, "\te%luv%lu->e%luv%lu\n", get_key(node), c, get_key(r), i);
  }

  bintree_node_print_graphviz(self, l, ostream);
  bintree_node_print_graphviz(self, r, ostream);

  return EXIT_SUCCESS;
}

int32_t bintree_thread_print_graphviz(const bintree_t *self, FILE *ostream) {
  if (self == NULL || ostream == NULL) {
    return EBADARG;
  }

  node_t *node = bintree_findmin(self);
  while (node != NULL) {
    // node_t *pred = get_pred(node);
    node_t *succ = get_succ(node);
    uint64_t c = bintree_find_index(self, node);
    // uint64_t p = bintree_find_index(self, pred);
    uint64_t s = bintree_find_index(self, succ);
    /*
        if (pred != NULL) {
          fprintf(ostream,
                  "\te%luv%lu->e%luv%lu [color=\"orange\",
       style=\"dotted\"];\n", get_key(node), c, get_key(pred), p);
        }
    */
    if (succ != NULL) {
      fprintf(ostream,
              "\te%luv%lu->e%luv%lu [color=\"orange\", style=\"dotted\", "
              "dir=\"both\"];\n",
              get_key(node), c, get_key(succ), s);
    }

    node = get_succ(node);
  }

  return EXIT_SUCCESS;
}

int32_t bintree_txt_import(bintree_t *self, const char *filename) {
  if (self == NULL || filename == NULL) {
    return EBADARG;
  }

  FILE *istream = fopen(filename, "r");
  if (istream == NULL) {
    return EFOPEN;
  }

  int32_t code = EXIT_SUCCESS;
  char *lkey = NULL;
  char *ldata = NULL;

  uint64_t key = 0;
  uint64_t data = 0;
  while ((lkey = readline(istream, NULL)) != NULL &&
         (ldata = readline(istream, NULL)) != NULL) {

    if (check_line(lkey, PATTERN) == EXIT_SUCCESS &&
        check_line(ldata, PATTERN) == EXIT_SUCCESS) {

      sscanf(lkey, "%lu", &key);
      sscanf(ldata, "%lu", &data);
      code = bintree_insert(self, key, data);
    }

    free(lkey);
    free(ldata);

    if (code == EALLOC) {
      fprintf(stderr, "\n<ERROR> Couldn't allocate memory\n");
      break;
    }
  }

  fclose(istream);

  return code;
}

int32_t bintree_txt_export(const bintree_t *self, const char *filename) {
  if (self == NULL || filename == NULL) {
    return EBADARG;
  }

  FILE *ostream = fopen(filename, "w");
  if (ostream == NULL) {
    return EFOPEN;
  }

  node_t *stopper_left = get_root(self);
  node_t *stopper_right = get_root(self);
  node_t *curr = get_root(self);

  uint64_t key = get_key(curr);
  uint64_t data = get_data(curr);

  fprintf(ostream, "%lu\n%lu\n", key, data);
  while (curr != NULL) {
    if (get_left(curr) != NULL && get_left(curr) != stopper_left &&
        get_right(curr) != stopper_right) {

      key = get_key(get_left(curr));
      data = get_data(get_left(curr));

      fprintf(ostream, "%lu\n%lu\n", key, data);
      curr = curr->left;
    } else if (curr->right != NULL && curr->right != stopper_right) {
      key = get_key(get_right(curr));
      data = get_data(get_right(curr));

      fprintf(ostream, "%lu\n%lu\n", key, data);
      curr = curr->right;
    } else {
      if (curr == get_left(get_parent(curr))) {
        stopper_left = curr;
      } else {
        stopper_right = curr;
      }
      curr = curr->parent;
    }
  }

  fclose(ostream);

  return EXIT_SUCCESS;
}

int32_t bintree_bin_import(bintree_t *self, const char *filename) {
  if (self == NULL || filename == NULL) {
    return EBADARG;
  }

  FILE *istream = fopen(filename, "rb");
  if (istream == NULL) {
    return EFOPEN;
  }

  char flag[5] = "";
  fread(flag, sizeof(char), strlen(BINFORMAT), istream);

  if (strcmp(BINFORMAT, flag) != EXIT_SUCCESS) {
    fclose(istream);
    return EFOPEN;
  }

  int32_t code = EXIT_SUCCESS;
  uint64_t key = 0;
  uint64_t data = 0;

  while (fread(&key, sizeof(uint64_t), 1, istream) == 1 &&
         fread(&data, sizeof(uint64_t), 1, istream) == 1) {

    code = bintree_insert(self, key, data);
    if (code == EALLOC) {
      fprintf(stderr, "\n<ERROR> Couldn't allocate memory\n");
      break;
    }
  }

  fclose(istream);

  return code;
}

int32_t bintree_bin_export(const bintree_t *self, const char *filename) {
  if (self == NULL || filename == NULL) {
    return EBADARG;
  }

  FILE *ostream = fopen(filename, "wb");
  if (ostream == NULL) {
    return EFOPEN;
  }

  fwrite(BINFORMAT, sizeof(char), strlen(BINFORMAT), ostream);

  node_t *stopper_left = get_root(self);
  node_t *stopper_right = get_root(self);
  node_t *curr = get_root(self);

  uint64_t key = get_key(curr);
  uint64_t data = get_data(curr);

  fwrite(&key, sizeof(uint64_t), 1, ostream);
  fwrite(&data, sizeof(uint64_t), 1, ostream);
  while (curr != NULL) {
    if (get_left(curr) != NULL && get_left(curr) != stopper_left &&
        get_right(curr) != stopper_right) {

      key = get_key(get_left(curr));
      data = get_data(get_left(curr));

      fwrite(&key, sizeof(uint64_t), 1, ostream);
      fwrite(&data, sizeof(uint64_t), 1, ostream);
      curr = curr->left;
    } else if (curr->right != NULL && curr->right != stopper_right) {
      key = get_key(get_right(curr));
      data = get_data(get_right(curr));

      fwrite(&key, sizeof(uint64_t), 1, ostream);
      fwrite(&data, sizeof(uint64_t), 1, ostream);
      curr = curr->right;
    } else {
      if (curr == get_left(get_parent(curr))) {
        stopper_left = curr;
      } else {
        stopper_right = curr;
      }
      curr = curr->parent;
    }
  }

  fclose(ostream);

  return EXIT_SUCCESS;
}

int32_t bintree_profiling_find(bintree_t *self) {
  if (self == NULL) {
    return EBADARG;
  }

  FILE *ostream = fopen("profiling_find.txt", "w");
  if (ostream == NULL) {
    return EFOPEN;
  }

  srand(time(0));
  uint64_t avg = 0;

  for (uint64_t i = 10000; i <= BOARDER; i += 10000) {
    uint64_t total = 0;
    uint64_t max = 0;
    uint64_t min = UINT64_MAX;

    for (uint64_t j = 0; j < ROUNDS; j++) {
      bintree_clean(self);

      for (uint64_t k = 0; k < i; k++) {
        uint64_t key = rand();
        bintree_insert(self, key, 0);
      }

      uint64_t randoms[LOAD];
      for (uint64_t k = 0; k < LOAD; k++) {
        randoms[k] = rand();
      }

      clock_t start, diff;
      uint64_t time = 0;
      start = clock();
      for (uint64_t k = 0; k < LOAD; k++) {
        bintree_find(self, randoms[k], 0);
      }
      diff = clock() - start;
      time = diff * 1000000 / CLOCKS_PER_SEC; // microseconds
      max = MAX(time, max);
      min = MIN(time, min);
      total += time;
    }

    avg = (i == 0 ? 0 : total / ROUNDS);
    fprintf(ostream, "%lu\n", avg);
    printf("Done %lu!\n", i);
  }

  fclose(ostream);

  return EXIT_SUCCESS;
}

int32_t bintree_profiling_insert(bintree_t *self) {
  if (self == NULL) {
    return EBADARG;
  }

  FILE *ostream = fopen("profiling_insert.txt", "w");
  if (ostream == NULL) {
    return EFOPEN;
  }

  srand(time(0));
  uint64_t avg = 0;

  for (uint64_t i = 10000; i <= BOARDER; i += 10000) {
    uint64_t total = 0;
    uint64_t max = 0;
    uint64_t min = UINT64_MAX;

    for (uint64_t j = 0; j < ROUNDS; j++) {
      bintree_clean(self);

      for (uint64_t k = 0; k < i; k++) {
        uint64_t key = rand();
        bintree_insert(self, key, 0);
      }

      uint64_t randoms[LOAD];
      for (uint64_t k = 0; k < LOAD; k++) {
        randoms[k] = rand();
      }

      clock_t start, diff;
      uint64_t time = 0;
      start = clock();
      for (uint64_t k = 0; k < LOAD; k++) {
        bintree_insert(self, randoms[k], 0);
      }
      diff = clock() - start;
      time = diff * 1000000 / CLOCKS_PER_SEC; // microseconds
      max = MAX(time, max);
      min = MIN(time, min);
      total += time;
    }

    avg = (i == 0 ? 0 : total / ROUNDS);
    fprintf(ostream, "%lu\n", avg);
    printf("Done %lu!\n", i);
  }

  fclose(ostream);

  return EXIT_SUCCESS;
}

int32_t bintree_profiling_remove(bintree_t *self) {
  if (self == NULL) {
    return EBADARG;
  }

  FILE *ostream = fopen("profiling_remove.txt", "w");
  if (ostream == NULL) {
    return EFOPEN;
  }

  srand(time(0));
  uint64_t avg = 0;

  for (uint64_t i = 10000; i <= BOARDER; i += 10000) {
    uint64_t total = 0;
    uint64_t max = 0;
    uint64_t min = UINT64_MAX;

    for (uint64_t j = 0; j < ROUNDS; j++) {
      bintree_clean(self);

      for (uint64_t k = 0; k < i; k++) {
        uint64_t key = rand();
        bintree_insert(self, key, 0);
      }

      uint64_t randoms[LOAD];
      for (uint64_t k = 0; k < LOAD; k++) {
        randoms[k] = rand();
      }

      clock_t start, diff;
      uint64_t time = 0;
      start = clock();
      for (uint64_t k = 0; k < LOAD; k++) {
        bintree_remove(self, randoms[k], 0);
      }
      diff = clock() - start;
      time = diff * 1000000 / CLOCKS_PER_SEC; // microseconds
      max = MAX(time, max);
      min = MIN(time, min);
      total += time;
    }

    avg = (i == 0 ? 0 : total / ROUNDS);
    fprintf(ostream, "%lu\n", avg);
    printf("Done %lu!\n", i);
  }

  fclose(ostream);

  return EXIT_SUCCESS;
}

int32_t bintree_profiling_traverse(bintree_t *self) {
  if (self == NULL) {
    return EBADARG;
  }

  FILE *ostream = fopen("profiling_traverse.txt", "w");
  if (ostream == NULL) {
    return EFOPEN;
  }

  srand(time(0));
  uint64_t avg = 0;

  for (uint64_t i = 10000; i < BOARDER; i += 10000) {
    uint64_t total = 0;
    uint64_t max = 0;
    uint64_t min = UINT64_MAX;

    for (uint64_t j = 0; j < ROUNDS; j++) {
      bintree_clean(self);

      for (uint64_t k = 0; k < i; k++) {
        uint64_t key = rand();
        bintree_insert(self, key, 0);
      }

      node_t *node = bintree_findmin(self);

      clock_t start, diff;
      uint64_t time = 0;
      start = clock();
      for (uint64_t k = 0; k < LOAD; k++) {
        while (node != NULL) {
          node = get_succ(node);
        }
      }
      diff = clock() - start;
      time = diff * 1000000 / CLOCKS_PER_SEC;
      max = MAX(time, max);
      min = MIN(time, min);
      total += time;
    }

    avg = (i == 0 ? 0 : total / ROUNDS);
    fprintf(ostream, "%lu\n", avg);
    printf("Done %lu!\n", i);
  }

  fclose(ostream);

  return EXIT_SUCCESS;
}

int32_t bintree_extra_task(bintree_t *self, const char *filename) {
  if (self == NULL || filename == NULL) {
    return EBADARG;
  }

  FILE *istream = fopen(filename, "rb");
  if (istream == NULL) {
    return EFOPEN;
  }

  char flag[5] = "";
  fread(flag, sizeof(char), strlen(BINFORMAT), istream);

  if (strcmp(BINFORMAT, flag) != EXIT_SUCCESS) {
    fclose(istream);
    return EFOPEN;
  }

  bintree_clean(self);

  int32_t code = EXIT_SUCCESS;
  uint64_t key = 0;

  while (fread(&key, sizeof(uint64_t), 1, istream) == 1) {
    node_t *found = bintree_find(self, key, 0);
    if (found == NULL) {
      code = bintree_insert(self, key, 1);
    } else {
      get_info(found)->data++;
    }

    if (code == EALLOC) {
      fprintf(stderr, "\n<ERROR> Couldn't allocate memory\n");
      break;
    }
  }

  fclose(istream);

  return code;
}

/*----------| CLEANERS |----------*/
int32_t clean_info(node_t *self) {
  if (self == NULL) {
    return EBADARG;
  }

  if (self->info != NULL) {
    free(self->info);
    self->info = NULL;
  }

  return EXIT_SUCCESS;
}
/*--------------------------------*/

/*----------| GETTERS |----------*/
node_t *get_root(const bintree_t *self) {
  if (self == NULL) {
    return NULL;
  }

  return self->root;
}

uint64_t get_key(const node_t *self) {
  if (self == NULL) {
    return 0;
  }
  return self->key;
}

info_t *get_info(const node_t *self) {
  if (self == NULL) {
    return NULL;
  }

  return self->info;
}

uint64_t get_data(const node_t *self) {
  if (self == NULL || self->info == NULL) {
    return 0;
  }

  return self->info->data;
}

node_t *get_parent(const node_t *self) {
  if (self == NULL) {
    return NULL;
  }

  return self->parent;
}

node_t *get_left(const node_t *self) {
  if (self == NULL) {
    return NULL;
  }
  return self->left;
}

node_t *get_right(const node_t *self) {
  if (self == NULL) {
    return NULL;
  }

  return self->right;
}

node_t *get_pred(const node_t *self) {
  if (self == NULL) {
    return NULL;
  }

  return self->pred;
}

node_t *get_succ(const node_t *self) {
  if (self == NULL) {
    return NULL;
  }

  return self->succ;
}
/*-------------------------------*/

/*----------| SETTERS |----------*/
int32_t set_root(bintree_t *self, node_t *node) {
  if (self == NULL) {
    return EBADARG;
  }

  self->root = node;

  return EXIT_SUCCESS;
}

int32_t set_key(node_t *self, uint64_t key) {
  if (self == NULL) {
    return EBADARG;
  }

  self->key = key;

  return EXIT_SUCCESS;
}

int32_t set_info(node_t *self, info_t *info) {
  if (self == NULL) {
    return EBADARG;
  }

  self->info = info;

  return EXIT_SUCCESS;
}

int32_t set_data(node_t *self, uint64_t data) {
  if (self == NULL || self->info == NULL) {
    return EBADARG;
  }

  self->info->data = data;

  return EXIT_SUCCESS;
}

int32_t set_parent(node_t *self, node_t *parent) {
  if (self == NULL) {
    return EBADARG;
  }

  self->parent = parent;

  return EXIT_SUCCESS;
}

int32_t set_left(node_t *self, node_t *left) {
  if (self == NULL) {
    return EBADARG;
  }

  self->left = left;

  return EXIT_SUCCESS;
}

int32_t set_right(node_t *self, node_t *right) {
  if (self == NULL) {
    return EBADARG;
  }

  self->right = right;

  return EXIT_SUCCESS;
}

int32_t set_pred(node_t *self, node_t *pred) {
  if (self == NULL) {
    return EBADARG;
  }

  self->pred = pred;

  return EXIT_SUCCESS;
}

int32_t set_succ(node_t *self, node_t *succ) {
  if (self == NULL) {
    return EBADARG;
  }

  self->succ = succ;

  return EXIT_SUCCESS;
}
/*-------------------------------*/
