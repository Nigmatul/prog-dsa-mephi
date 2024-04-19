#include <stdio.h>

#include "table.h"
#include "io.h"
#include "additional.h"

const char *msgs[] = {
	"1) Insert element with KEY and INFO",
	"2) Remove all elements with KEY",
	"3) Remove element with KEY and RELEASE",
	"4) Find elements with KEY",
	"5) Collect garbage",
	"6) Print",
	"7) Import table from FILENAME",
	"8) Exit"
};


int32_t (*menu[])(Table *) = {
	D_TableInsert,
	D_TableRemoveKey,
	D_TableRemove,
	D_TableFind,
	D_TableGarbageCollect,
	D_TablePrint,
	D_TableImport,
	NULL
};


int32_t
checkMenu(int64_t x) {
	return 1 <= x && (uint64_t) x <= sizeof(msgs) / sizeof(char *);
}


int32_t
dialog(Table *self) {
	if (self == NULL) {
		return EBADARG;
	}
	
	int32_t exit_code = False;
	while (!exit_code) {
		printf("\n<---------MENU--------->\n");
		for (uint64_t i = 0; i < sizeof(msgs) / sizeof(char *); i++) {
			printf("%s\n", msgs[i]);
		}

		int64_t option = 0;
		if (getInt(&option, "> Enter option: ", checkMenu) == EOF) {
			exit_code = True;
			break;
		}

		if (menu[option - 1] == NULL || menu[option - 1](self) == EOF) {
			exit_code = True;
			break;
		}
	}

	return EXIT_SUCCESS;
}


int32_t
main(void) {
	int64_t msize = 0;
	if (getInt(&msize, "> Enter MSIZE: ", checkPositive) == EOF) {
		return EOF;
	}

	Table *table = TableConstruct((int64_t) msize);
	if (table == NULL) {
		fprintf(stderr, "\n<ERROR> Memory allocation failure\n");
		return EALLOC;
	}

	dialog(table);
	TableDestruct(table);
	
	return EXIT_SUCCESS;
}
