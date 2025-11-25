#include <stdio.h>
#include <limits.h>
#include <string.h>
#include <stdlib.h>

#include "bitvector.h"
#include "util.h"
#include "othello.h"

static int rules[] = {1, N, N-1, N+1};

static int look(State *, int, int);
static int min(int, int);
static int max(int, int);
static int maxvalue(State, int, int);
static int minvalue(State, int, int);
static State * statecopy(State);

int
legalmove(State state, int index)
{
  for (int j = 0; j < sizeof(rules)/sizeof(rules[0]); ++j)
    if (look(&state, rules[j], index))
      return j;

  return -1;
}

int
look(State *state, int step, int index)
{
  int cursor, found = 0;

  for (int i = 0; i < 2; ++i, step *= -1) {
    cursor = index;
    while ((cursor+step) >= 0 && (cursor+step) < N*N 
        && (cursor%N==0 ? (step+1)%N != 0 : 1) && (cursor%N==7 ? (step-1)%N != 0 : 1)
        && getbit(state->board[!state->tomove], cursor+=step)
      );
    if (getbit(state->board[state->tomove], cursor) || getbit(state->board[!state->tomove], cursor) || cursor - step == index)
      continue;
    setbit(&state->moves, cursor);
    found = 1;
  }

  return found;
}

int
capture(State *state, int index)
{
  int cursor, captures = 0;

  for (int j = 0; j < sizeof(rules)/sizeof(rules[0]); ++j)
    for (int i = 0, step = rules[j]; i < 2; ++i, step *= -1) {
      cursor = index;
      while ((cursor+step) >= 0 && (cursor+step) < N*N 
          && (cursor%N==0 ? (step+1)%N != 0 : 1) && (cursor%N==7 ? (step-1)%N != 0 : 1)
          && getbit(state->board[!state->tomove], cursor+=step)
        );
      if (getbit(state->board[state->tomove], cursor) && cursor - step != index)
        while ((cursor-=step) != index) {
          flipbit(&state->board[!state->tomove], cursor);
          setbit(&state->board[state->tomove], cursor);
          captures++;
        }
    }
  setbit(&state->board[state->tomove], index);

  return 2*captures+1;
}

void
getithmoves(State *state, int index)
{
  for (int j = 0; j < sizeof(rules)/sizeof(rules[0]); ++j)
    look(state, rules[j], index);
}

void
getmoves(State *state)
{
  for (int i = 0; i < N*N; ++i)
    if (getbit(state->board[state->tomove], i))
      getithmoves(state, i);
}

void
clearmoves(State *state)
{
  for (int i=0; i < 8; ++i)
    *(state->moves.bits + i) = 0;
}

int
max(int a, int b)
{
  return (a > b) ? a : b;
}

int
min(int a, int b)
{
  return (a > b) ? b : a;
}

State *
statecopy(State src)
{
  State *dest = malloc(sizeof(State));
  
  bvcreate(&dest->board[0], N);
  bvcreate(&dest->board[1], N);
  bvcreate(&dest->moves, N);
  memcpy(dest->board[0].bits, src.board[0].bits, N);
  memcpy(dest->board[1].bits, src.board[1].bits, N);
  memcpy(dest->moves.bits, src.moves.bits, N);
  dest->score = src.score;
  dest->tomove = src.tomove;
  dest->utility = src.utility;

  return dest;
}

int
minvalue(State state, int depth, int player)
{
  int value = INT_MAX;
  State *statecpy;

  if (depth == 0 || gameover(state))
    return utility(state, player);
  statecpy = statecopy(state);
  getmoves(statecpy);
  for (int i = 0; i < N*N; ++i)
    if (getbit(statecpy->moves, i)) {
      transition(statecpy, i);
      value = min(value, maxvalue(*statecpy, --depth, player));
    }
  othellodestroy(statecpy);
  free(statecpy);
  
  return value;
}

int
maxvalue(State state, int depth, int player)
{
  int value = INT_MIN;
  State *statecpy;

  if (depth == 0 || gameover(state))
    return utility(state, player);
  statecpy = statecopy(state);
  getmoves(statecpy);
  for (int i = 0; i < N*N; ++i)
    if (getbit(statecpy->moves, i)) {
      transition(statecpy, i);
      value = max(value, minvalue(*statecpy, --depth, player));
    }
  othellodestroy(statecpy);
  free(statecpy);

  return value;
}

int
minmax(State state, int depth, int *move)
{
  int player = state.tomove, value = INT_MIN, tmp;

  for (int i = 0; i < N*N; ++i)
    if (getbit(state.moves, i)) {
      value = max(value, tmp=maxvalue(state, depth, player));
      if (tmp == value)
        *move = i;
    }
  
  return value;
}

int
mastermind(State state)
{
  int corners[] = {0, 7, 56, 63}, move;

  for (int i=0; i < sizeof(corners)/sizeof(corners[0]); ++i)
    if (getbit(state.moves, corners[i]))
      return corners[i];
  minmax(state, 2, &move);

  return move;
}

