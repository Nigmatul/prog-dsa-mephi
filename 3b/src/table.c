#include "table.h"

typedef struct keyspace {
  int8_t state;
  char *key;
  item_t *info;
} keyspace_t;

typedef struct table {
  uint64_t csize;
  uint64_t msize;
  uint64_t step;
  uint64_t seed;
  keyspace_t *ks;

} table_t;

uint64_t hash(const char *key, uint64_t seed);

keyspace_t *table_find_iternal(const table_t *self, const char *key);
keyspace_t *table_find_free(const table_t *self, const char *key);

int32_t keyspace_binimport(keyspace_t *self, uint64_t *offset, FILE *ostream);
int32_t keyspace_binexport(keyspace_t *self, uint64_t offset, FILE *ostream);

int32_t clean_key(keyspace_t *self);
int32_t clean_info(keyspace_t *self);
int32_t clean_keyspace(keyspace_t *self);

int32_t set_state(keyspace_t *self, int8_t state);
int32_t set_key(keyspace_t *self, char *key);
int32_t set_info(keyspace_t *self, item_t *info);
int32_t ks_set_data(keyspace_t *self, uint64_t data);

uint64_t hash(const char *key, uint64_t seed) { // Polynomial hash
  if (key == NULL) {
    return EBADARG;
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

table_t *table_construct(uint64_t msize, uint64_t step) {
  table_t *self = (table_t *)calloc(1, sizeof(table_t));
  if (self == NULL) {
    return NULL;
  }

  self->msize = msize;
  self->step = step;
  self->seed = find_prime(43 + msize);
  self->ks = (keyspace_t *)calloc(msize, sizeof(keyspace_t));
  if (self->ks == NULL && msize != 0) {
    free(self);
    return NULL;
  }

  return self;
}

void table_destruct(table_t *self) {
  if (self == NULL) {
    return;
  }

  table_clean(self);
  if (self->ks != NULL) {
    free(self->ks);
  }

  free(self);
  return;
}

void table_clean(table_t *self) {
  if (self == NULL) {
    return;
  }
  if (self->ks != NULL) {
    for (uint64_t i = 0; i < self->msize; i++) {
      clean_keyspace(self->ks + i);
    }
  }

  self->csize = 0;
  return;
}

int32_t table_insert(table_t *self, const char *key, uint64_t data) {
  if (self == NULL || key == NULL) {
    return EBADARG;
  }

  if (self->csize == self->msize) {
    if (table_rehash(self) == EALLOC) {
      return EOVFL;
    }
  }

  keyspace_t *ks = table_find_iternal(self, key);
  if (ks != NULL) {
    return EDUP;
  }

  ks = table_find_free(self, key);

  item_t *info = (item_t *)calloc(1, sizeof(item_t));
  if (info == NULL) {
    return EALLOC;
  }
  info->data = data;

  char *key_copy = strdup(key);
  if (key_copy == NULL) {
    free(info);
    return EALLOC;
  }

  set_state(ks, BUSY);
  set_key(ks, key_copy);
  set_info(ks, info);
  self->csize++;

  return EXIT_SUCCESS;
}

int32_t table_remove(table_t *self, const char *key) {
  if (self == NULL || key == NULL) {
    return EBADARG;
  }

  keyspace_t *ks = table_find_iternal(self, key);
  if (ks == NULL) {
    return ENFND;
  }

  clean_keyspace(ks);
  set_state(ks, DELETED);
  self->csize--;

  return EXIT_SUCCESS;
}

const keyspace_t *table_find(const table_t *self, const char *key) {
  return (const keyspace_t *)table_find_iternal(self, key);
}

keyspace_t *table_find_iternal(const table_t *self, const char *key) {
  if (self == NULL || self->ks == NULL || key == NULL) {
    return NULL;
  }

  uint64_t index = hash(key, self->seed) % self->msize;
  for (uint64_t i = 0; i < self->msize; i++) {
    int8_t state = get_state(self->ks + index);

    if (state == EMPTY) {
      return NULL;
    } else if (state == DELETED) {
      index = (index + i * self->step) % self->msize;
    } else if (state == BUSY) {
      const char *k = get_key(self->ks + index);
      if (strcmp(k, key) == EXIT_SUCCESS) {
        return self->ks + index;
      }
    }
  }

  return NULL;
}

keyspace_t *table_find_free(const table_t *self, const char *key) {
  if (self == NULL || self->ks == NULL || key == NULL) {
    return NULL;
  }

  uint64_t index = hash(key, self->seed) % self->msize;
  for (uint64_t i = 0; i < self->msize; i++) {
    int8_t state = get_state(self->ks + index);

    if (state == BUSY) {
      index = (index + i * self->step) % self->msize;
    } else {
      return self->ks + index;
    }
  }

  return NULL;
}

int32_t table_rehash(table_t *self) {
  if (self == NULL) {
    return EBADARG;
  }
  uint64_t newsize = find_prime(self->msize);

  table_t *table = table_construct(newsize, self->step);
  if (table == NULL) {
    return EALLOC;
  }

  if (self->ks != NULL) {
    for (uint64_t i = 0; i < self->msize; i++) {
      if (get_state(self->ks + i) == BUSY) {
        int32_t code = table_insert(table, get_key(self->ks + i),
                                    ks_get_data(self->ks + i));
        if (code != EXIT_SUCCESS) {
          table_destruct(table);
          return code;
        }
      }
    }
    table_clean(self);
    free(self->ks);
    self->ks = NULL;
  }

  self->csize = table->csize;
  self->msize = table->msize;
  self->seed = table->seed;
  self->ks = table->ks;
  table->ks = NULL;
  table_destruct(table);

  return EXIT_SUCCESS;
}

/*----------| IO |----------*/
int32_t table_print(const table_t *self) {
  if (self == NULL) {
    return EBADARG;
  }

  printf("csize = %lu\n", get_csize(self));
  printf("msize = %lu\n", get_msize(self));
  printf("step = %lu\n", get_step(self));
  printf("seed = %lu\n\n", get_seed(self));

  for (uint64_t i = 0; i < get_msize(self); i++) {
    printf("№%lu\n", i);
    printf("#####\n");
    keyspace_print(self->ks + i);
    printf("#####\n\n");
  }

  return EXIT_SUCCESS;
}

int32_t keyspace_print(const keyspace_t *self) {
  if (self == NULL) {
    return EBADARG;
  }

  printf("#state = %d\n", get_state(self));
  printf("#key = %s\n", get_key(self));
  printf("#data = %lu\n", ks_get_data(self));

  return EXIT_SUCCESS;
}

int32_t table_binimport(table_t *self, const char *filename) {
  if (self == NULL || filename == NULL) {
    return EBADARG;
  }

  FILE *istream = fopen(filename, "rb");
  if (istream == NULL) {
    return EFOPEN;
  }

  char flag[5] = "";
  fread(flag, sizeof(char), strlen(BINFORMAT), istream);
  if (strcmp(flag, BINFORMAT)) {
    fclose(istream);
    return EFOPEN;
  }

  table_clean(self);

  uint64_t size = 0;
  fread(&size, sizeof(uint64_t), 1, istream);

  for (uint64_t i = 0; i < size; i++) {
    uint64_t data = 0;
    uint64_t length = 0;

    fread(&data, sizeof(uint64_t), 1, istream);
    fread(&length, sizeof(uint64_t), 1, istream);

    char *key = (char *)calloc(length, sizeof(char));
    if (key != NULL) {
      fread(key, sizeof(char), length, istream);
      table_insert(self, key, data);
      free(key);
    } else {
      fread(NULL, sizeof(char), length, istream);
    }
  }

  fclose(istream);

  return EXIT_SUCCESS;
}

int32_t table_binexport(const table_t *self, const char *filename) {
  if (self == NULL || filename == NULL) {
    return EBADARG;
  }

  FILE *ostream = fopen(filename, "wb");
  if (ostream == NULL) {
    return EFOPEN;
  }

  fwrite(BINFORMAT, sizeof(char), strlen(BINFORMAT), ostream);
  fwrite(&self->csize, sizeof(uint64_t), 1, ostream);

  for (uint64_t i = 0; i < get_msize(self); i++) {
    if (get_state(self->ks + i) == BUSY) {
      uint64_t data = ks_get_data(self->ks + i);
      fwrite(&data, sizeof(uint64_t), 1, ostream);

      const char *key = get_key(self->ks + i);
      uint64_t length = strlen(key) + 1;
      fwrite(&length, sizeof(uint64_t), 1, ostream);
      fwrite(key, sizeof(char), length, ostream);
    }
  }

  fclose(ostream);

  return EXIT_SUCCESS;
}
/*--------------------------*/

/*----------| CLEANERS |----------*/
int32_t clean_key(keyspace_t *self) {
  if (self == NULL) {
    return EBADARG;
  }

  if (self->key != NULL) {
    free(self->key);
    self->key = NULL;
  }

  return EXIT_SUCCESS;
}

int32_t clean_info(keyspace_t *self) {
  if (self == NULL) {
    return EBADARG;
  }

  if (self->info != NULL) {
    free(self->info);
    self->info = NULL;
  }

  return EXIT_SUCCESS;
}

int32_t clean_keyspace(keyspace_t *self) {
  if (self == NULL) {
    return EBADARG;
  }

  set_state(self, EMPTY);
  clean_key(self);
  clean_info(self);

  return EXIT_SUCCESS;
}
/*--------------------------------*/

/*----------| SETTERS |----------*/
int32_t set_data(table_t *self, const char *key, uint64_t data) {
  if (self == NULL) {
    return EBADARG;
  }

  const keyspace_t *ks = table_find(self, key);
  if (ks == NULL) {
    return ENFND;
  }
  ks->info->data = data;

  return EXIT_SUCCESS;
}

int32_t set_state(keyspace_t *self, int8_t state) {
  if (self == NULL) {
    return EBADARG;
  }

  self->state = state;
  return EXIT_SUCCESS;
}

int32_t set_key(keyspace_t *self, char *key) {
  if (self == NULL) {
    return EBADARG;
  }

  self->key = key;
  return EXIT_SUCCESS;
}

int32_t set_info(keyspace_t *self, item_t *info) {
  if (self == NULL) {
    return EBADARG;
  }

  self->info = info;
  return EXIT_SUCCESS;
}

int32_t ks_set_data(keyspace_t *self, uint64_t data) {
  if (self == NULL || self->info == NULL) {
    return EBADARG;
  }

  self->info->data = data;
  return EXIT_SUCCESS;
}
/*-------------------------------*/

/*----------| GETTERS |----------*/
uint64_t get_data(const table_t *self, const char *key) {
  if (self == NULL || key == NULL) {
    return EBADARG;
  }

  const keyspace_t *ks = table_find(self, key);
  if (ks == NULL) {
    return 0;
  }

  return ks->info->data;
}

uint64_t get_csize(const table_t *self) {
  if (self == NULL) {
    return 0;
  }

  return self->csize;
}

uint64_t get_msize(const table_t *self) {
  if (self == NULL) {
    return 0;
  }

  return self->msize;
}

uint64_t get_step(const table_t *self) {
  if (self == NULL) {
    return 0;
  }

  return self->step;
}

uint64_t get_seed(const table_t *self) {
  if (self == NULL) {
    return 0;
  }

  return self->seed;
}

int8_t get_state(const keyspace_t *self) {
  if (self == NULL) {
    return 0;
  }

  return self->state;
}

const char *get_key(const keyspace_t *self) {
  if (self == NULL) {
    return NULL;
  }

  return self->key;
}

uint64_t ks_get_data(const keyspace_t *self) {
  if (self == NULL || self->info == NULL) {
    return 0;
  }

  return self->info->data;
}
/*-------------------------------*/
