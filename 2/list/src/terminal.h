#ifndef __terminal_h
#define __terminal_h

#include "queue.h"
#include "person.h"
#include "errors.h"

typedef struct Terminal Terminal;

int TerminalInit(Terminal *self);
void TerminalDeinit(Terminal *self);

int TerminalArrive(Terminal *self, Person *p);
int TerminalLeave(Terminal *self);

void TerminalPrint(Terminal *self);

size_t TerminalGetSize(Terminal *self);
size_t TerminalGetTL(Terminal *self);
size_t TerminalSizeOf();

#endif // __terminal_h
