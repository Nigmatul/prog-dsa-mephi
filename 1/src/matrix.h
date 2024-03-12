#ifndef __matrix_h
#define __matrix_h

#include <stdlib.h>
#include <stdio.h>

#include "line.h"
#include "additional.h"
#include "errors.h"


typedef struct Matrix {
	size_t size;
	Line *line;
} Matrix;



Matrix * matrixConstruct();
void matrixDestruct(Matrix *m);
size_t matrixSize();

int matrixFill(Matrix *m, size_t size);
void matrixClean(Matrix *m);

int matrixCopy(Matrix *dest, const Matrix *src);
Matrix * matrixDuplicate(const Matrix *m);

int matrixInput(Matrix *m);
void matrixOutput(const Matrix *m);

Matrix * process(const Matrix *m);

#endif
