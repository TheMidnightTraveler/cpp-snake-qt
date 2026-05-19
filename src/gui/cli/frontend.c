#include "frontend.h"

#include <ctype.h>

void print_ui(WINDOW** buf, GameInfo_t* game_info) {
  // Init buffer window
  if (!buf) return;
  if (!*buf) {
    *buf = newwin(22, GAME_FIELD_WIDTH + 20, 0, 0);
  }

  // Draw field's frame
  const Point_t top_left_field = {.x = 0, .y = 0};
  const Point_t bottom_right_field = {.x = 31, .y = 21};
  wprint_rectangle(*buf, &top_left_field, &bottom_right_field);

  // Draw field's cells
  for (int y = 0; y < 20; ++y) {
    for (int x = 0; x < 10; ++x) {
      int v = game_info->field[x][y];
      const char* cell = v ? "[X]" : " . ";
      mvwprintw(*buf, y + 1, 1 + x * 3, "%s", cell);
    }
  }

  draw_stats(buf, game_info);

  static int paused_printed = 0;
  if (game_info->pause && !paused_printed) {
    init_pair(1, COLOR_WHITE, COLOR_RED);
    wattron(*buf, COLOR_PAIR(1));

    if (game_info->pause == 1) {
      mvwprintw(*buf, 0, 51 - 7, "PAUSED");
      paused_printed = 1;
    } else if (game_info->pause == 2) {
      mvwprintw(*buf, 10, 11, "GAME  OVER");
    } else if (game_info->pause == 3) {
      init_pair(2, COLOR_WHITE, COLOR_GREEN);
      wattron(*buf, COLOR_PAIR(2)); 
      mvwprintw(*buf, 10, 11, "YOU WIN!");
    }

    wattroff(*buf, COLOR_PAIR(1));
  } else if (!game_info->pause && paused_printed) {
    mvwprintw(*buf, 0, 51 - 7, "      ");
    paused_printed = 0;
  }

  wrefresh(*buf);
}

void draw_stats(WINDOW** buf, const GameInfo_t* game_info) {
  draw_max(*buf, game_info);
  draw_current(*buf, game_info);
  draw_speed(*buf, game_info);
  draw_level(*buf, game_info);
  draw_next(*buf, game_info);
}

void draw_max(WINDOW* win, const GameInfo_t* gi) {
  mvwaddstr(win, 1, GAME_FIELD_WIDTH + 1, "Max");

  Point_t top_left = {.x = GAME_FIELD_WIDTH + 7, .y = 2};
  Point_t bottom_right = {.x = GAME_FIELD_WIDTH + 14, .y = 4};
  wprint_rectangle(win, &top_left, &bottom_right);

  fill_stat_field(win, gi->high_score, 3);
}

void draw_current(WINDOW* win, const GameInfo_t* gi) {
  mvwaddstr(win, 6 - 1, GAME_FIELD_WIDTH + 1, "Current");

  Point_t top_left = {.x = GAME_FIELD_WIDTH + 7, .y = 6};
  Point_t bottom_right = {.x = GAME_FIELD_WIDTH + 14, .y = 8};
  wprint_rectangle(win, &top_left, &bottom_right);

  fill_stat_field(win, gi->score, 7);
}

void draw_speed(WINDOW* win, const GameInfo_t* gi) {
  mvwaddstr(win, 9, GAME_FIELD_WIDTH + 1, "Speed");

  Point_t top_left = {.x = GAME_FIELD_WIDTH + 7, .y = 10};
  Point_t bottom_right = {.x = GAME_FIELD_WIDTH + 14, .y = 12};
  wprint_rectangle(win, &top_left, &bottom_right);

  fill_stat_field(win, gi->speed, 11);
}

void draw_level(WINDOW* win, const GameInfo_t* gi) {
  mvwaddstr(win, 13, GAME_FIELD_WIDTH + 1, "Level");

  Point_t top_left = {.x = GAME_FIELD_WIDTH + 7, .y = 14};
  Point_t bottom_right = {.x = GAME_FIELD_WIDTH + 14, .y = 16};
  wprint_rectangle(win, &top_left, &bottom_right);

  fill_stat_field(win, gi->level, 15);
}

void draw_next(WINDOW* win, const GameInfo_t* gi) {
  if (!gi->next) return;
  mvwaddstr(win, 17, GAME_FIELD_WIDTH + 1, "Next");
  
  Point_t top_left = {.x = GAME_FIELD_WIDTH + 1, .y = 18};
  Point_t bottom_right = {.x = GAME_FIELD_WIDTH + 14, .y = 21};
  wprint_rectangle(win, &top_left, &bottom_right);
  
  if (gi->next) {
    wmove(win, 19, GAME_FIELD_WIDTH + 2);
    for (int i = 2; i < 4; ++i) {
      for (int j = 0; j < 4; ++j) {
        waddstr(win, gi->next[j][i] ? "[X]" : " . ");
      }
      wmove(win, 20, GAME_FIELD_WIDTH + 2);
    }
  }
}

void wprint_rectangle(WINDOW* win, const Point_t* top_left,
                      const Point_t* bottom_right) {
  if (!win || !top_left || !bottom_right) return;
  mvwaddch(win, top_left->y, top_left->x, ACS_ULCORNER);
  wprint_hline(win, bottom_right->x - top_left->x - 1);
  waddch(win, ACS_URCORNER);

  for (int i = top_left->y + 1; i < bottom_right->y + 1; ++i) {
    mvwaddch(win, i, top_left->x, ACS_VLINE);
    mvwaddch(win, i, bottom_right->x, ACS_VLINE);
  }

  mvwaddch(win, bottom_right->y, top_left->x, ACS_LLCORNER);
  wprint_hline(win, bottom_right->x - top_left->x - 1);
  waddch(win, ACS_LRCORNER);
}

void fill_stat_field(WINDOW* win, int stat, const int y) {
  if (!win) return;
  int stat_mod = stat % 10;

  for (int i = 1; mvwinch(win, y, GAME_FIELD_WIDTH + 14 - i) != ACS_VLINE;
       ++i) {
    mvwaddch(win, y, GAME_FIELD_WIDTH + 14 - i, stat_mod + '0');
    stat /= 10;
    stat_mod = stat % 10;
  }
}

void wprint_hline(WINDOW* win, const int length) {
  if (!win || !length) return;

  for (int i = 0; i < length; ++i) {
    waddch(win, ACS_HLINE);
  }
}

UserAction_t get_user_action(int* c) {
  *c = tolower(*c);

  UserAction_t action = Up;
  switch (*c) {
    case KEY_DOWN:
      action = Down;
      break;
    case KEY_LEFT:
      action = Left;
      break;
    case KEY_RIGHT:
      action = Right;
      break;
    case KEY_START:
      action = Start;
      break;
    case KEY_PAUSE:
      action = Pause;
      break;
    case KEY_TERMINATE:
      action = Terminate;
      break;
    case KEY_ACTION:
      action = Action;
      break;
    default:
      action = Up;
      break;
  }
  return action;
}

void game_loop() {
  static WINDOW* buf = NULL;
  GameInfo_t gi;
  int exit_flag = 0;
  bool hold = false;
  UserAction_t prev_action = Pause;

  while (exit_flag == 0) {
    int c = getch();
    if (c == ERR) {
      gi = updateCurrentState();
      print_ui(&buf, &gi);
      continue;
    }

    UserAction_t action = get_user_action(&c);
    hold = prev_action == action ? true : false;
    prev_action = action;
    userInput(action, hold);
    if (action == Terminate) {
      exit_flag = 1;
    } else {
      gi = updateCurrentState();
      print_ui(&buf, &gi);
    }
  }

  if (buf) {
    delwin(buf);
    buf = NULL;
  }
}
