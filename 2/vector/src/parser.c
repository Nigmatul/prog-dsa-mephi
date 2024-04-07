#include "parser.h"

Person *
ParsePerson(char *str) {
	Person *p = (Person *) calloc(1, sizeof(Person));
	if (p == NULL) {
		return NULL;
	}

	char *tmp = strtok(str, "/");
	p->id = strdup(tmp);

	tmp = strtok(NULL, "/");
	p->ta = strtol(tmp, NULL, 10);

	tmp = strtok(NULL, "/");
	p->ts = strtol(tmp, NULL, 10);

	return p;
}


OrderedList * 
Parse(int argc, char **argv, size_t *terminals) {
	if (argc == 1) {
		return NULL;
	}

	*terminals = strtol(argv[1], NULL, 10);
	
	OrderedList *list = OrderedListConstruct();
	if (list == NULL) {
		return NULL;
	}
	
	for (size_t i = 2; i < (size_t) argc; i++) {
		Person *p = ParsePerson(argv[i]);
		if (OrderedListInsert(list, p) == ERROR) {
			OrderedListDestruct(list);
			return NULL;
		}
	}

	return list;
}
