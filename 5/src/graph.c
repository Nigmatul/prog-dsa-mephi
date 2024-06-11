#include "graph.h"

typedef struct vertice {
  state_t state;
  char *id;
  uint64_t port;
  edge_t *head;
} vertice_t;

typedef struct edge {
  uint64_t id;
  vertice_t *end;
  uint64_t size;
  uint64_t *allowed;
  struct edge *next;
} edge_t;

typedef struct graph {
  uint64_t size;
  uint64_t capacity;
  vertice_t *vertices;

  uint64_t seed;
} graph_t;

enum { WHITE = 0, GREY, BLACK };

/*----------| CONSTRUCTORS |----------*/
vertice_t *construct_vertice(uint64_t size) {
  return (vertice_t *)calloc(size, sizeof(vertice_t));
}
edge_t *construct_edge(uint64_t size) {
  return (edge_t *)calloc(size, sizeof(edge_t));
}

graph_t *construct_graph() {
  graph_t *self = (graph_t *)calloc(1, sizeof(graph_t));
  if (self == NULL) {
    return NULL;
  }

  set_seed(self, time(0));
  return self;
}
/*------------------------------------*/

/*----------| DESTRUCTORS |----------*/
int32_t destruct_edge(edge_t *self) {
  if (self == NULL) {
    return BadArgumentError;
  }

  clean_edge(self);
  free(self);

  return EXIT_SUCCESS;
}

int32_t destruct_graph(graph_t *self) {
  if (self == NULL) {
    return BadArgumentError;
  }

  clean_graph(self);
  free(self);

  return EXIT_SUCCESS;
}
/*-----------------------------------*/

/*----------| CLEANERS |----------*/
int32_t clean_vertice(vertice_t *self) {
  if (self == NULL) {
    return BadArgumentError;
  }

  set_state(self, Empty);

  if (get_id(self) != NULL) {
    free(get_id(self));
  }
  set_id(self, NULL);

  set_port(self, 0);

  edge_t *prev = NULL;
  edge_t *curr = get_head(self);
  while (curr != NULL) {
    prev = curr;
    curr = get_next(curr);
    destruct_edge(prev);
  }

  set_head(self, NULL);

  return EXIT_SUCCESS;
}

int32_t clean_edge(edge_t *self) {
  if (self == NULL) {
    return BadArgumentError;
  }

  set_end(self, NULL);
  set_allowed_size(self, 0);

  if (get_allowed(self) != NULL) {
    free(get_allowed(self));
  }
  set_allowed(self, NULL);

  set_next(self, NULL);

  return EXIT_SUCCESS;
}

int32_t clean_graph(graph_t *self) {
  if (self == NULL) {
    return BadArgumentError;
  }

  for (uint64_t i = 0; i < get_capacity(self); i++) {
    clean_vertice(get_vertices(self, i));
  }

  set_size(self, 0);
  set_capacity(self, 0);
  if (self->vertices != NULL) {
    free(self->vertices);
  }

  set_vertices(self, NULL);

  return EXIT_SUCCESS;
}
/*--------------------------------*/

/*----------| MAIN FUNCTIONS |----------*/
int32_t insert_vertice(graph_t *self, const char *id, uint64_t port) {
  if (self == NULL || id == NULL) {
    return BadArgumentError;
  }

  if (get_size(self) == get_capacity(self)) {
    if (rehash_vertices(self) == MemoryAllocationError) {
      return OverflowError;
    }
  }

  vertice_t *v = find_vertice(self, id);
  if (v != NULL) {
    return DuplicateError;
  }

  v = find_free_vertice(self, id);

  char *id_copy = strdup(id);
  if (id_copy == NULL) {
    return MemoryAllocationError;
  }

  set_state(v, Busy);
  set_id(v, id_copy);
  set_port(v, port);
  set_size(self, get_size(self) + 1);

  return EXIT_SUCCESS;
}

int32_t insert_edge(graph_t *self, const char *id_v1, const char *id_v2,
                    uint64_t id) {
  if (self == NULL || id_v1 == NULL || id_v2 == NULL) {
    return BadArgumentError;
  }

  vertice_t *v1 = find_vertice(self, id_v1);
  if (v1 == NULL) {
    return NotFoundError;
  }

  vertice_t *v2 = find_vertice(self, id_v2);
  if (v2 == NULL) {
    return NotFoundError;
  }

  edge_t *curr = get_head(v1);
  while (curr != NULL && (get_end(curr) != v2 || id != get_edge_id(curr))) {
    curr = get_next(curr);
  }

  if (curr != NULL) {
    return DuplicateError;
  }

  edge_t *edge_from_v1 = construct_edge(1);
  if (edge_from_v1 == NULL) {
    return MemoryAllocationError;
  }

  edge_t *edge_from_v2 = construct_edge(1);
  if (edge_from_v2 == NULL) {
    destruct_edge(edge_from_v2);
    return MemoryAllocationError;
  }

  set_edge_id(edge_from_v1, id);
  set_edge_id(edge_from_v2, id);

  set_end(edge_from_v1, v2);
  set_next(edge_from_v1, get_head(v1));
  set_head(v1, edge_from_v1);

  set_end(edge_from_v2, v1);
  set_next(edge_from_v2, get_head(v2));
  set_head(v2, edge_from_v2);

  return EXIT_SUCCESS;
}

int32_t insert_allowed(graph_t *self, const char *id_v1, const char *id_v2,
                       uint64_t port, uint64_t id) {

  if (self == NULL || id_v1 == NULL || id_v2 == NULL) {
    return BadArgumentError;
  }

  vertice_t *v1 = find_vertice(self, id_v1);
  if (v1 == NULL) {
    return NotFoundError;
  }

  vertice_t *v2 = find_vertice(self, id_v2);
  if (v2 == NULL) {
    return NotFoundError;
  }

  edge_t *curr_v1 = get_head(v1);
  while (curr_v1 != NULL &&
         (get_end(curr_v1) != v2 || id != get_edge_id(curr_v1))) {
    curr_v1 = get_next(curr_v1);
  }

  edge_t *curr_v2 = get_head(v2);
  while (curr_v2 != NULL &&
         (get_end(curr_v2) != v1 || id != get_edge_id(curr_v2))) {
    curr_v2 = get_next(curr_v2);
  }

  if (curr_v1 == NULL || curr_v2 == NULL) {
    return NotFoundError;
  }

  for (uint64_t i = 0; i < get_allowed_size(curr_v1); i++) {
    if (get_allowed_i(curr_v1, i) == port) {
      return DuplicateError;
    }
  }

  uint64_t size_v1 = get_allowed_size(curr_v1);
  uint64_t *allowed_v1 = get_allowed(curr_v1);
  if (allowed_v1 == NULL) {
    allowed_v1 = calloc(1, sizeof(uint64_t));
  } else {
    allowed_v1 = realloc(allowed_v1, (size_v1 + 1) * sizeof(uint64_t));
  }

  if (allowed_v1 == NULL) {
    return MemoryAllocationError;
  }

  uint64_t size_v2 = get_allowed_size(curr_v2);
  uint64_t *allowed_v2 = get_allowed(curr_v2);
  if (allowed_v2 == NULL) {
    allowed_v2 = calloc(1, sizeof(uint64_t));
  } else {
    allowed_v2 = realloc(allowed_v2, (size_v2 + 1) * sizeof(uint64_t));
  }

  if (allowed_v2 == NULL) {
    return MemoryAllocationError;
  }

  set_allowed(curr_v1, allowed_v1);
  set_allowed(curr_v2, allowed_v2);

  set_allowed_size(curr_v1, size_v1 + 1);
  set_allowed_i(curr_v1, size_v1, port);

  set_allowed_size(curr_v2, size_v2 + 1);
  set_allowed_i(curr_v2, size_v2, port);

  return EXIT_SUCCESS;
}

int32_t remove_vertice(graph_t *self, const char *id) {
  if (self == NULL || id == NULL) {
    return BadArgumentError;
  }

  vertice_t *v = find_vertice(self, id);
  if (v == NULL) {
    return NotFoundError;
  }

  edge_t *curr = get_head(v);
  while (curr != NULL) {
    vertice_t *end = get_end(curr);
    edge_t *tmp_prev = NULL;
    edge_t *tmp_curr = get_head(end);
    while (tmp_curr != NULL && get_end(tmp_curr) != v) {
      tmp_prev = tmp_curr;
      tmp_curr = get_next(tmp_curr);
    }

    if (tmp_prev == NULL) {
      set_head(end, get_next(tmp_curr));
    } else {
      set_next(tmp_prev, get_next(tmp_curr));
    }
    destruct_edge(tmp_curr);

    curr = get_next(curr);
  }

  clean_vertice(v);
  set_state(v, Deleted);
  set_size(self, get_size(self) - 1);

  return EXIT_SUCCESS;
}

int32_t remove_edge(graph_t *self, const char *id_v1, const char *id_v2,
                    uint64_t id) {
  if (self == NULL || id_v1 == NULL || id_v2 == NULL) {
    return BadArgumentError;
  }

  vertice_t *v1 = find_vertice(self, id_v1);
  if (v1 == NULL) {
    return NotFoundError;
  }

  vertice_t *v2 = find_vertice(self, id_v2);
  if (v2 == NULL) {
    return NotFoundError;
  }

  edge_t *prev_v1 = NULL;
  edge_t *curr_v1 = get_head(v1);
  while (curr_v1 != NULL &&
         (get_end(curr_v1) != v2 || id != get_edge_id(curr_v1))) {
    prev_v1 = curr_v1;
    curr_v1 = get_next(curr_v1);
  }

  edge_t *prev_v2 = NULL;
  edge_t *curr_v2 = get_head(v2);
  while (curr_v2 != NULL &&
         (get_end(curr_v2) != v1 || id != get_edge_id(curr_v2))) {
    prev_v2 = curr_v2;
    curr_v2 = get_next(curr_v2);
  }

  if (curr_v1 == NULL || curr_v2 == NULL) {
    return NotFoundError;
  }

  if (prev_v1 == NULL) {
    set_head(v1, get_next(curr_v1));
  } else {
    set_next(prev_v1, get_next(curr_v1));
  }

  if (prev_v2 == NULL) {
    set_head(v2, get_next(curr_v2));
  } else {
    set_next(prev_v2, get_next(curr_v2));
  }

  destruct_edge(curr_v1);
  destruct_edge(curr_v2);

  return EXIT_SUCCESS;
}

int32_t remove_allowed(graph_t *self, const char *id_v1, const char *id_v2,
                       uint64_t port, uint64_t id) {

  if (self == NULL || id_v1 == NULL || id_v2 == NULL) {
    return BadArgumentError;
  }

  vertice_t *v1 = find_vertice(self, id_v1);
  if (v1 == NULL) {
    return NotFoundError;
  }

  vertice_t *v2 = find_vertice(self, id_v2);
  if (v2 == NULL) {
    return NotFoundError;
  }

  edge_t *curr_v1 = get_head(v1);
  while (curr_v1 != NULL &&
         (get_end(curr_v1) != v2 || id != get_edge_id(curr_v1))) {
    curr_v1 = get_next(curr_v1);
  }

  edge_t *curr_v2 = get_head(v2);
  while (curr_v2 != NULL &&
         (get_end(curr_v2) != v1 || id != get_edge_id(curr_v2))) {
    curr_v2 = get_next(curr_v2);
  }

  if (curr_v1 == NULL || curr_v2 == NULL) {
    return NotFoundError;
  }

  int32_t flag = False;
  uint64_t index = 0;
  for (uint64_t i = 0; i < get_allowed_size(curr_v1); i++) {
    if (get_allowed_i(curr_v1, i) == port) {
      flag = True;
      index = i;
      break;
    }
  }

  if (!flag) {
    return NotFoundError;
  }

  uint64_t size_v1 = get_allowed_size(curr_v1);
  uint64_t *allowed_v1 = get_allowed(curr_v1);

  uint64_t size_v2 = get_allowed_size(curr_v2);
  uint64_t *allowed_v2 = get_allowed(curr_v2);

  for (uint64_t i = index; i < size_v1 - 1; i++) {
    allowed_v1[i] = allowed_v1[i + 1];
    allowed_v2[i] = allowed_v2[i + 1];
  }

  if (size_v1 > 1) {
    allowed_v1 = realloc(allowed_v1, (size_v1 - 1) * sizeof(uint64_t));
    allowed_v2 = realloc(allowed_v2, (size_v2 - 1) * sizeof(uint64_t));

    set_allowed(curr_v1, allowed_v1);
    set_allowed(curr_v2, allowed_v2);

  } else {
    free(allowed_v1);
    free(allowed_v2);

    set_allowed(curr_v1, NULL);
    set_allowed(curr_v2, NULL);
  }

  set_allowed_size(curr_v1, size_v1 - 1);
  set_allowed_size(curr_v2, size_v2 - 1);
  return EXIT_SUCCESS;
}

vertice_t *find_vertice(graph_t *self, const char *id) {
  if (self == NULL || id == NULL) {
    return NULL;
  }

  uint64_t h = hash(id, get_seed(self));

  for (uint64_t i = 0; i < get_capacity(self); i++) {
    uint64_t index = (h + i) % get_capacity(self);
    state_t state = get_state(get_vertices(self, index));

    if (state == Empty) {
      return NULL;
    } else if (state == Busy) {
      const char *tmp = get_id(get_vertices(self, index));
      if (strcmp(tmp, id) == EXIT_SUCCESS) {
        return get_vertices(self, index);
      }
    }
  }

  return NULL;
}

int32_t print_graph(graph_t *self) {
  if (self == NULL) {
    return BadArgumentError;
  }

  for (uint64_t i = 0; i < get_capacity(self); i++) {
    vertice_t *v = get_vertices(self, i);
    if (get_state(v) == Busy) {
      printf("[%s - (%lu)] ->", get_id(v), get_port(v));
      edge_t *curr = get_head(v);
      while (curr != NULL) {
        vertice_t *end = get_end(curr);
        printf(" [%s - (%lu)]", get_id(end), get_port(end));
        curr = get_next(curr);
      }
      printf("\n");
    }
  }
  return EXIT_SUCCESS;
}

int32_t print_graph_graphviz(graph_t *self, const char *filename) {
  if (self == NULL || filename == NULL) {
    return BadArgumentError;
  }

  FILE *ostream = fopen(HIDDEN, "w");
  if (ostream == NULL) {
    return FileOpenError;
  }

  fprintf(ostream, "digraph {\n");
  fprintf(ostream, "\trankdir=\"TB\"\n");

  for (uint64_t i = 0; i < get_capacity(self); i++) {
    vertice_t *v = get_vertices(self, i);
    if (get_state(v) == Busy) {
      print_vertice_graphviz(v, ostream);
    }
  }

  for (uint64_t i = 0; i < get_capacity(self); i++) {
    vertice_t *v = get_vertices(self, i);
    if (get_state(v) == Busy) {
      print_edges_graphviz(self, v, ostream);
    }
  }

  fprintf(ostream, "}\n");
  fclose(ostream);

  char *command = calloc(COMMAND_LEN + strlen(filename) + 1, sizeof(char));
  sprintf(command, "dot -T png " HIDDEN " -o %s.png", filename);

  int32_t code = system(command);
  free(command);

  return code;
}

int32_t print_vertice_graphviz(vertice_t *self, FILE *ostream) {
  if (self == NULL || ostream == NULL) {
    return BadArgumentError;
  }

  fprintf(ostream, "\t\"%s [%lu]\"\n", get_id(self), get_port(self));

  return EXIT_SUCCESS;
}

int32_t print_edges_graphviz(graph_t *self, vertice_t *v, FILE *ostream) {
  if (self == NULL || ostream == NULL) {
    return BadArgumentError;
  }

  uint64_t index_v = 0;
  for (uint64_t i = 0; i < get_capacity(self); i++) {
    vertice_t *v_i = get_vertices(self, i);
    if (get_state(v_i) == Busy && v == v_i) {
      index_v = i;
      break;
    }
  }

  edge_t *curr = get_head(v);
  while (curr != NULL) {
    vertice_t *end = get_end(curr);

    uint64_t index_end = 0;
    for (uint64_t i = 0; i < get_capacity(self); i++) {
      vertice_t *v_i = get_vertices(self, i);
      if (get_state(v_i) == Busy && end == v_i) {
        index_end = i;
        break;
      }
    }

    if (index_v < index_end) {
      fprintf(ostream, "\t\"%s [%lu]\"", get_id(v), get_port(v));
      fprintf(ostream, "->");
      fprintf(ostream, "\"%s [%lu]\" [dir=none", get_id(end), get_port(end));
      fprintf(ostream, ", label=\"%lu", get_edge_id(curr));
      if (get_allowed_size(curr) > 0) {
        fprintf(ostream, " [");
        for (uint64_t i = 0; i < get_allowed_size(curr) - 1; i++) {
          fprintf(ostream, "%lu/", get_allowed_i(curr, i));
        }
        fprintf(ostream, "%lu]",
                get_allowed_i(curr, get_allowed_size(curr) - 1));
      }
      fprintf(ostream, "\"]\n");
    }

    curr = get_next(curr);
  }

  return EXIT_SUCCESS;
}

int32_t shortest_path(graph_t *self, const char *id_v1, const char *id_v2,
                      uint64_t port) {
  if (self == NULL || id_v1 == NULL || id_v2 == NULL) {
    return BadArgumentError;
  }

  vertice_t *v1 = find_vertice(self, id_v1);
  vertice_t *v2 = find_vertice(self, id_v2);
  if (v1 == NULL || v2 == NULL) {
    return NotFoundError;
  }

  uint64_t *distances = (uint64_t *)calloc(get_size(self), sizeof(uint64_t));
  if (distances == NULL) {
    return MemoryAllocationError;
  }

  for (uint64_t i = 0; i < get_size(self); i++) {
    distances[i] = UINT64_MAX;
  }

  vertice_t **paths = (vertice_t **)calloc(get_size(self), sizeof(vertice_t *));
  if (paths == NULL) {
    free(distances);
    return BadArgumentError;
  }

  uint64_t index_v1 = 0;
  uint64_t index_v2 = 0;
  uint64_t cnt = 0;
  for (uint64_t i = 0; i < get_capacity(self); i++) {
    vertice_t *v = get_vertices(self, i);
    if (get_state(v) == Busy) {
      if (strcmp(get_id(v), id_v1) == EXIT_SUCCESS) {
        index_v1 = cnt;
        distances[cnt] = 0;
      }

      if (strcmp(get_id(v), id_v2) == EXIT_SUCCESS) {
        index_v2 = cnt;
      }
      cnt++;
    }
  }

  bellman_ford(self, distances, paths, port);
  print_shortest_path(self, v1, v2, index_v1, index_v2, paths);
  free(distances);
  free(paths);

  return EXIT_SUCCESS;
}

int32_t print_shortest_path(graph_t *self, vertice_t *v1, vertice_t *v2,
                            uint64_t index_v1, uint64_t index_v2,
                            vertice_t **paths) {

  if (self == NULL || v1 == NULL || v2 == NULL || paths == NULL) {
    return BadArgumentError;
  }

  if (v1 == v2) {
    printf("%s", get_id(v1));
  } else {
    if (paths[index_v2] == NULL) {
      printf("No path from v1 to v2>\n");
    } else {
      vertice_t *prev = paths[index_v2];
      uint64_t cnt = 0;
      for (uint64_t i = 0; i < get_capacity(self); i++) {
        if (get_state(get_vertices(self, i)) == Busy) {
          if (prev == get_vertices(self, i)) {
            print_shortest_path(self, v1, prev, index_v1, cnt, paths);
            printf(" %s", get_id(v2));
            break;
          }
          cnt++;
        }
      }
    }
  }

  return EXIT_SUCCESS;
}

int32_t bellman_ford(graph_t *self, uint64_t *distances, vertice_t **paths,
                     uint64_t port) {
  if (self == NULL || distances == NULL || paths == NULL) {
    return BadArgumentError;
  }

  for (uint64_t i = 0; i < get_capacity(self) - 1; i++) {
    for (uint64_t j = 0; j < get_capacity(self); j++) {
      vertice_t *v = get_vertices(self, j);
      if (get_state(v) == Busy) {
        edge_t *curr = get_head(v);

        while (curr != NULL) {
          uint64_t sz = get_allowed_size(curr);
          for (uint64_t k = 0; k < sz; k++) {
            if (get_allowed_i(curr, k) == port) {
              graph_relax(self, v, get_end(curr), distances, paths);
              break;
            }
          }

          curr = get_next(curr);
        }
      }
    }
  }

  return EXIT_SUCCESS;
}

int32_t graph_relax(graph_t *self, vertice_t *v1, vertice_t *v2,
                    uint64_t *distances, vertice_t **paths) {

  if (self == NULL || v1 == NULL || v2 == NULL || distances == NULL ||
      paths == NULL) {
    return BadArgumentError;
  }

  uint64_t index_v1 = 0;
  uint64_t index_v2 = 0;
  uint64_t cnt = 0;
  for (uint64_t i = 0; i < get_capacity(self); i++) {
    vertice_t *v = get_vertices(self, i);
    if (get_state(v) == Busy) {
      if (v1 == v) {
        index_v1 = cnt;
      } else if (v2 == v) {
        index_v2 = cnt;
      }
      cnt++;
    }
  }

  if (distances[index_v1] < UINT64_MAX) {
    if (distances[index_v2] > distances[index_v1] + 1) {
      distances[index_v2] = distances[index_v1] + 1;
      paths[index_v2] = v1;
    }
  }

  return EXIT_SUCCESS;
}

int32_t graph_print_BFS(graph_t *self, vertice_t *v, uint64_t *distances,
                        vertice_t **paths, uint64_t port) {

  if (self == NULL || v == NULL || distances == NULL || paths == NULL) {
    return BadArgumentError;
  }

  uint64_t min = INT64_MAX;
  for (uint64_t i = 0; i < get_size(self); i++) {
    if (paths[i] != NULL && distances[i] < min && paths[i] != v &&
        get_port(paths[i]) == port) {
      min = distances[i];
    }
  }

  printf("\nClosest computers to %s [%lu]: \n", get_id(v), get_port(v));
  for (uint64_t i = 0; i < get_size(self); i++) {
    if (min == distances[i] && get_port(paths[i]) == port) {
      printf("<%s [%lu]> - %lu\n", get_id(paths[i]), get_port(paths[i]), min);
    }
  }

  return EXIT_SUCCESS;
}

int32_t graph_traverse(graph_t *self, const char *id, uint64_t port,
                       uint64_t allowed) {
  if (self == NULL || id == NULL) {
    return BadArgumentError;
  }

  vertice_t *v = find_vertice(self, id);
  if (v == NULL) {
    return NotFoundError;
  }

  uint64_t *distances = (uint64_t *)calloc(get_size(self), sizeof(uint64_t));
  if (distances == NULL) {
    return MemoryAllocationError;
  }

  vertice_t **paths = (vertice_t **)calloc(get_size(self), sizeof(vertice_t *));
  if (paths == NULL) {
    free(distances);
    return BadArgumentError;
  }

  int32_t *colors = (int32_t *)calloc(get_size(self), sizeof(int32_t));
  if (colors == NULL) {
    free(distances);
    free(paths);
    return MemoryAllocationError;
  }

  for (uint64_t i = 0; i < get_size(self); i++) {
    distances[i] = UINT64_MAX;
    colors[i] = WHITE;
  }

  uint64_t m = 0;
  for (uint64_t i = 0; i < get_capacity(self); i++) {
    vertice_t *s = get_vertices(self, i);
    if (get_state(s) == Busy) {
      paths[m++] = s;
    }
  }

  graph_BFS_allowed(self, v, distances, colors, allowed);
  graph_print_BFS(self, v, distances, paths, port);

  free(distances);
  free(paths);
  free(colors);

  return EXIT_SUCCESS;
}

int32_t graph_BFS_allowed(graph_t *self, vertice_t *v, uint64_t *distances,
                          int32_t *colors, uint64_t allowed) {
  char *id = get_id(v);

  uint64_t cnt = 0;
  for (uint64_t i = 0; i < get_capacity(self); i++) {
    vertice_t *v = get_vertices(self, i);
    if (get_state(v) == Busy) {
      if (strcmp(get_id(v), id) == EXIT_SUCCESS) {
        distances[cnt] = 0;
        colors[cnt] = GREY;
        break;
      }

      cnt++;
    }
  }

  queue_t *q = queue_construct();
  queue_push(q, get_id(v));

  while (queue_peek(q) != NULL) {
    char *id = queue_peek(q);
    vertice_t *c = find_vertice(self, id);
    queue_pop(q);

    uint64_t ind_v1 = 0;
    for (uint64_t i = 0; i < get_capacity(self); i++) {
      vertice_t *checking = get_vertices(self, i);
      if (get_state(checking) == Busy) {
        if (strcmp(get_id(c), get_id(checking)) == EXIT_SUCCESS) {
          break;
        }
        ind_v1++;
      }
    }

    edge_t *curr = get_head(c);
    while (curr != NULL) {
      vertice_t *end = get_end(curr);

      int32_t flag = False;
      for (uint64_t j = 0; j < get_allowed_size(curr) && !flag; j++) {
        if (allowed == get_allowed_i(curr, j)) {
          flag = True;
        }
      }

      if (flag == True) {
        uint64_t ind_v2 = 0;
        for (uint64_t i = 0; i < get_capacity(self); i++) {
          vertice_t *checking = get_vertices(self, i);
          if (get_state(checking) == Busy) {
            if (strcmp(get_id(end), get_id(checking)) == EXIT_SUCCESS) {
              break;
            }
            ind_v2++;
          }
        }

        if (colors[ind_v2] == WHITE) {
          colors[ind_v2] = GREY;
          distances[ind_v2] = distances[ind_v1] + 1;
          queue_push(q, get_id(end));
        }
      }

      curr = get_next(curr);
    }
    colors[ind_v1] = BLACK;
  }

  queue_destruct(q);

  return EXIT_SUCCESS;
}

int32_t graph_BFS(graph_t *self, vertice_t *v, uint64_t *distances,
                  int32_t *colors) {
  char *id = get_id(v);

  uint64_t cnt = 0;
  for (uint64_t i = 0; i < get_capacity(self); i++) {
    vertice_t *v = get_vertices(self, i);
    if (get_state(v) == Busy) {
      if (strcmp(get_id(v), id) == EXIT_SUCCESS) {
        distances[cnt] = 0;
        colors[cnt] = GREY;
        break;
      }

      cnt++;
    }
  }

  queue_t *q = queue_construct();
  queue_push(q, get_id(v));

  while (queue_peek(q) != NULL) {
    char *id = queue_peek(q);
    vertice_t *c = find_vertice(self, id);
    queue_pop(q);

    uint64_t ind_v1 = 0;
    for (uint64_t i = 0; i < get_capacity(self); i++) {
      vertice_t *checking = get_vertices(self, i);
      if (get_state(checking) == Busy) {
        if (strcmp(get_id(c), get_id(checking)) == EXIT_SUCCESS) {
          break;
        }
        ind_v1++;
      }
    }

    edge_t *curr = get_head(c);
    while (curr != NULL) {
      vertice_t *end = get_end(curr);

      uint64_t ind_v2 = 0;
      for (uint64_t i = 0; i < get_capacity(self); i++) {
        vertice_t *checking = get_vertices(self, i);
        if (get_state(checking) == Busy) {
          if (strcmp(get_id(end), get_id(checking)) == EXIT_SUCCESS) {
            break;
          }
          ind_v2++;
        }
      }

      if (colors[ind_v2] == WHITE) {
        colors[ind_v2] = GREY;
        distances[ind_v2] = distances[ind_v1] + 1;
        queue_push(q, get_id(end));
      }

      curr = get_next(curr);
    }
    colors[ind_v1] = BLACK;
  }

  queue_destruct(q);

  return EXIT_SUCCESS;
}

int32_t graph_special(graph_t *self) {
  if (self == NULL) {
    return BadArgumentError;
  }

  uint64_t *distances = (uint64_t *)calloc(get_size(self), sizeof(uint64_t));
  if (distances == NULL) {
    return MemoryAllocationError;
  }

  vertice_t **paths = (vertice_t **)calloc(get_size(self), sizeof(vertice_t *));
  if (paths == NULL) {
    free(distances);
    return BadArgumentError;
  }

  int32_t *colors = (int32_t *)calloc(get_size(self), sizeof(int32_t));
  if (colors == NULL) {
    free(distances);
    free(paths);
    return MemoryAllocationError;
  }

  for (uint64_t i = 0; i < get_size(self); i++) {
    colors[i] = WHITE;
  }

  uint64_t m = 0;
  for (uint64_t i = 0; i < get_capacity(self); i++) {
    vertice_t *s = get_vertices(self, i);
    if (get_state(s) == Busy) {
      paths[m++] = s;
    }
  }

  uint32_t cnt = 0;
  uint32_t flag = True;
  while (flag == True) {
    for (uint64_t i = 0; i < get_size(self); i++) {
      distances[i] = UINT64_MAX;
    }

    for (uint64_t i = 0; i < get_size(self); i++) {
      vertice_t *v = paths[i];
      if (colors[i] == WHITE) {
        distances[i] = 0;
        graph_BFS(self, v, distances, colors);
        break;
      }
    }

    printf("[%u] ", cnt++);
    for (uint64_t i = 0; i < get_size(self); i++) {
      if (colors[i] == BLACK) {
        printf("<%s [%lu]> ", get_id(paths[i]), get_port(paths[i]));
      }
    }
    printf("\n");

    for (uint64_t i = 0; i < get_size(self); i++) {
      if (colors[i] == BLACK) {
        colors[i] = GREY;
      }
    }

    flag = False;
    for (uint64_t i = 0; i < get_size(self); i++) {
      if (colors[i] == WHITE) {
        flag = True;
      }
    }
  }

  free(distances);
  free(paths);
  free(colors);

  return EXIT_SUCCESS;
}

/*--------------------------------------*/

/*----------| ADDITIONAL FUNCTIONS |----------*/
uint64_t hash(const char *key, uint64_t seed) {
  if (key == NULL) {
    return BadArgumentError;
  }

  uint64_t length = strlen(key);
  uint64_t result = 0;
  uint64_t factor = seed;
  for (uint64_t i = 0; i < length; i++) {
    result += key[i] * factor;
    factor *= seed;
  }

  return result;
}

vertice_t *find_free_vertice(graph_t *self, const char *id) {
  if (self == NULL || id == NULL) {
    return NULL;
  }

  uint64_t index = hash(id, get_seed(self)) % get_capacity(self);
  for (uint64_t i = 0; i < get_capacity(self); i++) {
    int8_t state = get_state(get_vertices(self, index));

    if (state == Busy) {
      index = (index + 1) % get_capacity(self);
    } else {
      return get_vertices(self, index);
    }
  }

  return NULL;
}

int32_t rehash_vertices(graph_t *self) {
  if (self == NULL) {
    return BadArgumentError;
  }

  uint64_t newsize = find_prime(get_capacity(self));

  vertice_t *vertices = construct_vertice(newsize);
  if (vertices == NULL) {
    return MemoryAllocationError;
  }

  uint64_t old_capacity = get_capacity(self);
  vertice_t *tmp = get_vertices(self, 0);
  set_vertices(self, vertices);
  set_size(self, 0);
  set_capacity(self, newsize);

  if (tmp != NULL) {
    for (uint64_t i = 0; i < old_capacity; i++) {
      if (get_state(tmp + i) == Busy) {
        insert_vertice(self, get_id(tmp + i), get_port(tmp + i));
      }
    }

    for (uint64_t i = 0; i < old_capacity; i++) {
      if (get_state(tmp + i) == Busy) {
        vertice_t *inserted = find_vertice(self, get_id(tmp + i));

        edge_t *curr = get_head(tmp + i);
        while (curr != NULL) {
          char *id = get_id(get_end(curr));
          vertice_t *v = find_vertice(self, id);
          set_end(curr, v);

          curr = get_next(curr);
        }

        set_head(inserted, get_head(tmp + i));
      }
    }

    for (uint64_t i = 0; i < old_capacity; i++) {
      if (get_state(tmp + i) == Busy) {
        set_head(tmp + i, NULL);
        clean_vertice(tmp + i);
      }
    }

    free(tmp);
  }

  return EXIT_SUCCESS;
}
/*--------------------------------------------*/

/*----------| GETTERS |----------*/
state_t get_state(const vertice_t *self) {
  if (self == NULL) {
    return Empty;
  }

  return self->state;
}

char *get_id(const vertice_t *self) {
  if (self == NULL) {
    return NULL;
  }

  return self->id;
}

uint64_t get_port(const vertice_t *self) {
  if (self == NULL) {
    return 0;
  }

  return self->port;
}

edge_t *get_head(const vertice_t *self) {
  if (self == NULL) {
    return NULL;
  }

  return self->head;
}

uint64_t get_edge_id(const edge_t *self) {
  if (self == NULL) {
    return 0;
  }

  return self->id;
}

vertice_t *get_end(const edge_t *self) {
  if (self == NULL) {
    return NULL;
  }

  return self->end;
}

uint64_t get_allowed_size(const edge_t *self) {
  if (self == NULL) {
    return 0;
  }

  return self->size;
}

uint64_t *get_allowed(const edge_t *self) {
  if (self == NULL) {
    return NULL;
  }

  return self->allowed;
}

uint64_t get_allowed_i(const edge_t *self, uint64_t index) {
  if (self == NULL || index >= self->size) {
    return 0;
  }

  return *(self->allowed + index);
}

edge_t *get_next(const edge_t *self) {
  if (self == NULL) {
    return NULL;
  }

  return self->next;
}

uint64_t get_size(const graph_t *self) {
  if (self == NULL) {
    return 0;
  }

  return self->size;
}

uint64_t get_capacity(const graph_t *self) {
  if (self == NULL) {
    return 0;
  }

  return self->capacity;
}

vertice_t *get_vertices(const graph_t *self, uint64_t index) {
  if (self == NULL || index >= self->capacity) {
    return NULL;
  }

  return self->vertices + index;
}

uint64_t get_seed(graph_t *self) {
  if (self == NULL) {
    return 0;
  }

  return self->seed;
}
/*-------------------------------*/

/*----------| SETTERS |----------*/
int32_t set_state(vertice_t *self, state_t state) {
  if (self == NULL) {
    return BadArgumentError;
  }

  self->state = state;

  return EXIT_SUCCESS;
}

int32_t set_id(vertice_t *self, char *id) {
  if (self == NULL) {
    return BadArgumentError;
  }

  self->id = id;

  return EXIT_SUCCESS;
}

int32_t set_port(vertice_t *self, uint64_t port) {
  if (self == NULL) {
    return BadArgumentError;
  }

  self->port = port;

  return EXIT_SUCCESS;
}

int32_t set_head(vertice_t *self, edge_t *head) {
  if (self == NULL) {
    return BadArgumentError;
  }

  self->head = head;

  return EXIT_SUCCESS;
}

int32_t set_edge_id(edge_t *self, uint64_t id) {
  if (self == NULL) {
    return BadArgumentError;
  }

  self->id = id;

  return EXIT_SUCCESS;
}

int32_t set_end(edge_t *self, vertice_t *end) {
  if (self == NULL) {
    return BadArgumentError;
  }

  self->end = end;

  return EXIT_SUCCESS;
}

int32_t set_allowed_size(edge_t *self, uint64_t size) {
  if (self == NULL) {
    return BadArgumentError;
  }

  self->size = size;

  return EXIT_SUCCESS;
}

int32_t set_allowed(edge_t *self, uint64_t *allowed) {
  if (self == NULL) {
    return BadArgumentError;
  }

  self->allowed = allowed;

  return EXIT_SUCCESS;
}

int32_t set_allowed_i(edge_t *self, uint64_t index, uint64_t port) {
  if (self == NULL || index >= self->size) {
    return BadArgumentError;
  }

  self->allowed[index] = port;

  return EXIT_SUCCESS;
}

int32_t set_next(edge_t *self, edge_t *next) {
  if (self == NULL) {
    return BadArgumentError;
  }

  self->next = next;

  return EXIT_SUCCESS;
}

int32_t set_size(graph_t *self, uint64_t size) {
  if (self == NULL) {
    return BadArgumentError;
  }

  self->size = size;

  return EXIT_SUCCESS;
}

int32_t set_capacity(graph_t *self, uint64_t capacity) {
  if (self == NULL) {
    return BadArgumentError;
  }

  self->capacity = capacity;

  return EXIT_SUCCESS;
}

int32_t set_vertices(graph_t *self, vertice_t *vertices) {
  if (self == NULL) {
    return BadArgumentError;
  }

  self->vertices = vertices;

  return EXIT_SUCCESS;
}

int32_t set_seed(graph_t *self, uint64_t seed) {
  if (self == NULL) {
    return BadArgumentError;
  }

  self->seed = seed;

  return EXIT_SUCCESS;
}
/*-------------------------------*/
