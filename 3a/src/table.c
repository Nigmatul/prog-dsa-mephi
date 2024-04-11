#include "table.h"

typedef struct KeySpace {
	int32_t busy;
	uint64_t key;
	uint64_t release;
	uint64_t info;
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
		self->ks[i].busy = False;
	}
	self->csize = 0;
}


int32_t
TableInsert(Table *self, uint64_t key, uint64_t info) {
	if (self == NULL || self->ks == NULL) {
		return EBADARG;
	}

	if (self->csize + 1 > self->msize) {
		return EOVFL;
	}
	
	for (uint64_t i = 0; i < self->msize; i++) {
		if (self->ks[i].busy == False) {
			self->ks[i].busy = True;
			self->ks[i].key = key;
			self->ks[i].info = info;
			self->csize++;
			break;
		}
	}

	uint64_t cnt = 1;
	for (uint64_t i = 0; i < self->msize; i++) {
		if (self->ks[i].busy == True && self->ks[i].key == key) {
			self->ks[i].release = cnt++;
		}
	}

	return EXIT_SUCCESS;
}


int32_t 
TableRemoveKey(Table *self, uint64_t key) {
	if (self == NULL || self->ks == NULL) {
		return EBADARG;
	}

	for (uint64_t i = 0; i < self->msize; i++) {
		if (self->ks[i].busy == True && self->ks[i].key == key) {
			self->ks[i].busy = False;
			self->csize--;
		}
	}
	
	return EXIT_SUCCESS;
}


int32_t 
TableRemove(Table *self, uint64_t key, uint64_t release) {
	if (self == NULL || self->ks == NULL) {
		return EBADARG;
	}

	for (uint64_t i = 0; i < self->msize; i++) {
		if (self->ks[i].busy == True && self->ks[i].key == key && self->ks[i].release == release) {
			self->ks[i].busy = False;
			self->csize--;
			break;
		}
	}

	uint64_t cnt = 1;
	for (uint64_t i = 0; i < self->msize; i++) {
		if (self->ks[i].busy == True && self->ks[i].key == key) {
			self->ks[i].release = cnt++;
		}
	}

	return EXIT_SUCCESS;
}


Table *
TableFind(const Table *self, uint64_t key) {
	if (self == NULL || self->ks == NULL) {
		return NULL;
	}

	uint64_t cnt = 0;
	for (uint64_t i = 0; i < self->msize; i++) {
		if (self->ks[i].busy == True && self->ks[i].key == key) {
			cnt++;
		}
	}

	Table *found = TableConstruct(cnt);
	if (found == NULL) {
		return NULL;
	}

	for (uint64_t i = 0; i < self->msize; i++) {
		if (self->ks[i].busy == True && self->ks[i].key == key) {
			TableInsert(found, key, self->ks[i].info);
		}
	}

	return found;
}


int32_t 
TableGarbageCollect(Table *self) {
	if (self == NULL || self->ks == NULL) {
		return EBADARG;
	}

	if (self->csize != 0) {
		uint64_t i = 0, j = self->msize - 1;
		while (i < j) {
			for ( ; self->ks[i].busy != False && i < j; i++);
			for ( ; self->ks[j].busy != True && i < j; j--);

			if (i < j) {
				self->ks[i] = self->ks[j];
				self->ks[j].busy = False;
			}
		}
	}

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
		printf("№%lu\t||%-6d|%-6lu|%-6lu|%-6lu||\n", 
			i, 							 
			self->ks[i].busy, 
			self->ks[i].key, 
			self->ks[i].release, 
			self->ks[i].info
		);
		printf("<------------------------------------->\n");
	}
	printf("\n");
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

	uint64_t key = 0, info = 0;
	TableClean(self);
	char *line = NULL;
	while ((line = readline(NULL, istream)) != NULL) {
		if (checkLine(line, PATTERN) == EXIT_SUCCESS) {
			if (parse(line, &key, &info) == EXIT_SUCCESS) {
				int32_t code = TableInsert(self, key, info);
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
