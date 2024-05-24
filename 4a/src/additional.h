#ifndef __additional_h
#define __additional_h

#include <inttypes.h>
#include <regex.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define BUFSIZE 100
#define BINFORMAT ".GIA"

#define MAX(X, Y) ((X) > (Y) ? (X) : (Y))
#define MIN(X, Y) ((X) > (Y) ? (Y) : (Y))

enum { False = 0, True = 1 };

enum { EBADARG = -1001, EOVFL, EALLOC, EFOPEN, EREGEX, ENFND, EDUP };

char *readline(FILE *stream, const char *prompt);
int32_t fget_int(FILE *stream, int64_t *x, const char *prompt,
                 int32_t (*filter)(int64_t x));

int32_t check_bool(int64_t x);
int32_t check(int64_t x);
uint64_t binpowm(uint64_t n, uint64_t p, uint64_t m);
int32_t miller_rabin(uint64_t n, uint32_t rounds);
uint64_t find_prime(uint64_t start);
int32_t check_line(const char *line, const char *pattern);
int32_t bin_print(const char *filename);

#endif // __additional_h
