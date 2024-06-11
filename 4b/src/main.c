#include <stdio.h>

#include "btree.h"
#include "dialog.h"
#include "errors.h"
#include "myio.h"

const char *msgs[] = {"1) Clean",
                      "2) Insert element with KEY and DATA",
                      "3) Remove element with KEY",
                      "4) Find element with KEY",
                      "5) Find min element",
                      "6) Find max element",
                      "7) Find floor",
                      "8) Find ceiling",
                      "9) Traverse",
                      "10) Print",
                      "11) Print using graphviz",
                      "12) TXT import from FILENAME",
                      "13) Profiling",
                      "14) Exit"};

int32_t (*menu[])(btree_t *) = {d_btree_clean,          d_btree_insert,
                                d_btree_remove,         d_btree_find,
                                d_btree_find_min,       d_btree_find_max,
                                d_btree_find_floor,     d_btree_find_ceiling,
                                d_btree_traverse,       d_btree_print,
                                d_btree_print_graphviz, d_btree_txt_import,
                                d_btree_profiling,      NULL};

int32_t check_menu(int64_t x) {
  return 1 <= x && (uint64_t)x <= sizeof(msgs) / sizeof(char *);
}

int32_t call_menu(btree_t *self) {
  if (self == NULL) {
    return BadArgumentError;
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

    int32_t code = EXIT_SUCCESS;
    if (menu[option - 1] == NULL || (code = menu[option - 1](self)) == EOF) {
      exit_code = True;
      break;
    }
    error_handling(code, stderr);
  }

  return EXIT_SUCCESS;
}

int32_t main(void) {
  btree_t *table = btree_construct();
  if (table == NULL) {
    error_handling(MemoryAllocationError, stderr);
    return MemoryAllocationError;
  }

  call_menu(table);
  btree_destruct(table);

  return EXIT_SUCCESS;
}
