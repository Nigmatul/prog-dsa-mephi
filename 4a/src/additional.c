#include "additional.h"

int32_t check_prime(uint64_t n, uint64_t a, uint64_t d, uint32_t s);

#define STR_(X) #X
#define STR(X) STR_(X)
char *readline(FILE *stream, const char *prompt) {
  uint64_t str_len = 0;
  int32_t status = 0;

  char *str = (char *)calloc(1, sizeof(char)),
       *tmp = (char *)calloc(BUFSIZE + 1, sizeof(char));

  if (prompt != NULL) {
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

int32_t fget_int(FILE *stream, int64_t *x, const char *prompt,
                 int32_t (*filter)(int64_t x)) {

  if (stream == NULL) {
    return EBADARG;
  }

  int32_t assigned = False;

  while (!assigned) {
    if (prompt != NULL && stream == stdin) {
      fprintf(stdout, "%s", prompt);
    }

    int32_t input = fscanf(stream, "%17ld", x);
    fscanf(stream, "%*[^ \t\n]");
    int32_t flag = (filter == NULL ? True : filter(*x));

    if (input == EOF) {
      return EOF;
    } else if (input == 1 && flag) {
      assigned = True;
    } else if (input == 0 || !flag) {
      fprintf(stderr, "\n<Error> Incorrect input. Try again!\n");
      fscanf(stream, "%*[^\n]");
    }
  }

  return EXIT_SUCCESS;
}

int32_t check_bool(int64_t x) { return (x == False || x == True); }

int32_t check(int64_t x) { return (x >= 0); }

uint64_t binpowm(uint64_t n, uint64_t p, uint64_t m) {
  uint64_t res = 1;
  while (p) {
    if (p & 1) {
      res = (res * n) % m;
    }
    n = (n * n) % m;
    p >>= 1;
  }
  return res;
}

int32_t check_prime(uint64_t n, uint64_t a, uint64_t d, uint32_t s) {
  uint64_t x = binpowm(a, d, n);
  if (x == 1 || x == n - 1) {
    return True;
  }

  for (uint32_t r = 1; r < s; r++) {
    x = (x * x) % n;
    if (x == n - 1) {
      return True;
    }
  }

  return False;
}

int32_t miller_rabin(uint64_t n, uint32_t rounds) {
  if (n < 4) {
    return n == 2 || n == 3;
  }

  uint32_t s = 0;
  uint64_t d = n - 1;
  while (!(d & 1)) {
    d >>= 1;
    s++;
  }

  srand(time(NULL));
  for (uint32_t i = 0; i < rounds; i++) {
    uint64_t a = 2 + rand() % (n - 3);
    if (check_prime(n, a, d, s) == False) {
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

int32_t check_line(const char *line, const char *pattern) {
  regex_t exp;
  int32_t code = regcomp(&exp, pattern, REG_EXTENDED);
  if (code != EXIT_SUCCESS) {
    regfree(&exp);
    return EREGEX;
  }

  code = regexec(&exp, line, 0, NULL, 0);
  if (code != EXIT_SUCCESS) {
    regfree(&exp);
    return EREGEX;
  }

  regfree(&exp);
  return EXIT_SUCCESS;
}

int32_t bin_print(const char *filename) {
  if (filename == NULL) {
    return EBADARG;
  }

  int64_t elements = 0;
  if (fget_int(stdin, &elements, "> Enter amount of nums: ", check) == EOF) {
    return EOF;
  }

  FILE *ostream = fopen(filename, "wb");
  if (ostream == NULL) {
    return EFOPEN;
  }

  fwrite(BINFORMAT, sizeof(char), strlen(BINFORMAT), ostream);

  for (int64_t i = 0; i < elements; i++) {
    int64_t num = 0;
    if (fget_int(stdin, &num, "> Enter num: ", check) == EOF) {
      return EOF;
    }

    fwrite(&num, sizeof(uint64_t), 1, ostream);
  }

  fclose(ostream);

  return EXIT_SUCCESS;
}
