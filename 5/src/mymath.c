#include "mymath.h"

uint64_t binpowm(uint64_t num, uint64_t pow, uint64_t mod) {
  uint64_t res = 1;
  while (pow) {
    if (pow & 1) {
      res = (res * num) % mod;
    }
    num = (num * num) % mod;
    pow >>= 1;
  }
  return res;
}

int32_t check_prime(uint64_t num, uint64_t random, uint64_t helper,
                    uint32_t power) {
  uint64_t attempt = binpowm(random, helper, num);
  if (attempt == 1 || attempt == num - 1) {
    return True;
  }

  for (uint32_t i = 1; i < power; i++) {
    attempt = (attempt * attempt) % num;
    if (attempt == num - 1) {
      return True;
    }
  }

  return False;
}

int32_t miller_rabin(uint64_t num, uint32_t rounds) {
  if (num < 4) {
    return num == 2 || num == 3;
  }

  uint32_t power = 0;
  uint64_t helper = num - 1;
  while (!(helper & 1)) {
    helper >>= 1;
    power++;
  }

  srand(time(NULL));
  for (uint32_t i = 0; i < rounds; i++) {
    uint64_t random = 2 + rand() % (num - 3);
    if (check_prime(num, random, helper, power) == False) {
      return False;
    }
  }
  return True;
}

uint64_t find_prime(uint64_t start) {
  start *= 2;
  start |= 1;

  uint32_t rounds = 0;
  do {
    start += 2;
    uint64_t tmp = start;
    rounds = 0;
    while (tmp) {
      tmp >>= 1;
      rounds++;
    }
  } while (miller_rabin(start, rounds) == False);

  return start;
}
