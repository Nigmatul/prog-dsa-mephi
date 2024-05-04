#include <stdio.h>

#include "additional.h"
#include "io.h"
#include "table.h"

const char *msgs[] = {"1) Clean",
                      "2) Insert element with KEY and DATA",
                      "3) Remove element with KEY",
                      "4) Find element with KEY",
                      "5) Print",
                      "6) Import table",
                      "7) Export table",
                      "8) Exit"};

int32_t (*menu[])(table_t *) = {
    d_table_clean, d_table_insert,    d_table_remove,    d_table_find,
    d_table_print, d_table_binimport, d_table_binexport, NULL};

int32_t check_menu(int64_t x) {
  return 1 <= x && (uint64_t)x <= sizeof(msgs) / sizeof(char *);
}

int32_t dialog(table_t *self) {
  if (self == NULL) {
    return EBADARG;
  }

  int32_t exit_code = False;
  while (!exit_code) {
    printf("\n<---------MENU--------->\n");
    for (uint64_t i = 0; i < sizeof(msgs) / sizeof(char *); i++) {
      printf("%s\n", msgs[i]);
    }

    int64_t option = 0;
    if (get_int(&option, "> Enter option: ", check_menu) == EOF) {
      exit_code = True;
      break;
    }

    if (menu[option - 1] == NULL || menu[option - 1](self) == EOF) {
      exit_code = True;
      break;
    }
  }

  return EXIT_SUCCESS;
}

int32_t main(void) {
  int64_t msize = 0;
  int64_t step = 0;
  if (get_int(&msize, "> Enter MSIZE: ", check_positive) == EOF) {
    return EOF;
  }

  if (get_int(&step, "> Enter STEP: ", check_positive) == EOF) {
    return EOF;
  }

  table_t *table = table_construct(msize, step);
  if (table == NULL) {
    fprintf(stderr, "\n<ERROR> Memory allocation failure\n");
    return EALLOC;
  }

  dialog(table);
  table_destruct(table);

  return EXIT_SUCCESS;
}
