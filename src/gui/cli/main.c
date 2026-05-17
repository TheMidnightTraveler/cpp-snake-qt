#include "frontend.h"

int main() {
  initscr();
  start_color();
  curs_set(0);
  cbreak();
  keypad(stdscr, TRUE);
  noecho();
  srand(time(NULL));
  nodelay(stdscr, TRUE);
  game_loop();
  endwin();
  return 0;
}
