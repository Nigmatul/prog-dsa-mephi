#include "dialog.h"

int32_t d_clean_graph(graph_t *self) {
  if (self == NULL) {
    return BadArgumentError;
  }

  int32_t code = clean_graph(self);

  return code;
}

int32_t d_insert_vertice(graph_t *self) {
  if (self == NULL) {
    return BadArgumentError;
  }

  char *id = NULL;
  if ((id = readline(stdin, "> Enter ID: ")) == NULL) {
    return EOF;
  }

  int64_t port = 0;
  if (fget_int(stdin, &port, "> Enter PORT: ", check_unsigned) == EOF) {
    free(id);
    return EOF;
  }

  int32_t code = insert_vertice(self, id, port);

  free(id);

  return code;
}

int32_t d_remove_vertice(graph_t *self) {
  if (self == NULL) {
    return BadArgumentError;
  }

  char *id = NULL;
  if ((id = readline(stdin, "> Enter ID: ")) == NULL) {
    return EOF;
  }

  int32_t code = remove_vertice(self, id);

  free(id);

  return code;
}

int32_t d_insert_edge(graph_t *self) {
  if (self == NULL) {
    return BadArgumentError;
  }

  char *id_v1 = NULL;
  if ((id_v1 = readline(stdin, "> Enter ID of V1: ")) == NULL) {
    return EOF;
  }

  char *id_v2 = NULL;
  if ((id_v2 = readline(stdin, "> Enter ID of V2: ")) == NULL) {
    free(id_v1);
    return EOF;
  }

  int64_t id = 0;
  if ((fget_int(stdin, &id, "Enter ID: ", check_unsigned) == EOF)) {
    free(id_v1);
    free(id_v2);
    return EOF;
  }

  int32_t code = insert_edge(self, id_v1, id_v2, id);

  free(id_v1);
  free(id_v2);

  return code;
}

int32_t d_remove_edge(graph_t *self) {
  if (self == NULL) {
    return BadArgumentError;
  }

  char *id_v1 = NULL;
  if ((id_v1 = readline(stdin, "> Enter ID of V1: ")) == NULL) {
    return EOF;
  }

  char *id_v2 = NULL;
  if ((id_v2 = readline(stdin, "> Enter ID of V2: ")) == NULL) {
    free(id_v1);
    return EOF;
  }

  int64_t id = 0;
  if ((fget_int(stdin, &id, "Enter ID: ", check_unsigned) == EOF)) {
    free(id_v1);
    free(id_v2);
    return EOF;
  }

  int32_t code = remove_edge(self, id_v1, id_v2, id);

  free(id_v1);
  free(id_v2);

  return code;
}

int32_t d_insert_allowed(graph_t *self) {
  if (self == NULL) {
    return BadArgumentError;
  }

  char *id_v1 = NULL;
  if ((id_v1 = readline(stdin, "> Enter ID of V1: ")) == NULL) {
    return EOF;
  }

  char *id_v2 = NULL;
  if ((id_v2 = readline(stdin, "> Enter ID of V2: ")) == NULL) {
    free(id_v1);
    return EOF;
  }

  int64_t id = 0;
  if ((fget_int(stdin, &id, "Enter ID: ", check_unsigned) == EOF)) {
    free(id_v1);
    free(id_v2);
    return EOF;
  }

  int64_t port = 0;
  if (fget_int(stdin, &port, "> Enter PORT: ", check_unsigned) == EOF) {
    free(id_v1);
    free(id_v2);
    return EOF;
  }

  int32_t code = insert_allowed(self, id_v1, id_v2, port, id);

  free(id_v1);
  free(id_v2);

  return code;
}

int32_t d_remove_allowed(graph_t *self) {
  if (self == NULL) {
    return BadArgumentError;
  }

  char *id_v1 = NULL;
  if ((id_v1 = readline(stdin, "> Enter ID of V1: ")) == NULL) {
    return EOF;
  }

  char *id_v2 = NULL;
  if ((id_v2 = readline(stdin, "> Enter ID of V2: ")) == NULL) {
    free(id_v1);
    return EOF;
  }

  int64_t id = 0;
  if ((fget_int(stdin, &id, "Enter ID: ", check_unsigned) == EOF)) {
    free(id_v1);
    free(id_v2);
    return EOF;
  }

  int64_t port = 0;
  if (fget_int(stdin, &port, "> Enter PORT: ", check_unsigned) == EOF) {
    free(id_v1);
    free(id_v2);
    return EOF;
  }

  int32_t code = remove_allowed(self, id_v1, id_v2, port, id);

  free(id_v1);
  free(id_v2);

  return code;
}

int32_t d_change_port(graph_t *self) {
  if (self == NULL) {
    return BadArgumentError;
  }

  char *id = NULL;
  if ((id = readline(stdin, "> Enter ID: ")) == NULL) {
    return EOF;
  }

  int64_t port = 0;
  if (fget_int(stdin, &port, "> Enter PORT: ", check_unsigned) == EOF) {
    free(id);
    return EOF;
  }

  vertice_t *v = find_vertice(self, id);
  if (v == NULL) {
    return NotFoundError;
  }

  set_port(v, port);

  free(id);

  return EXIT_SUCCESS;
}

int32_t d_print_graph(graph_t *self) {
  if (self == NULL) {
    return BadArgumentError;
  }

  int32_t code = print_graph(self);

  return code;
}

int32_t d_print_graph_graphviz(graph_t *self) {
  if (self == NULL) {
    return BadArgumentError;
  }

  char *filename = readline(stdin, "> Enter FILENAME: ");
  if (filename == NULL) {
    return EOF;
  }

  int32_t code = print_graph_graphviz(self, filename);

  free(filename);

  return code;
}

int32_t d_shortest_path(graph_t *self) {
  if (self == NULL) {
    return BadArgumentError;
  }

  char *id_v1 = NULL;
  if ((id_v1 = readline(stdin, "> Enter ID of V1: ")) == NULL) {
    return EOF;
  }

  char *id_v2 = NULL;
  if ((id_v2 = readline(stdin, "> Enter ID of V2: ")) == NULL) {
    free(id_v1);
    return EOF;
  }

  int64_t allowed = 0;
  if (fget_int(stdin, &allowed, "> Enter ALLOWED: ", check_unsigned) == EOF) {
    free(id_v1);
    free(id_v2);
    return EOF;
  }

  printf("\nShortest path between %s and %s is: <", id_v1, id_v2);
  int32_t code = shortest_path(self, id_v1, id_v2, allowed);
  printf(">\n");

  free(id_v1);
  free(id_v2);

  return code;
}

int32_t d_traverse_graph(graph_t *self) {
  if (self == NULL) {
    return BadArgumentError;
  }

  char *id = NULL;
  if ((id = readline(stdin, "> Enter ID of V: ")) == NULL) {
    return EOF;
  }

  int64_t port = 0;
  if (fget_int(stdin, &port, "> Enter PORT: ", check_unsigned) == EOF) {
    free(id);
    return EOF;
  }

  int64_t allowed = 0;
  if (fget_int(stdin, &allowed, "> Enter ALLOWED: ", check_unsigned) == EOF) {
    free(id);
    return EOF;
  }

  printf("->> Traverse: \n");
  int32_t code = graph_traverse(self, id, port, allowed);
  printf("\n");
  free(id);

  return code;
}

int32_t d_special_graph(graph_t *self) {
  if (self == NULL) {
    return BadArgumentError;
  }

  int32_t code = graph_special(self);

  return code;
}

// int32_t d_txt_import_graph(graph_t *self);
