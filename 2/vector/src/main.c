#include <stdlib.h>

#include "airport.h"
#include "parser.h"
#include "ordered_list.h"

int 
main(int argc, char **argv) {
	size_t size = 0;
	OrderedList *list = Parse(argc, argv, &size);
	Airport *airport = AirportConstruct(size, 2);
	AirportProcess(airport, list);
	AirportDestruct(airport);
	OrderedListDestruct(list);
	return EXIT_SUCCESS;
}

