#include "table.h"

typedef struct Item {
	uint64_t data;
} Item;

typedef struct KeySpace {
	int8_t busy;
	uint64_t key;
	uint64_t release;
	Item *info;
} KeySpace;

typedef struct Table {
	KeySpace *ks;
	uint64_t msize; // max
	uint64_t csize; // current
} Table;


int32_t parse(const char *str, uint64_t *key, uint64_t *info);


Table *
TableConstruct(uint64_t msize) {
	Table *self = (Table *) calloc(1, sizeof(Table));
	if (self == NULL) {
		return NULL;
	}

	self->msize = msize;
	self->ks = (KeySpace *) calloc(msize, sizeof(KeySpace));
	if (self->ks == NULL && msize != 0) {
		free(self);
		return NULL;
	}

	return self;
}


void
TableDestruct(Table *self) {
	if (self == NULL) {
		return;
	}
	
	TableClean(self);
	if (self->ks != NULL) {
		free(self->ks);
	}
	
	free(self);
}


void
TableClean(Table *self) {
	if (self == NULL || self->ks == NULL) {
		return;
	}

	for (uint64_t i = 0; i < self->msize; i++) {
		Item *info = KeySpaceGetInfo(self->ks + i);
		if (info != NULL) {
			free(info);
		}
	}
	self->csize = 0;
}


int32_t
TableInsert(Table *self, uint64_t key, uint64_t data) {
	if (self == NULL || self->ks == NULL) {
		return EBADARG;
	}

	if (self->csize == self->msize) {
		TableGarbageCollect(self);
		if (self->csize == self->msize) {
			return EOVFL;
		}
	}

	Item *info = (Item *) calloc(1, sizeof(Item));
	if (info == NULL) {
		return EALLOC;
	}
	info->data = data;

	
	KeySpaceSetBusy(self->ks + self->csize, True);
	KeySpaceSetKey(self->ks + self->csize, key);
	KeySpaceSetRel(self->ks + self->csize, TableFindLastRel(self, key) + 1);
	KeySpaceSetInfo(self->ks + self->csize, info);

	self->csize++;
	
	return EXIT_SUCCESS;
}


int32_t 
TableRemoveKey(Table *self, uint64_t key) {
	if (self == NULL || self->ks == NULL) {
		return EBADARG;
	}

	for (uint64_t i = 0; i < self->csize; i++) {
		if (KeySpaceGetBusy(self->ks + i) == True && KeySpaceGetKey(self->ks + i) == key) {
			KeySpaceSetBusy(self->ks + i, False);
			free(KeySpaceGetInfo(self->ks + i));
			KeySpaceSetInfo(self->ks + i, NULL);
		}
	}
	
	return EXIT_SUCCESS;
}


int32_t 
TableRemove(Table *self, uint64_t key, uint64_t release) {
	if (self == NULL || self->ks == NULL) {
		return EBADARG;
	}

	KeySpace *item = TableFindElement(self, key, release);
	if (item == NULL) {
		return ENFND;
	}

	KeySpaceSetBusy(item, False);
	free(KeySpaceGetInfo(item));
	KeySpaceSetInfo(item, NULL);

	return EXIT_SUCCESS;
}


uint64_t
TableFindLastRel(const Table *self, uint64_t key) {
	if (self == NULL || self->ks == NULL) {
		return EBADARG;
	}

	for (uint64_t i = 1; i <= self->csize; i++) {
		uint64_t index = self->csize - i;
		if (KeySpaceGetBusy(self->ks + index) == True && KeySpaceGetKey(self->ks + index) == key) {
			return KeySpaceGetRel(self->ks + index);
		}
	}

	return 0;
}


KeySpace *
TableFindElement(const Table *self, uint64_t key, uint64_t release) {
	if (self == NULL || self->ks == NULL) {
		return NULL;
	}

	for (uint64_t i = 0; i < self->csize; i++) {
		if (KeySpaceGetBusy(self->ks + i) == True && 
				KeySpaceGetKey(self->ks + i) == key && 
				KeySpaceGetRel(self->ks + i) == release) {
			return self->ks + i;
		}
	}

	return NULL;
}


Table *
TableFindAll(const Table *self, uint64_t key) {
	if (self == NULL || self->ks == NULL) {
		return NULL;
	}

	uint64_t size = TableCountElements(self, key);
	Table *found = TableConstruct(size);
	if (found == NULL) {
		return NULL;
	}

	for (uint64_t i = 0; i < self->csize; i++) {
		if (KeySpaceGetBusy(self->ks + i) == True && KeySpaceGetKey(self->ks + i) == key) {
			Item *info = KeySpaceGetInfo(self->ks + i);
			TableInsert(found, key, info->data);
		}
	}

	return found;
}


int32_t 
TableGarbageCollect(Table *self) {
	if (self == NULL || self->ks == NULL) {
		return EBADARG;
	}

	uint64_t i = 0, j = 0;
	for (; i < self->csize; i++) {
		if (KeySpaceGetBusy(self->ks + i) == True) {
			if (i != j) {
				self->ks[j] = self->ks[i];
				KeySpaceSetBusy(self->ks + i, False);
				KeySpaceSetInfo(self->ks + i, NULL);
			}
			j++;
		}
	}
	self->csize = j;

	return EXIT_SUCCESS;
}


int32_t
TableImport(Table *self, const char *filename) {
	if (self == NULL || self->ks == NULL || filename == NULL) {
		return EBADARG;
	}

	FILE *istream = fopen(filename, "r");
	if (istream == NULL) {
		return EFOPEN;
	}

	uint64_t key = 0, data = 0;
	TableClean(self);
	char *line = NULL;
	while ((line = readline(NULL, istream)) != NULL) {
		if (checkLine(line, PATTERN) == EXIT_SUCCESS) {
			if (parse(line, &key, &data) == EXIT_SUCCESS) {
				int32_t code = TableInsert(self, key, data);
				if (code != EXIT_SUCCESS) {
					fclose(istream);
					free(line);
					return code;
				}
			} else {
				fprintf(stderr, "\n<ERROR> Parsing failure\n");
			}
		} else {
			fprintf(stderr, "\n<ERROR> Wrong input format\n");
		}
		free(line);
	}

	fclose(istream);
	return EXIT_SUCCESS;
}


int32_t
TablePrint(const Table *self) {
	if (self == NULL || self->ks == NULL) {
		return EBADARG;
	}

	if (self->msize == 0) {
		return EXIT_SUCCESS;
	}

	printf("\n<------------------------------------->\n");
	printf("Msize = %lu\nCsize = %lu\n", self->msize, self->csize);
	printf("<------------------------------------->\n");
	
	for (uint64_t i = 0; i < self->msize; i++) {
		KeySpace *item = self->ks + i;
		printf("№%lu\t||%-6d|%-6lu|%-6lu|%-6lu||\n", 
			i, 							 
			item->busy, 
			item->key, 
			item->release, 
			(item->info == NULL ? 0 : item->info->data)
		);
		printf("<------------------------------------->\n");
	}
	printf("\n");
	return EXIT_SUCCESS;
}


uint64_t
TableCountElements(const Table *self, uint64_t key) {
	uint64_t cnt = 0;
	for (uint64_t i = 0; i < self->csize; i++) {
		if (KeySpaceGetBusy(self->ks + i) == True && KeySpaceGetKey(self->ks + i) == key) {
			cnt++;
		}
	}

	return cnt;
}

// <---------------------------------------------->
int32_t
KeySpaceSetBusy(KeySpace *item, int8_t busy) {
	if (item == NULL) {
		return EBADARG;
	}

	item->busy = busy;
	return EXIT_SUCCESS;
}


int32_t
KeySpaceSetKey(KeySpace *item, uint64_t key) {
	if (item == NULL) {
		return EBADARG;
	}

	item->key = key;
	return EXIT_SUCCESS;
}

int32_t
KeySpaceSetRel(KeySpace *item, uint64_t release) {
	if (item == NULL) {
		return EBADARG;
	}

	item->release = release;
	return EXIT_SUCCESS;
}

int32_t
KeySpaceSetInfo(KeySpace *item, Item *info) {
	if (item == NULL) {
		return EBADARG;
	}
	
	item->info = info;
	return EXIT_SUCCESS;
}

int8_t
KeySpaceGetBusy(KeySpace *item) {
	if (item == NULL) {
		return 0;
	}

	return item->busy;
}

uint64_t
KeySpaceGetKey(KeySpace *item) {
	if (item == NULL) {
		return 0;
	}

	return item->key;
}

uint64_t
KeySpaceGetRel(KeySpace *item) {
	if (item == NULL) {
		return 0;
	}

	return item->release;
}

Item *
KeySpaceGetInfo(KeySpace *item) {
	if (item == NULL) {
		return NULL;
	}
	
	return item->info;
}


/* PARSE */
/* ################################################################### */
int32_t
parse(const char *str, uint64_t *key, uint64_t *info) {
	char *tmp = strdup(str);
	if (tmp == NULL) {
		return EALLOC;	
	}

	char *k = NULL;
	char *i = NULL;


	k = strtok(tmp, ";");
	sscanf(k, "%lu", key);

	i = strtok(NULL, ";");
	sscanf(i, "%lu", info);

	free(tmp);
	return EXIT_SUCCESS;
}
/* ################################################################### */
