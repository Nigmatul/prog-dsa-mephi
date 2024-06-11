#ifndef __mymath_h
#define __mymath_h

#include <inttypes.h>
#include <stdlib.h>
#include <time.h>

#include "bool.h"

uint64_t binpowm(uint64_t num, uint64_t pow, uint64_t mod);
int32_t miller_rabin(uint64_t num, uint32_t rounds);
uint64_t find_prime(uint64_t start);

#endif // __mymath_h
