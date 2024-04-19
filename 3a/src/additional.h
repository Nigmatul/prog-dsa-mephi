#ifndef __additional_h
#define __additional_h

#include <stdio.h>
#include <stdlib.h>
#include <inttypes.h>
#include <string.h>
#include <regex.h>

#define BUFSIZE 100

enum { False = 0, True = 1 };

enum { EBADARG = -1001, EOVFL, EALLOC, EFOPEN, EREGEX, ENFND};

char * readline(const char *prompt, FILE *stream);
int32_t getInt(int64_t *x, const char *prompt, int32_t (*filter)(int64_t x));

int32_t checkLine(const char *line, const char *pattern);
int32_t checkPositive(int64_t x);

#endif // __additional_h
