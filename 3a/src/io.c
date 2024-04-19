#include "io.h"

int32_t 
D_TableInsert(Table *self) {
	if (self == NULL) {
		return EBADARG;
	}

	int64_t key = 0;
	if (getInt((int64_t *) &key, "> Enter KEY: ", checkPositive) == EOF) {
		return EOF;
	}

	int64_t info = 0;
	if (getInt((int64_t *) &info, "> Enter INFO: ", checkPositive) == EOF) {
		return EOF;
	}

	int32_t code = TableInsert(self, key, info);
	if (code == EBADARG) {
		fprintf(stderr, "\n<ERROR> Bad argument passed\n");
	}

	if (code == EOVFL) {
		fprintf(stderr, "\n<ERROR> Not enough space to insert element\n");
	}

	return code;
}


int32_t 
D_TableRemoveKey(Table *self) {
	if (self == NULL) {
		return EBADARG;
	}

	int64_t key = 0;
	if (getInt((int64_t *) &key, "> Enter KEY: ", checkPositive) == EOF) {
		return EOF;
	}
	
	int32_t code = TableRemoveKey(self, key);
	if (code == EBADARG) {
		fprintf(stderr, "\n<ERROR> Bad argument passed\n");
	}

	return code;
}


int32_t
D_TableRemove(Table *self) {
	if (self == NULL) {
		return EBADARG;
	}

	uint64_t key = 0;
	if (getInt((int64_t *) &key, "> Enter KEY: ", checkPositive) == EOF) {
		return EOF;
	}

	uint64_t release = 0;
	if (getInt((int64_t *) &release, "> Enter RELEASE: ", checkPositive) == EOF) {
		return EOF;
	}

	int32_t code = TableRemove(self, key, release);
	if (code == EBADARG) {
		fprintf(stderr, "\n<ERROR> Bad argument passed\n");
	}

	return code;
}


int32_t 
D_TableFind(Table *self) {
	if (self == NULL) {
		return EBADARG;
	}

	int64_t key = 0;
	if (getInt((int64_t *) &key, "> Enter KEY: ", checkPositive) == EOF) {
		return EOF;
	}
	
	Table *table = TableFindAll(self, key);
	if (table == NULL) {
		fprintf(stderr, "\n<ERROR> Memory allocation failure\n");
		return EALLOC;
	}
	
	printf("\n<------FOUND------>\n");
	TablePrint(table);
	printf("<------FOUND------>\n");

	TableDestruct(table);

	return EXIT_SUCCESS;

}


int32_t 
D_TableGarbageCollect(Table *self) {
	if (self == NULL) {
		return EBADARG;
	}
	
	int32_t code = TableGarbageCollect(self);
	if (code == EBADARG) {
		fprintf(stderr, "\n<ERROR> Bad argument passed\n");
	}
	
	return code;
}


int32_t 
D_TablePrint(Table *self) {
	if (self == NULL) {
		return EBADARG;
	}

	int32_t code = TablePrint(self);
	if (code == EBADARG) {
		fprintf(stderr, "\n<ERROR> Bad argument passed\n");
	}
	
	return code;
}


int32_t 
D_TableImport(Table *self) {
	if (self == NULL) {
		return EBADARG;
	}

	char *filename = readline("> Enter FILENAME: ", stdin);
	if (filename == NULL) {
		return EOF;
	}

	int32_t code = TableImport(self, filename);
	if (code == EBADARG) {
		fprintf(stderr, "\n<ERROR> Bad argument passed\n");
	}

	if (code == EFOPEN) {
		fprintf(stderr, "\n<ERROR> File opening failure\n");
	}

	if (code == EOVFL) {
		fprintf(stderr, "\n<ERROR> Not enough space to insert element\n");
	}
	
	free(filename);
	
	return EXIT_SUCCESS;
}
