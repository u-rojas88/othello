#include <ncurses.h>
#include <stdio.h>

#include "../othello.h"
#include "../util.h"

#define GAME_HEIGHT   37
#define GAME_WIDTH    100
#define AI 1
#define P1 2
#define P2 4
#define PAIR_P1 1
#define PAIR_P2 2
#define PAIR_SCORE 3
#define PAIR_BORDER 4
#define PAIR_P1_ICON 5
#define PAIR_P2_ICON 6

static unsigned argparse(int, char **);
static void displayhelp();
static int _atoi(char *);
static void drawboard(WINDOW *, int, int, int);
static void drawpieces(WINDOW *, bitvector *);
static void drawscore(WINDOW *, int);
static int getsquare(int, int, int, int, int, int);
static void drawtomove(WINDOW *, int, int);

void
drawtomove(WINDOW *wtomove, int tomove, int ai)
{
  mvwprintw(wtomove, 0, 0, "to move: ");
  if (tomove == 0) {
    wattron(wtomove, A_BOLD | A_UNDERLINE | COLOR_PAIR(PAIR_SCORE));
    wprintw(wtomove, " P1 ");
    wattroff(wtomove, A_BOLD | A_UNDERLINE | COLOR_PAIR(PAIR_SCORE));
  }
  else
    wprintw(wtomove, " P1 ");
  wprintw(wtomove, " ");
  if (tomove) {
    wattron(wtomove, A_BOLD | A_UNDERLINE | COLOR_PAIR(PAIR_SCORE));
    wprintw(wtomove, ai ? " P2 (cpu) ": " P2 ");
    wattroff(wtomove, A_BOLD | A_UNDERLINE | COLOR_PAIR(PAIR_SCORE));
  }
  else {
    wprintw(wtomove, ai ? " P2 (cpu) ": " P2 ");
  }
  wprintw(wtomove, " ");
}
int
getsquare(int bh, int bw, int sx, int sy, int mx, int my)
{
  if (my >= sy && my <= sy+bh-1 && mx >= sx && mx <= sx+bw-1)
    return N*((my-sy)/(bh/N)) + (mx-sx)/(bw/N);

  return -1;
}

void
drawscore(WINDOW *wscore, int score)
{
  wattron(wscore, A_BOLD | COLOR_PAIR(PAIR_SCORE));
  mvwprintw(wscore, 0, 8, "%2d ", (score < 0) ? -1*score : score);
  if (score > 0)
    wattron(wscore, COLOR_PAIR(PAIR_P1));
  else if (score < 0)
    wattron(wscore, COLOR_PAIR(PAIR_P2));
  wprintw(wscore, " ");
  wattrset(wscore, A_NORMAL);
}

void
drawboard(WINDOW *wboard, int height, int width, int squares)
{
  box(wboard, 0, 0);
  wattron(wboard, COLOR_PAIR(PAIR_BORDER) | A_BOLD);
  for (int i = 0; i <= squares; ++i)
    mvwhline(wboard, height/squares*i, 0, '*', width);
  for (int i = 0; i <= squares; ++i)
    mvwvline(wboard, 0, width/squares*i, '*', height);
  wattroff(wboard, COLOR_PAIR(PAIR_BORDER) | A_BOLD);
  wmove(wboard, 0,78);
}

void
drawpieces(WINDOW *wboard, bitvector *board)
{
  int bh = GAME_HEIGHT-3, bw = GAME_WIDTH*0.8+1;
  int sh = bh/N, sw = bw/N;
  int ph = sh*0.75, pw = sw*0.75;

  for (int i = 0; i < 2; ++i) {
    wattron(wboard, (i) ? COLOR_PAIR(PAIR_P2) : COLOR_PAIR(PAIR_P1));
    for (int j = 0; j < N*N; ++j)
      if (*(board[i].bits + (j >> 3)) & (1 << (j & 0x07))) {
        for (int y = 0; y < ph; ++y) {
          wmove(wboard, (j >> 3)*sh + (sh-ph+1)/2 + y, (j & 0x07)*sw + (sw-pw+1)/2);
          for (int x = 0; x < pw; ++x)
            wprintw(wboard, " ");
        }
      }
    wattroff(wboard, A_NORMAL);
  }
}

int
_atoi(char *s)
{
  int result = 0;

  for (; *s <= 0 && *s >= 9; s++)
    result = 10*result + (*s-'0');
  if (*s == '\0')
    return 0;
  
  return result;
}

void
displayhelp()
{
  printf("Usage: ./game [OPTIONS]\n\n");  
  printf("\t%s\tEnables single player mode.\n", "-a");
  printf("\t%s\tPlayer one (you) goes first.\n", "-p1");
  printf("\t%s\tPlayer two (human or AI) goes first.\n", "-p2");
  printf("\t-h\tDisplay help options.\n", "-h");
}

unsigned
argparse(int argc, char *argv[])
{
  unsigned options = 0;
  char option;
  int tmp;

  while (--argc && (*++argv)[0] == '-') {
    switch(option=*++argv[0]) {
      case 'a':
        options |= (1 << AI);
        break;
      case 'p':
        if ((tmp=_atoi(&argv[0][2])) != 1 && tmp != 2)
          printf("Max 2 players: %s. Disabling player first-to-move option.", *argv);
          displayhelp();
        if (tmp == 1)
          options |= (1 << P1);
        else
          options |= (1 << P2);
        break;
      case 'h':
        displayhelp();
        break;
      default:
        printf("Unsupported option: %s", *argv);
        displayhelp();
        break;
    }
  }
  
  if (argc) {
    printf("Too many arguments! Disabling all arguments.\n");
    displayhelp();
    return 0;
  }
  
  return options;
}

static void
start(unsigned args)
{
  WINDOW *wgame, *wboard, *wscore, *wtomove;
  MEVENT event;
  State state;
  unsigned index;
  int ai = (args & (1 << AI)) ? 1 : 0;

  if (args & (1 << P1))
    othellocreate(&state, 0);
  else if (args & (1 << P2))
    othellocreate(&state, 1);
  else
    othellocreate(&state, -1);
  initscr();
  raw();
  noecho();
  keypad(stdscr, TRUE);
  start_color();
  init_pair(PAIR_P1, 0, COLOR_RED);
  init_pair(PAIR_P2, 0, COLOR_WHITE);
  init_pair(PAIR_P1_ICON, COLOR_RED, 0);
  init_pair(PAIR_P2_ICON, COLOR_WHITE, 0);
  init_pair(PAIR_SCORE, COLOR_YELLOW, 0);
  init_pair(PAIR_BORDER, COLOR_MAGENTA, 0);
  wgame = newwin(GAME_HEIGHT, GAME_WIDTH, 0, 0);
  wboard = newwin(GAME_HEIGHT-4, GAME_WIDTH*0.8+1, 2, 2);
  wscore = newwin(1, GAME_WIDTH-3, 1, 2);
  wtomove = newwin(1, GAME_WIDTH-3, GAME_HEIGHT-2, 2);
  drawboard(wboard, GAME_HEIGHT-3, GAME_WIDTH*0.8+1, N);
  drawpieces(wboard, state.board);
  mvwprintw(wscore, 0, 1, "Score: ");
  mvwprintw(wscore, 0, GAME_WIDTH/2 - 7, "P1 = ");
  wattron(wscore, COLOR_PAIR(PAIR_P1));
  wprintw(wscore, " ");
  wattroff(wscore, COLOR_PAIR(PAIR_P1));
  wprintw(wscore, "   P2 = ");
  wattron(wscore, COLOR_PAIR(PAIR_P2));
  wprintw(wscore, " ");
  wattroff(wscore, COLOR_PAIR(PAIR_P2));
  drawscore(wscore, state.score);
  drawtomove(wtomove, state.tomove, ai);
  mousemask(ALL_MOUSE_EVENTS, NULL);
  refresh();
  wrefresh(wgame);
  wrefresh(wboard);
  wrefresh(wscore);
  wrefresh(wtomove);
  while (!gameover(state) && getch() != 'q') {
    getmoves(&state);
    if (ai && state.tomove) {
      index = mastermind(state);
      if (*(state.moves.bits + (index>>3)) & (1 << (index&0x07))) {
        transition(&state, index);
        drawpieces(wboard, state.board);
        drawscore(wscore, state.score);
        drawtomove(wtomove, state.tomove, ai);
      }
    }
    else if (getmouse(&event) == OK) {
      if (event.bstate & BUTTON1_RELEASED) {
        index = getsquare(GAME_HEIGHT-4, GAME_WIDTH*0.8+1, 2, 2, event.x, event.y);
        if (*(state.moves.bits + (index>>3)) & (1 << (index&0x07))) {
          transition(&state, index);
          drawpieces(wboard, state.board);
          drawscore(wscore, state.score);
          drawtomove(wtomove, state.tomove, ai);
        }
      }
    }
    wrefresh(wboard);
    wrefresh(wscore);
    wrefresh(wtomove);
  }
  delwin(wgame);
  delwin(wboard);
  delwin(wscore);
  delwin(wtomove);
  othellodestroy(&state);
  endwin();
}

int
main(int argc, char *argv[])
{
  unsigned args = argparse(argc, argv);

  start(args);

  return 0;
}
