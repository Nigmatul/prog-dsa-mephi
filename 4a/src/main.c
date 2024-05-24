#include <stdio.h>
#include <time.h>

#include "additional.h"
#include "bintree.h"
#include "io.h"

const char *msgs[] = {"1) Clean",
                      "2) Insert element with KEY and DATA",
                      "3) Remove element with KEY",
                      "4) Find element with KEY",
                      "5) Find min element",
                      "6) Find max element",
                      "7) Find ceiling for KEY",
                      "8) Find floor for KEY",
                      "9) Print tree",
                      "10) Print all elements above KEY",
                      "11) Print using graphviz",
                      "12) TXT import from FILENAME",
                      "13) TXT export in FILENAME",
                      "14) BIN import from FILENAME",
                      "15) BIN export in FILENAME",
                      "16) Profiling",
                      "17) Extra task",
                      "18) Exit"};

int32_t (*menu[])(bintree_t *) = {
    d_bintree_clean,        d_bintree_insert,         d_bintree_remove,
    d_bintree_find,         d_bintree_findmin,        d_bintree_findmax,
    d_bintree_find_ceiling, d_bintree_find_floor,     d_bintree_print,
    d_bintree_print_at,     d_bintree_print_graphviz, d_bintree_txt_import,
    d_bintree_txt_export,   d_bintree_bin_import,     d_bintree_bin_export,
    d_bintree_profiling,    d_bintree_extra_task,     NULL};

int32_t check_menu(int64_t x) {
  return 1 <= x && (uint64_t)x <= sizeof(msgs) / sizeof(char *);
}

int32_t dialog(bintree_t *self) {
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
    if (fget_int(stdin, &option, "> Enter option: ", check_menu) == EOF) {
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
  printf("%ld\n", CLOCKS_PER_SEC);
  bintree_t *table = bintree_construct();
  if (table == NULL) {
    fprintf(stderr, "\n<ERROR> Memory allocation failure\n");
    return EALLOC;
  }

  dialog(table);
  bintree_destruct(table);

  return EXIT_SUCCESS;
}
