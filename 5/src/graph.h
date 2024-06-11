#ifndef __graph_h
#define __graph_h

#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "bool.h"
#include "errors.h"
#include "mymath.h"
#include "queue.h"

#define COMMAND_LEN 27
#define HIDDEN ".tmp.dot"

typedef enum { Empty = 0, Busy, Deleted } state_t;

typedef struct vertice vertice_t;
typedef struct edge edge_t;
typedef struct graph graph_t;

/*----------| CONSTRUCTORS |----------*/
vertice_t *construct_vertice(uint64_t size);
edge_t *construct_edge(uint64_t size);
graph_t *construct_graph();
/*------------------------------------*/

/*----------| DESTRUCTORS |----------*/
int32_t destruct_vertice(vertice_t *self);
int32_t destruct_edge(edge_t *self);
int32_t destruct_graph(graph_t *self);
/*-----------------------------------*/

/*----------| CLEANERS |----------*/
int32_t clean_vertice(vertice_t *self);
int32_t clean_edge(edge_t *self);
int32_t clean_graph(graph_t *self);
/*--------------------------------*/

/*----------| MAIN FUNCTIONS |----------*/
int32_t insert_vertice(graph_t *self, const char *id, uint64_t port);
int32_t insert_edge(graph_t *self, const char *id_v1, const char *id_v2,
                    uint64_t id);
int32_t insert_allowed(graph_t *self, const char *id_v1, const char *id_v2,
                       uint64_t port, uint64_t id);

int32_t remove_vertice(graph_t *self, const char *id);
int32_t remove_edge(graph_t *self, const char *id_v1, const char *id_v2,
                    uint64_t id);
int32_t remove_allowed(graph_t *self, const char *id_v1, const char *id_v2,
                       uint64_t port, uint64_t id);

vertice_t *find_vertice(graph_t *self, const char *id);

int32_t print_graph(graph_t *self);
int32_t print_graph_graphviz(graph_t *self, const char *filename);
int32_t print_vertice_graphviz(vertice_t *self, FILE *ostream);
int32_t print_edges_graphviz(graph_t *self, vertice_t *v, FILE *ostream);

int32_t shortest_path(graph_t *self, const char *v1, const char *v2,
                      uint64_t port);
int32_t print_shortest_path(graph_t *self, vertice_t *v1, vertice_t *v2,
                            uint64_t index_v1, uint64_t index_v2,
                            vertice_t **paths);
int32_t bellman_ford(graph_t *self, uint64_t *distances, vertice_t **paths,
                     uint64_t port);
int32_t graph_relax(graph_t *self, vertice_t *v1, vertice_t *v2,
                    uint64_t *distances, vertice_t **paths);

int32_t graph_print_BFS(graph_t *self, vertice_t *v, uint64_t *distances,
                        vertice_t **paths, uint64_t port);

int32_t graph_traverse(graph_t *self, const char *id, uint64_t port,
                       uint64_t allowed);
int32_t graph_BFS_allowed(graph_t *self, vertice_t *v, uint64_t *distances,
                          int32_t *colors, uint64_t allowed);

int32_t graph_BFS(graph_t *self, vertice_t *v, uint64_t *distances,
                  int32_t *colors);

int32_t graph_special(graph_t *self);
/*--------------------------------------*/

/*----------| ADDITIONAL FUNCTIONS |----------*/
uint64_t hash(const char *key, uint64_t seed);
vertice_t *find_free_vertice(graph_t *self, const char *id);
int32_t rehash_vertices(graph_t *self);
/*--------------------------------------------*/

/*----------| GETTERS |----------*/
state_t get_state(const vertice_t *self);
char *get_id(const vertice_t *self);
uint64_t get_port(const vertice_t *self);
edge_t *get_head(const vertice_t *self);

uint64_t get_edge_id(const edge_t *self);
vertice_t *get_end(const edge_t *self);
uint64_t get_allowed_size(const edge_t *self);
uint64_t *get_allowed(const edge_t *self);
uint64_t get_allowed_i(const edge_t *self, uint64_t index);
edge_t *get_next(const edge_t *self);

uint64_t get_size(const graph_t *self);
uint64_t get_capacity(const graph_t *self);
vertice_t *get_vertices(const graph_t *self, uint64_t index);
uint64_t get_seed(graph_t *self);
/*-------------------------------*/

/*----------| SETTERS |----------*/
int32_t set_state(vertice_t *self, state_t state);
int32_t set_id(vertice_t *self, char *id);
int32_t set_port(vertice_t *self, uint64_t port);
int32_t set_head(vertice_t *self, edge_t *head);

int32_t set_edge_id(edge_t *self, uint64_t id);
int32_t set_end(edge_t *self, vertice_t *end);
int32_t set_allowed_size(edge_t *self, uint64_t size);
int32_t set_allowed(edge_t *self, uint64_t *allowed);
int32_t set_allowed_i(edge_t *self, uint64_t index, uint64_t port);
int32_t set_next(edge_t *self, edge_t *next);

int32_t set_size(graph_t *self, uint64_t size);
int32_t set_capacity(graph_t *self, uint64_t capacity);
int32_t set_vertices(graph_t *self, vertice_t *vertices);
int32_t set_seed(graph_t *self, uint64_t seed);
/*-------------------------------*/

#endif // __graph_h
