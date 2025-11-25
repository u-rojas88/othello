#include <stdio.h>

#include "othello.h"
#include "util.h"
#include "bitvector.h"

#define COL       "\033[0;90m"
#define ON        "\033[1;33m"
#define RESETCOL  "\033[0m"


int
main()
{
  State state;
  othellocreate(&state);
  getmoves(&state);
  printall(state);
  printf("-------------------------------\n");
  if (state.tomove == 0) {
    transition(&state, 34);
    printf("played %d\n", 34);
  }
  else {
    transition(&state, 26);
    printf("played %d\n", 26);
  }
  getmoves(&state);
  printall(state);
}
