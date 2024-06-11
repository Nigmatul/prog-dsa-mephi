#include <stdio.h>

#include "dialog.h"
#include "errors.h"
#include "graph.h"
#include "myio.h"

const char *msgs[] = {"1) Clean",          "2) Insert vertice",
                      "3) Insert edge",    "4) Remove vertice",
                      "5) Remove edge",    "6) Insert allowed",
                      "7) Remove allowed", "8) Change port",
                      "9) Print",          "10) Print using graphviz",
                      "11) Shortest path", "12) Traverse",
                      "13) Special",       "14) Exit"};

int32_t (*menu[])(graph_t *) = {d_clean_graph,    d_insert_vertice,
                                d_insert_edge,    d_remove_vertice,
                                d_remove_edge,    d_insert_allowed,
                                d_remove_allowed, d_change_port,
                                d_print_graph,    d_print_graph_graphviz,
                                d_shortest_path,  d_traverse_graph,
                                d_special_graph,  NULL};

int32_t check_menu(int64_t x) {
  return 1 <= x && (uint64_t)x <= sizeof(msgs) / sizeof(char *);
}

int32_t call_menu(graph_t *self) {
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
    error_handling(code, stdout);
  }

  return EXIT_SUCCESS;
}

int32_t main(void) {
  graph_t *graph = construct_graph();
  if (graph == NULL) {
    error_handling(MemoryAllocationError, stderr);
    return MemoryAllocationError;
  }

  call_menu(graph);
  destruct_graph(graph);

  return EXIT_SUCCESS;
}
