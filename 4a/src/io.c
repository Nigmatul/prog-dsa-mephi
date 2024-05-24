#include "io.h"

int32_t d_bintree_clean(bintree_t *self) {
  if (self == NULL) {
    return EBADARG;
  }

  bintree_clean(self);

  return EXIT_SUCCESS;
}

int32_t d_bintree_insert(bintree_t *self) {
  if (self == NULL) {
    return EBADARG;
  }

  int64_t key = 0;
  if (fget_int(stdin, &key, "> Enter KEY: ", check) == EOF) {
    return EOF;
  }

  int64_t data = 0;
  if (fget_int(stdin, &data, "> Enter DATA: ", check) == EOF) {
    return EOF;
  }

  int32_t code = bintree_insert(self, (uint64_t)key, (uint64_t)data);
  if (code == EBADARG) {
    fprintf(stderr, "\n<ERROR> Bad argument passed\n");
  }

  if (code == EALLOC) {
    fprintf(stderr, "\n<ERROR> Couldn't allocate memory\n");
  }

  return code;
}

int32_t d_bintree_remove(bintree_t *self) {
  if (self == NULL) {
    return EBADARG;
  }

  int64_t key = 0;
  if (fget_int(stdin, &key, "> Enter KEY: ", check) == EOF) {
    return EOF;
  }

  int64_t index = 0;
  if (fget_int(stdin, &index, "> Enter INDEX: ", check) == EOF) {
    return EOF;
  }

  int32_t code = bintree_remove(self, (uint64_t)key, (uint64_t)index);
  if (code == EBADARG) {
    fprintf(stderr, "\n<ERROR> Bad argument passed\n");
  }

  if (code == ENFND) {
    fprintf(stderr, "\n<ERROR> Element not found\n");
  }

  return code;
}

int32_t d_bintree_find(bintree_t *self) {
  if (self == NULL) {
    return EBADARG;
  }

  int64_t key = 0;
  if (fget_int(stdin, &key, "> Enter KEY: ", check) == EOF) {
    return EOF;
  }

  int64_t index = 0;
  if (fget_int(stdin, &index, "> Enter INDEX: ", check) == EOF) {
    return EOF;
  }

  const node_t *found = bintree_find(self, key, index);
  if (found == NULL) {
    fprintf(stderr, "\n<ERROR> Element not found\n");
    return ENFND;
  }

  uint64_t r_data = (get_info(found) == NULL ? 0 : get_info(found)->data);

  printf("\n<------FOUND------>\n");
  printf("KEY - %lu\n", key);
  printf("DATA - %lu\n", r_data);
  printf("INDEX - %lu\n", index);
  printf("<------FOUND------>\n");

  return EXIT_SUCCESS;
}

int32_t d_bintree_findmin(bintree_t *self) {
  if (self == NULL) {
    return EBADARG;
  }

  const node_t *found = bintree_findmin(self);
  if (found == NULL) {
    fprintf(stderr, "\n<ERROR> Element not found\n");
    return ENFND;
  }

  uint64_t r_key = get_key(found);
  uint64_t r_data = (get_info(found) == NULL ? 0 : get_info(found)->data);

  printf("\n<------FOUND------>\n");
  printf("KEY - %lu\n", r_key);
  printf("DATA - %lu\n", r_data);
  printf("<------FOUND------>\n");

  return EXIT_SUCCESS;
}

int32_t d_bintree_findmax(bintree_t *self) {
  if (self == NULL) {
    return EBADARG;
  }

  const node_t *found = bintree_findmax(self);
  if (found == NULL) {
    fprintf(stderr, "\n<ERROR> Element not found\n");
    return ENFND;
  }

  uint64_t r_key = get_key(found);
  uint64_t r_data = (get_info(found) == NULL ? 0 : get_info(found)->data);

  printf("\n<------FOUND------>\n");
  printf("KEY - %lu\n", r_key);
  printf("DATA - %lu\n", r_data);
  printf("<------FOUND------>\n");

  return EXIT_SUCCESS;
}

int32_t d_bintree_find_ceiling(bintree_t *self) {
  if (self == NULL) {
    return EBADARG;
  }

  int64_t key = 0;
  if (fget_int(stdin, &key, "> Enter KEY: ", check) == EOF) {
    return EOF;
  }

  const node_t *found = bintree_find_ceiling(self, key);
  if (found == NULL) {
    fprintf(stderr, "\n<ERROR> Element not found\n");
    return ENFND;
  }

  uint64_t r_key = get_key(found);
  uint64_t r_data = (get_info(found) == NULL ? 0 : get_info(found)->data);

  printf("\n<------FOUND------>\n");
  printf("KEY - %lu\n", r_key);
  printf("DATA - %lu\n", r_data);
  printf("<------FOUND------>\n");

  return EXIT_SUCCESS;
}

int32_t d_bintree_find_floor(bintree_t *self) {
  if (self == NULL) {
    return EBADARG;
  }

  int64_t key = 0;
  if (fget_int(stdin, &key, "> Enter KEY: ", check) == EOF) {
    return EOF;
  }

  const node_t *found = bintree_find_floor(self, key);
  if (found == NULL) {
    fprintf(stderr, "\n<ERROR> Element not found\n");
    return ENFND;
  }

  uint64_t r_key = get_key(found);
  uint64_t r_data = (get_info(found) == NULL ? 0 : get_info(found)->data);

  printf("\n<------FOUND------>\n");
  printf("KEY - %lu\n", r_key);
  printf("DATA - %lu\n", r_data);
  printf("<------FOUND------>\n");

  return EXIT_SUCCESS;
}

int32_t d_bintree_print(bintree_t *self) {
  if (self == NULL) {
    return EBADARG;
  }

  int32_t code = bintree_print(self);
  if (code == EBADARG) {
    fprintf(stderr, "\n<ERROR> Bad argument passed\n");
  }

  return code;
}

int32_t d_bintree_print_at(bintree_t *self) {
  if (self == NULL) {
    return EBADARG;
  }

  int64_t key = 0;
  if (fget_int(stdin, &key, "> Enter KEY: ", check) == EOF) {
    return EOF;
  }

  node_t *ceiling = bintree_find_ceiling(self, key);
  if (ceiling == NULL) {
    fprintf(stderr, "<ERROR> There no elements higher that KEY: %lu", key);
    return EXIT_SUCCESS;
  }

  printf("\n<------FOUND------>\n");
  bintree_print_at(ceiling);
  printf("<------FOUND------>\n");

  return EXIT_SUCCESS;
}

int32_t d_bintree_print_graphviz(bintree_t *self) {
  if (self == NULL) {
    return EBADARG;
  }

  char *filename = readline(stdin, "> Enter FILENAME: ");
  if (filename == NULL) {
    return EOF;
  }

  int32_t code = bintree_print_graphviz(self, filename);
  if (code == EBADARG) {
    fprintf(stderr, "\n<ERROR> Bad argument passed\n");
  }

  if (code == EFOPEN) {
    fprintf(stderr, "\n<ERROR> File opening failure\n");
  }

  free(filename);

  return code;
}

int32_t d_bintree_txt_import(bintree_t *self) {
  if (self == NULL) {
    return EBADARG;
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
    bintree_clean(self);
  }

  int32_t code = bintree_txt_import(self, filename);
  if (code == EBADARG) {
    fprintf(stderr, "\n<ERROR> Bad argument passed\n");
  }

  if (code == EFOPEN) {
    fprintf(stderr, "\n<ERROR> File opening failure\n");
  }

  free(filename);

  return code;
}

int32_t d_bintree_txt_export(bintree_t *self) {
  if (self == NULL) {
    return EBADARG;
  }

  char *filename = readline(stdin, "> Enter FILENAME: ");
  if (filename == NULL) {
    return EOF;
  }

  int32_t code = bintree_txt_export(self, filename);
  if (code == EBADARG) {
    fprintf(stderr, "\n<ERROR> Bad argument passed\n");
  }

  if (code == EFOPEN) {
    fprintf(stderr, "\n<ERROR> File opening failure\n");
  }

  free(filename);

  return code;
}

int32_t d_bintree_bin_import(bintree_t *self) {
  if (self == NULL) {
    return EBADARG;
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
    bintree_clean(self);
  }

  int32_t code = bintree_bin_import(self, filename);
  if (code == EBADARG) {
    fprintf(stderr, "\n<ERROR> Bad argument passed\n");
  }

  if (code == EFOPEN) {
    fprintf(stderr, "\n<ERROR> File opening failure\n");
  }

  free(filename);

  return code;
}

int32_t d_bintree_bin_export(bintree_t *self) {
  if (self == NULL) {
    return EBADARG;
  }

  char *filename = readline(stdin, "> Enter FILENAME: ");
  if (filename == NULL) {
    return EOF;
  }

  int32_t code = bintree_bin_export(self, filename);
  if (code == EBADARG) {
    fprintf(stderr, "\n<ERROR> Bad argument passed\n");
  }

  if (code == EFOPEN) {
    fprintf(stderr, "\n<ERROR> File opening failure\n");
  }

  free(filename);

  return code;
}

int32_t d_bintree_profiling(bintree_t *self) {
  if (self == NULL) {
    return EBADARG;
  }

  int64_t flag = False;
  if (fget_int(stdin, &flag, "> Profile find()? [\"YES\" - 1]/[\"NO\" - 0]: ",
               check_bool) == EOF) {
    return EOF;
  }

  if (flag) {
    bintree_profiling_find(self);
  }

  flag = False;
  if (fget_int(stdin, &flag, "> Profile insert()? [\"YES\" - 1]/[\"NO\" - 0]: ",
               check_bool) == EOF) {
    return EOF;
  }

  if (flag) {
    bintree_profiling_insert(self);
  }

  flag = False;
  if (fget_int(stdin, &flag, "> Profile remove()? [\"YES\" - 1]/[\"NO\" - 0]: ",
               check_bool) == EOF) {
    return EOF;
  }

  if (flag) {
    bintree_profiling_remove(self);
  }

  flag = False;
  if (fget_int(stdin, &flag,
               "> Profile traverse()? [\"YES\" - 1]/[\"NO\" - 0]: ",
               check_bool) == EOF) {
    return EOF;
  }

  if (flag) {
    bintree_profiling_traverse(self);
  }

  return EXIT_SUCCESS;
}

int32_t d_bintree_extra_task(bintree_t *self) {
  if (self == NULL) {
    return EBADARG;
  }

  int64_t flag = False;
  if (fget_int(stdin, &flag,
               "> Do you want to create bin file? [\"YES\" - 1]/[\"NO\" - 0]: ",
               check_bool) == EOF) {
    return EOF;
  }

  char *filename = NULL;

  if (flag == True) {
    filename = readline(stdin, "> Enter FILENAME to create: ");
    if (filename == NULL) {
      return EOF;
    }

    bin_print(filename);
    free(filename);
    filename = NULL;
  }

  filename = readline(stdin, "> Enter FILENAME to read data for extra task: ");
  if (filename == NULL) {
    return EOF;
  }

  int32_t code = bintree_extra_task(self, filename);
  if (code == EBADARG) {
    fprintf(stderr, "\n<ERROR> Bad argument passed\n");
  }

  if (code == EFOPEN) {
    fprintf(stderr, "\n<ERROR> File opening failure\n");
  }

  free(filename);

  return code;
}
