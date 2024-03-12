#ifndef __line_h
#define __line_h

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "additional.h"
#include "errors.h"


typedef struct Line {
	size_t size;
	int *data;
} Line;


Line * lineConstruct(); 
void lineDestruct(Line *l);
size_t lineSize();

int lineFill(Line *l, size_t size);
void lineClean(Line *l);

int lineCopy(Line *dest, const Line *src);

int lineInput(Line *l);
void lineOutput(const Line *l);

#endif
