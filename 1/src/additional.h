#ifndef __additional_h
#define __additional_h

#include <stdio.h>
#include <stdlib.h>

#include "errors.h"


int numCheck(int x);
int getInt(int* x, const char *prompt, int (*filter)(int x));

#endif
