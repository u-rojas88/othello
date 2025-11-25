#ifndef UTIL_H__
#define UTIL_H__

#include "othello.h"

int capture(State *, int);
int legalmove(State, int);
void getithmoves(State *, int);
void getmoves(State *);
void clearmoves(State *);
int minmax(State, int, int *);
int mastermind(State);

#endif
