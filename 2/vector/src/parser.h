#ifndef __parser_h
#define __parser_h

#include <stdlib.h>

#include "ordered_list.h"
#include "person.h"
#include "errors.h"

OrderedList * Parse(int argc, char **argv, size_t *size);

#endif // __parser_h
