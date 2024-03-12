#include "additional.h"

int
numCheck(int x) {
	int prev = x % 10;
	while (x > 0) {
		int d = x % 10;
		if (d > prev) {
			return 1;
		}
		prev = d;
		x /= 10;
	}

	return 0;
}


int
getInt(int* x, const char *prompt, int (*filter)(int x)) {
    int assigned = 0;
    while (!assigned) {
		if (prompt != NULL) {
			printf("%s", prompt);
		}

        int input = scanf("%8d", x);
        scanf("%*[^ \t\n]");
		int flag = (filter == NULL ? 0 : filter(*x));

        if (input == EOF) {
            return EOF;
        } else if (input == 1 && !flag) {
            assigned = 1;
        } else if (input == 0 || flag) {
            printf("\n<Error> Incorrect input. Try again!\n");
            scanf("%*[^\n]");
        }
    }

    return EXIT_SUCCESS;
}
