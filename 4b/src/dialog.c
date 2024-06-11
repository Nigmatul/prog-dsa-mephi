#include "dialog.h"

int32_t d_btree_clean(btree_t *self) {
  if (self == NULL) {
    return BadArgumentError;
  }

  int32_t code = btree_clean(self);

  return code;
}

int32_t d_btree_insert(btree_t *self) {
  if (self == NULL) {
    return BadArgumentError;
  }

  int64_t key = 0;
  if (fget_int(stdin, &key, "> Enter KEY: ", check_unsigned) == EOF) {
    return EOF;
  }

  char *data = NULL;
  if ((data = readline(stdin, "Enter DATA: ")) == NULL) {
    return EOF;
  }

  int32_t code = btree_insert(self, key, data);

  free(data);

  return code;
}

int32_t d_btree_remove(btree_t *self) {
  if (self == NULL) {
    return BadArgumentError;
  }

  int64_t key = 0;
  if (fget_int(stdin, &key, "> Enter KEY: ", check_unsigned) == EOF) {
    return EOF;
  }

  int32_t code = btree_remove(self, key);

  return code;
}

int32_t d_btree_find(btree_t *self) {
  if (self == NULL) {
    return BadArgumentError;
  }

  int64_t key = 0;
  if (fget_int(stdin, &key, "> Enter KEY: ", check_unsigned) == EOF) {
    return EOF;
  }

  const node_t *found = btree_find(self, key);
  if (found == NULL) {
    return NotFoundError;
  }

  uint32_t index = get_index_key(found, key);
  char *data = queue_peek(get_qs(found, index));

  printf("\n<------FOUND------>\n");
  printf("KEY - %lu\n", key);
  printf("DATA - %s\n", data);
  printf("<------FOUND------>\n");

  return EXIT_SUCCESS;
}

int32_t d_btree_find_min(btree_t *self) {
  if (self == NULL) {
    return BadArgumentError;
  }

  const node_t *found = btree_find_min(get_root(self));
  if (found == NULL) {
    return NotFoundError;
  }

  uint32_t index = 0;
  uint64_t key = get_key(found, index);
  char *data = queue_peek(get_qs(found, index));

  printf("\n<------FOUND------>\n");
  printf("KEY - %lu\n", key);
  printf("DATA - %s\n", data);
  printf("<------FOUND------>\n");

  return EXIT_SUCCESS;
}

int32_t d_btree_find_max(btree_t *self) {
  if (self == NULL) {
    return BadArgumentError;
  }

  const node_t *found = btree_find_max(get_root(self));
  if (found == NULL) {
    return NotFoundError;
  }

  uint32_t index = get_size(found) - 1;
  uint64_t key = get_key(found, index);
  char *data = queue_peek(get_qs(found, index));

  printf("\n<------FOUND------>\n");
  printf("KEY - %lu\n", key);
  printf("DATA - %s\n", data);
  printf("<------FOUND------>\n");

  return EXIT_SUCCESS;
}

int32_t d_btree_find_floor(btree_t *self) {
  if (self == NULL) {
    return BadArgumentError;
  }

  int64_t key = 0;
  if (fget_int(stdin, &key, "> Enter KEY: ", check_unsigned) == EOF) {
    return EOF;
  }

  uint64_t floor = btree_find_floor(self, key);
  const node_t *found = btree_find(self, floor);
  if (found == NULL) {
    return NotFoundError;
  }

  uint32_t index = get_index_key(found, floor);
  char *data = queue_peek(get_qs(found, index));

  printf("\n<------FOUND------>\n");
  printf("KEY - %lu\n", floor);
  printf("DATA - %s\n", data);
  printf("<------FOUND------>\n");

  return EXIT_SUCCESS;
}

int32_t d_btree_find_ceiling(btree_t *self) {
  if (self == NULL) {
    return BadArgumentError;
  }

  int64_t key = 0;
  if (fget_int(stdin, &key, "> Enter KEY: ", check_unsigned) == EOF) {
    return EOF;
  }

  uint64_t ceiling = btree_find_ceiling(self, key);
  const node_t *found = btree_find(self, ceiling);
  if (found == NULL) {
    return NotFoundError;
  }

  uint32_t index = get_index_key(found, ceiling);
  char *data = queue_peek(get_qs(found, index));

  printf("\n<------FOUND------>\n");
  printf("KEY - %lu\n", ceiling);
  printf("DATA - %s\n", data);
  printf("<------FOUND------>\n");

  return EXIT_SUCCESS;
}

int32_t d_btree_traverse(btree_t *self) {
  if (self == NULL) {
    return BadArgumentError;
  }

  int32_t code = btree_traverse(get_root(self));

  return code;
}

int32_t d_btree_print(btree_t *self) {
  if (self == NULL) {
    return BadArgumentError;
  }

  int32_t code = btree_print(self);

  return code;
}

int32_t d_btree_print_graphviz(btree_t *self) {
  if (self == NULL) {
    return BadArgumentError;
  }

  char *filename = readline(stdin, "> Enter FILENAME: ");
  if (filename == NULL) {
    return EOF;
  }

  int32_t code = btree_print_graphviz(self, filename);

  free(filename);

  return code;
}

int32_t d_btree_txt_import(btree_t *self) {
  if (self == NULL) {
    return BadArgumentError;
  }

  char *filename = readline(stdin, "> Enter FILENAME: ");
  if (filename == NULL) {
    return EOF;
  }

  int64_t cleanup = False;
  if (get_root(self) != NULL) {
    fget_int(stdin, &cleanup,
             "> Do you want to override tree? [\"YES\" - 1]/[\"NO\" - 0]: ",
             check_bool);
  }

  if (cleanup == True) {
    btree_clean(self);
  }

  int32_t code = btree_txt_import(self, filename);

  free(filename);

  return code;
}

int32_t d_btree_profiling(btree_t *self) {
  if (self == NULL) {
    return BadArgumentError;
  }

  int64_t flag = False;
  if (fget_int(stdin, &flag, "> Profile find()? [\"YES\" - 1]/[\"NO\" - 0]: ",
               check_bool) == EOF) {
    return EOF;
  }

  if (flag) {
    btree_profiling_find(self);
  }

  flag = False;
  if (fget_int(stdin, &flag, "> Profile insert()? [\"YES\" - 1]/[\"NO\" - 0]: ",
               check_bool) == EOF) {
    return EOF;
  }

  if (flag) {
    btree_profiling_insert(self);
  }

  flag = False;
  if (fget_int(stdin, &flag, "> Profile remove()? [\"YES\" - 1]/[\"NO\" - 0]: ",
               check_bool) == EOF) {
    return EOF;
  }

  if (flag) {
    btree_profiling_remove(self);
  }

  flag = False;
  if (fget_int(stdin, &flag,
               "> Profile traverse()? [\"YES\" - 1]/[\"NO\" - 0]: ",
               check_bool) == EOF) {
    return EOF;
  }

  if (flag) {
    btree_profiling_traverse(self);
  }

  return EXIT_SUCCESS;
}
