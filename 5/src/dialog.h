#ifndef __dialog_h
#define __dialog_h

#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>

#include "bool.h"
#include "errors.h"
#include "graph.h"
#include "myio.h"

int32_t d_clean_graph(graph_t *self);

int32_t d_insert_vertice(graph_t *self);
int32_t d_remove_vertice(graph_t *self);

int32_t d_insert_edge(graph_t *self);
int32_t d_remove_edge(graph_t *self);

int32_t d_insert_allowed(graph_t *self);
int32_t d_remove_allowed(graph_t *self);

int32_t d_change_port(graph_t *self);

int32_t d_print_graph(graph_t *self);
int32_t d_print_graph_graphviz(graph_t *self);

int32_t d_shortest_path(graph_t *self);
int32_t d_traverse_graph(graph_t *self);
int32_t d_special_graph(graph_t *self);
// int32_t d_txt_import_graph(graph_t *self);

#endif // __dialog_h
