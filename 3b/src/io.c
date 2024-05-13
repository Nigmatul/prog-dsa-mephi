#include "io.h"

int32_t d_table_clean(table_t *self) {
  if (self == NULL) {
    return EBADARG;
  }

  table_clean(self);

  return EXIT_SUCCESS;
}

int32_t d_table_insert(table_t *self) {
  if (self == NULL) {
    return EBADARG;
  }

  char *key = readline("> Enter KEY: ", stdin);
  if (key == NULL) {
    return EOF;
  }

  uint64_t data = 0;
  if (get_int((int64_t *)&data, "> Enter DATA: ", check_positive) == EOF) {
    free(key);
    return EOF;
  }

  int32_t code = table_insert(self, key, data);
  if (code == EBADARG) {
    fprintf(stderr, "\n<ERROR> Bad argument passed\n");
  }

  if (code == EDUP) {
    fprintf(stderr, "\n<ERROR> Inserting duplicate\n");
  }

  if (code == EALLOC) {
    fprintf(stderr, "\n<ERROR> Couldn't allocate memory\n");
  }

  if (code == EOVFL) {
    fprintf(stderr, "\n<ERROR> Not enough space to insert element\n");
  }

  free(key);

  return code;
}

int32_t d_table_remove(table_t *self) {
  if (self == NULL) {
    return EBADARG;
  }

  char *key = readline("> Enter KEY: ", stdin);
  if (key == NULL) {
    return EOF;
  }

  int32_t code = table_remove(self, key);
  if (code == EBADARG) {
    fprintf(stderr, "\n<ERROR> Bad argument passed\n");
  }

  if (code == ENFND) {
    fprintf(stderr, "\n<ERROR> Element not found\n");
  }

  free(key);

  return code;
}

int32_t d_table_find(table_t *self) {
  if (self == NULL) {
    return EBADARG;
  }

  char *key = readline("> Enter KEY: ", stdin);
  if (key == NULL) {
    return EOF;
  }

  const keyspace_t *found = table_find(self, key);
  if (found == NULL) {
    fprintf(stderr, "\n<ERROR> Element not found\n");
    return ENFND;
  }

  printf("\n<------FOUND------>\n");
  keyspace_print(found);
  printf("<------FOUND------>\n");

  free(key);

  return EXIT_SUCCESS;
}

int32_t d_table_print(table_t *self) {
  if (self == NULL) {
    return EBADARG;
  }

  int32_t code = table_print(self);
  if (code == EBADARG) {
    fprintf(stderr, "\n<ERROR> Bad argument passed\n");
  }

  return code;
}

int32_t d_table_binimport(table_t *self) {
  if (self == NULL) {
    return EBADARG;
  }

  char *filename = readline("> Enter FILENAME: ", stdin);
  if (filename == NULL) {
    return EOF;
  }

  int32_t code = table_binimport(self, filename);
  if (code == EBADARG) {
    fprintf(stderr, "\n<ERROR> Bad argument passed\n");
  }

  if (code == EFOPEN) {
    fprintf(stderr, "\n<ERROR> File opening failure\n");
  }

  free(filename);

  return EXIT_SUCCESS;
}

int32_t d_table_binexport(table_t *self) {
  if (self == NULL) {
    return EBADARG;
  }

  char *filename = readline("> Enter FILENAME: ", stdin);
  if (filename == NULL) {
    return EOF;
  }

  int32_t code = table_binexport(self, filename);
  if (code == EBADARG) {
    fprintf(stderr, "\n<ERROR> Bad argument passed\n");
  }

  if (code == EFOPEN) {
    fprintf(stderr, "\n<ERROR> File opening failure\n");
  }

  free(filename);

  return EXIT_SUCCESS;
}
