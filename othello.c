#include <stdlib.h>
#include <time.h>

#include "othello.h"
#include "bitvector.h"
#include "util.h"

#define CORNER 10
#define PARITY 5
#define MOBILITY 7
#define PIECES 1
#define STABILITY 4

void
othellocreate(State *state, int ftomove)
{
  bvcreate(&state->board[0], N);
  bvcreate(&state->board[1], N);
  bvcreate(&state->moves, N);
  state->score = 0;
  state->utility = 0;
  if (ftomove != -1)
    state->tomove = ftomove;
  else {
    srand(time(NULL));
    state->tomove = rand() & 1;
  }
  setbit(&state->board[0], (N-1) * (N/2) - 1);
  setbit(&state->board[0], (N+1) * (N/2));
  setbit(&state->board[1], (N-1) * (N/2));
  setbit(&state->board[1], (N+1) * (N/2) - 1);
}

void
othellodestroy(State *state)
{
  bvdestroy(&state->board[0]);
  bvdestroy(&state->board[1]);
  bvdestroy(&state->moves);
}

bitvector
moves(const State state)
{
  return state.moves;
}

int
tomove(const State state)
{
  return state.tomove;
}

int
transition(State *state, unsigned moveto)
{
  int captures;

  captures = capture(state, moveto);
  state->score += (state->tomove) ? -1*captures : captures;
  state->tomove = !state->tomove;
  clearmoves(state);

  return 0;
}

int
utility(State state, int player)
{
  int corners = 0, pieces = 0, mobility = 0;

  for (int i = 0; i < N*N; ++i)
    if (getbit(state.board[player], i)) {
      if (i == 0 || i == 7 || i == 56 || i == 63)
        corners++;
      pieces++;
    }
  for (int i = 0; i < N*N; ++i)
    if (getbit(state.board[!player], i))
      pieces--;
  getmoves(&state);
  for (int i = 0; i < N*N; ++i)
    if (getbit(state.board[player], i))
      mobility++;

  return CORNER*corners + pieces*PIECES + mobility*MOBILITY;
}

int
gameover(const State state)
{
  for (int i = 0; i < N; ++i)
    if ((*(state.board[0].bits + i) | *(state.board[1].bits + i)) != (unsigned char)~0)
      return 0;

  return 1;
}
