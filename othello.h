#ifndef OTHELLO_H__
#define OTHELLO_H__

#include "bitvector.h"

#define TLCAP     10
#define PLAYERS   2
#define N         8

typedef struct {
  bitvector board[PLAYERS];
  bitvector moves;
  int tomove;
  int score;
  int utility;
} State;

typedef struct {
  unsigned char *tl;
  int capacity;
  int sz;
} Timeline;

void othellocreate(State *, int);
void othellodestroy(State *);
bitvector moves(const State);
int gameover(const State);
int tomove(const State);
int transition(State *, unsigned);
int utility(State, int);

#endif
