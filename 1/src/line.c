#include "line.h"


Line *
lineConstruct() {
	return (Line *) calloc(1, sizeof(Line));
}


void
lineDestruct(Line *l) {
	if (l == NULL) {
		return;
	}

	lineClean(l);
	free(l);
}


int
lineFill(Line *l, size_t size) {
	l->size = size;
	l->data = (int *) calloc(size, sizeof(int));
	if (l->data == NULL && size != 0) {
		return EALLOC;
	}

	return EXIT_SUCCESS;
}


void
lineClean(Line *l) {
	if (l == NULL) {
		return;
	}
	if (l->data != NULL) {
		free(l->data);
	}
	l->size = 0;
}


int
lineCopy(Line *dest, const Line *src) {
	if (dest == NULL || src == NULL) {
		return EBADARG;
	}

	dest->size = src->size;
	memcpy(dest->data, src->data, sizeof(int) * dest->size);

	return EXIT_SUCCESS;
}


int
lineInput(Line *l) { // Is it safe? (We don`t know if ptr isn`t null)
	int size;

	printf("> Enter size of line: ");
	if (getInt(&size, NULL, NULL) == EOF) {
		return EOF;
	}

	if (lineFill(l, size) != EXIT_SUCCESS) {
		return EALLOC;
	}

	printf("> Enter elements: ");
	for (int i = 0; i < size; i++) {
		if (getInt(&l->data[i], NULL, NULL) == EOF) {
			return EOF;
		}
	}

	return EXIT_SUCCESS;
}


void
lineOutput(const Line *l) {
	printf("(%lu): {", l->size);
	for (size_t i = 0; i < l->size; i++) {
		printf(" %d", l->data[i]);
	}
	printf(" }\n");
}
