#include "additional.h"

int32_t check_prime(uint64_t n, uint64_t a, uint64_t d, uint32_t s);

#define STR_(X) #X
#define STR(X) STR_(X)
char *readline(const char *prompt, FILE *stream) {
  uint64_t str_len = 0;
  int32_t status = 0;

  char *str = (char *)calloc(1, sizeof(char)),
       *tmp = (char *)calloc(BUFSIZE + 1, sizeof(char));

  if (prompt != NULL && stream == stdin) {
    printf("%s", prompt);
  }

  fscanf(stream, "%*[\n]");
  do {
    status = fscanf(stream, "%" STR(BUFSIZE) "[^\n]", tmp);
    if (status == 1) {
      str_len += strlen(tmp);
      str = (char *)realloc(str, (str_len + strlen(tmp) + 1) * sizeof(char));
      strcat(str, tmp);
    } else if (status == EOF && str_len != 0) {
      status = 1;
      clearerr(stream);
    }
  } while (status == 1);

  free(tmp);
  if (status == EOF) {
    if (stream == stdin) {
      printf("\n");
    }
    free(str);
    return NULL;
  }
  fscanf(stream, "%*c");
  return str;
}

int32_t get_int(int64_t *x, const char *prompt, int32_t (*filter)(int64_t x)) {
  int32_t assigned = False;

  while (!assigned) {
    if (prompt != NULL) {
      printf("%s", prompt);
    }

    int32_t input = scanf("%17ld", x);
    scanf("%*[^ \t\n]");
    int32_t flag = (filter == NULL ? True : filter(*x));

    if (input == EOF) {
      return EOF;
    } else if (input == 1 && flag) {
      assigned = True;
    } else if (input == 0 || !flag) {
      printf("\n<Error> Incorrect input. Try again!\n");
      scanf("%*[^\n]");
    }
  }

  return EXIT_SUCCESS;
}

int32_t check_positive(int64_t x) { return x > 0; }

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
