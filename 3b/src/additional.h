#ifndef __additional_h
#define __additional_h

#include <inttypes.h>
#include <regex.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define BUFSIZE 100

enum { False = 0, True = 1 };

enum { EBADARG = -1001, EOVFL, EALLOC, EFOPEN, EREGEX, ENFND, EDUP };

char *readline(const char *prompt, FILE *stream);
int32_t get_int(int64_t *x, const char *prompt, int32_t (*filter)(int64_t x));

int32_t check_positive(int64_t x);
uint64_t binpowm(uint64_t num, uint64_t pow, uint64_t mod);
int32_t miller_rabin(uint64_t num, uint32_t rounds);
uint64_t find_prime(uint64_t start);

#endif // __additional_h
