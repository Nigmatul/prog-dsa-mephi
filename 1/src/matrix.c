#include "matrix.h"


Matrix *
matrixConstruct() {
	return (Matrix *) calloc(1, sizeof(Matrix));
}


void
matrixDestruct(Matrix *m) {
	if (m == NULL) {
		return;
	}

	matrixClean(m);
	free(m);
}


int
matrixFill(Matrix *m, size_t size) {
	m->size = size;
	m->line = (Line *) calloc(size, sizeof(Line));
	if (m->line == NULL && size != 0) {
		return EALLOC;
	}

	return EXIT_SUCCESS;
}


void 
matrixClean(Matrix *m) {
	if (m == NULL) {
		return;
	}
	if (m->line != NULL) {
		for (size_t i = 0; i < m->size; i++) {
			lineClean(&m->line[i]);
		}
		free(m->line);
	}
	m->size = 0;
}


int
matrixCopy(Matrix *dest, const Matrix *src) {
	if (dest == NULL || src == NULL) {
		return EBADARG;
	}

	dest->size = src->size;
	for (size_t i = 0; i < dest->size; i++) {
		lineCopy(&dest->line[i], &src->line[i]);
	}

	return EXIT_SUCCESS;
}


Matrix *
matrixDuplicate(const Matrix *m) {
	if (m == NULL) {
		return NULL;
	}

	Matrix *result;
	if ((result = matrixConstruct()) == NULL) {
		return NULL;
	}

	if (matrixFill(result, m->size) != EXIT_SUCCESS) {
		matrixDestruct(result);
		return NULL;
	}

	for (size_t i = 0; i < result->size; i++) {
		if (lineFill(&result->line[i], m->line[i].size) != EXIT_SUCCESS) {
			matrixDestruct(result);
			return NULL;
		}
	}

	if (matrixCopy(result, m) != EXIT_SUCCESS) {
		matrixDestruct(result);
		return NULL;
	}

	return result;
}


int 
matrixInput(Matrix *m) {
	int size;
	
	printf("\n|<#########INPUT#########>|\n");
	printf("> Enter number of lines: ");
	if (getInt(&size, NULL, NULL) == EOF) {
		return EOF;
	}

	if (matrixFill(m, size) != EXIT_SUCCESS) {
		return EALLOC;
	}

	for (int i = 0; i < size; i++) {
		//printf("|<----------------------->|\n");
		if (lineInput(&m->line[i]) != EXIT_SUCCESS) {
			return EOF;
		}
		//printf("\n|<----------------------->|\n");
	}
	
	
	printf("\n|<#######################>|\n");
	return EXIT_SUCCESS;
}


void 
matrixOutput(const Matrix *m) {
	printf("\n|<#########OUTPUT#########>|\n");
	for (size_t i = 0; i < m->size; i++) {
		lineOutput(&m->line[i]);
	}
	printf("\n|<#######################>|\n");
}


Matrix *
process(const Matrix *m) {
	Matrix *result = matrixDuplicate(m);
	if (result == NULL) {
		return NULL;
	}

	for (size_t i = 0; i < result->size; i++) {
		size_t new_size = 0;
		for (size_t j = 0; j < result->line[i].size; j++) {
			int elem = result->line[i].data[j];
			result->line[i].data[j] = 0;

			if (!numCheck(elem)) {
				result->line[i].data[new_size++] = elem;
			}
		}

		int *tmp = (int *) realloc(result->line[i].data, sizeof(int) * new_size); 
		if (tmp == NULL && new_size != 0) {
			matrixDestruct(result);
			return NULL;
		}
	
		result->line[i].data = tmp;
		result->line[i].size = new_size;
	}

	return result;
}
