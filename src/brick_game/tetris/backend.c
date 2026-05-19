#define _POSIX_C_SOURCE 199309L

#include "backend.h"

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

static double wall_time() {
  struct timespec ts;
  clock_gettime(CLOCK_MONOTONIC, &ts);
  return ts.tv_sec + ts.tv_nsec / 1e9;
}

AllGameInfo_t* init_all_game_info() {
  AllGameInfo_t* agi = (AllGameInfo_t*)calloc(1, sizeof(AllGameInfo_t));
  GameInfo_t gi = init_game_info();

  init_save_file();
  gi.high_score = get_high_score_from_save();

  TetrominoSequence_t next_tetrominoes = {.current = -1,
                                          .sequence = {I, L, J, O, S, T, Z}};
  make_new_tetrominoes_seq(&next_tetrominoes);
  CurrentTetromino_t curr_tetro = init_curr_tetro(next_tetrominoes.sequence[0]);
  gi.next = tetro_to_next(curr_tetro.tetromino, &curr_tetro.type);

  if (agi && gi.field && gi.next) {
    agi->game_info = gi;
    agi->cur_tetro = curr_tetro;
    agi->tetro_seq = next_tetrominoes;
    agi->prev_tick = wall_time();
    agi->state = START;
    agi->tick_time = 1;
  } else {
    if (agi) free(agi);
    if (gi.field) free_field(gi.field);
    if (gi.next) free_tetromino(gi.next);
    agi = NULL;
    gi.field = NULL;
    gi.next = NULL;
  }

  return agi;
}

void init_save_file() {
  FILE* save = fopen("save.txt", "r");

  if (save == NULL) {
    save = fopen("save.txt", "w");
    fputs("000000", save);
    fclose(save);
  }
}

int get_high_score_from_save() {
  FILE* save = fopen("save.txt", "r");
  char max_score[7] = "0";
  if (fgets(max_score, sizeof(max_score), save) == NULL) {
    for (int i = 0; i < 7; ++i) max_score[i] = '0';
  }
  fclose(save);

  return atoi(max_score);
}

GameInfo_t init_game_info() {
  GameInfo_t gi = {.field = NULL,
                   .high_score = 0,
                   .level = 1,
                   .next = NULL,
                   .pause = 0,
                   .score = 0,
                   .speed = 1};

  gi.field = create_field();

  return gi;
}

CurrentTetromino_t init_curr_tetro(const TetrominoType_t type) {
  CurrentTetromino_t curr_tetro = {
      .x = 3, .y = -2, .type = type, .tetromino = NULL};
  curr_tetro.tetromino = create_tetromino(&curr_tetro.type);

  return curr_tetro;
}

void make_new_tetrominoes_seq(TetrominoSequence_t* next_tetrominoes) {
  next_tetrominoes->current = -1;

  for (int i = 6; i > 0; --i) {
    int j = (int)(rand() % (i + 1));
    TetrominoType_t tmp = next_tetrominoes->sequence[i];
    next_tetrominoes->sequence[i] = next_tetrominoes->sequence[j];
    next_tetrominoes->sequence[j] = tmp;
  }
}

TetrominoType_t get_next_tetromino_type(TetrominoSequence_t* next_tetrominoes) {
  if (next_tetrominoes->current + 1 > 6) {
    make_new_tetrominoes_seq(next_tetrominoes);
    return next_tetrominoes->sequence[0];
  } else {
    return next_tetrominoes->sequence[++next_tetrominoes->current];
  }
}

int** create_tetromino(const TetrominoType_t* type) {
  int** figure;
  figure = (int**)calloc(4, sizeof(int*));
  for (int i = 0; i < 4; ++i) {
    figure[i] = (int*)calloc(4, sizeof(int));
  }

  switch (*type) {
    case I:
      for (int i = 0; i < 4; ++i) figure[i][2] = 1;
      break;
    case L:
      for (int i = 1; i < 4; ++i) figure[i][2] = 1;
      figure[3][1] = 1;
      break;
    case J:
      for (int i = 1; i < 4; ++i) figure[i][2] = 1;
      figure[1][1] = 1;
      break;
    case O:
      for (int i = 2; i < 4; ++i) figure[i][2] = 1;
      for (int i = 2; i < 4; ++i) figure[i][3] = 1;
      break;
    case S:
      for (int i = 2; i < 4; ++i) figure[i][2] = 1;
      for (int i = 1; i < 3; ++i) figure[i][3] = 1;
      break;
    case Z:
      for (int i = 1; i < 3; ++i) figure[i][2] = 1;
      for (int i = 2; i < 4; ++i) figure[i][3] = 1;
      break;
    case T:
      for (int i = 1; i < 4; ++i) figure[i][3] = 1;
      figure[2][2] = 1;
      break;
    default:
      break;
  }

  return figure;
}

AllGameInfo_t* get_all_game_info(bool reset) {
  static AllGameInfo_t* agi = NULL;
  if (reset) {
    if (agi) free(agi);
    agi = NULL;
  } else if (!agi) {
    agi = init_all_game_info();
  }
  return agi;
}

void shift(AllGameInfo_t* agi) {
  double curr_tick = wall_time();
  if (curr_tick - agi->prev_tick >= agi->tick_time) {
    agi->state = SHIFTING;
    tetro_field_action(agi, REMOVE);
    ++agi->cur_tetro.y;

    if (collision_check(agi->game_info.field, &agi->cur_tetro)) {
      --agi->cur_tetro.y;
      tetro_field_action(agi, ADD);
      attaching(agi);
    }

    if (agi->state != GAMEOVER) {
      tetro_field_action(agi, ADD);

      agi->state = MOVING;
      agi->prev_tick = curr_tick;
    }
  }
}

void move_down(AllGameInfo_t* agi) {
  tetro_field_action(agi, REMOVE);

  while (!collision_check(agi->game_info.field, &agi->cur_tetro)) {
    ++agi->cur_tetro.y;
  }
  --agi->cur_tetro.y;

  tetro_field_action(agi, ADD);

  agi->state = MOVING;
}

void move_left(AllGameInfo_t* agi) {
  tetro_field_action(agi, REMOVE);

  --agi->cur_tetro.x;
  if (collision_check(agi->game_info.field, &agi->cur_tetro))
    ++agi->cur_tetro.x;

  tetro_field_action(agi, ADD);

  agi->state = MOVING;
}

void move_right(AllGameInfo_t* agi) {
  tetro_field_action(agi, REMOVE);

  ++agi->cur_tetro.x;
  if (collision_check(agi->game_info.field, &agi->cur_tetro))
    --agi->cur_tetro.x;

  tetro_field_action(agi, ADD);

  agi->state = MOVING;
}

void spawn(AllGameInfo_t* agi) {
  if (!agi) return;

  agi->state = SPAWN;

  if (agi->cur_tetro.tetromino) free_tetromino(agi->cur_tetro.tetromino);
  TetrominoType_t next_type = get_next_tetromino_type(&agi->tetro_seq);
  agi->cur_tetro.tetromino = create_tetromino(&next_type);
  agi->cur_tetro.type = next_type;
  agi->cur_tetro.x = 3;
  agi->cur_tetro.y = -2;

  if (agi->cur_tetro.type == L || agi->cur_tetro.type == J) agi->cur_tetro.y++;
  if (agi->cur_tetro.type == O) agi->cur_tetro.x--;

  bool collision = collision_check(agi->game_info.field, &agi->cur_tetro);
  if (collision) {
    game_over(agi);
  } else {
    tetro_field_action(agi, ADD);

    if (agi->tetro_seq.current + 1 > 6)
      next_type = get_next_tetromino_type(&agi->tetro_seq);
    else
      next_type = agi->tetro_seq.sequence[agi->tetro_seq.current + 1];

    free_tetromino(agi->game_info.next);
    int** next_tetro = create_tetromino(&next_type);
    agi->game_info.next = tetro_to_next(next_tetro, &next_type);
    free_tetromino(next_tetro);

    agi->state = MOVING;
    agi->prev_tick = wall_time();
  }
}

void game_over(AllGameInfo_t* agi) {
  agi->state = GAMEOVER;
  agi->game_info.pause = GAME_OVER;
  clean_field(agi->game_info.field);
}

void terminate(AllGameInfo_t* agi) {
  if (!agi) return;

  if (agi->game_info.field) {
    free_field(agi->game_info.field);
    agi->game_info.field = NULL;
  }

  if (agi->game_info.next) {
    free_tetromino(agi->game_info.next);
    agi->game_info.next = NULL;
  }

  if (agi->cur_tetro.tetromino) {
    free_tetromino(agi->cur_tetro.tetromino);
    agi->cur_tetro.tetromino = NULL;
  }

  get_all_game_info(true);
}

void start_new_game(AllGameInfo_t* agi) {
  if (!agi) return;
  clean_field(agi->game_info.field);

  terminate(agi);
  get_all_game_info(false);
}

void pause_toggle(AllGameInfo_t* agi) {
  agi->state = agi->state == PAUSED ? MOVING : PAUSED;
  agi->game_info.pause = agi->state == PAUSED;
  agi->prev_tick = wall_time();
}

void rotate(AllGameInfo_t* agi) {
  if (agi->cur_tetro.type == O) return;

  CurrentTetromino_t* ct = &agi->cur_tetro;
  tetro_field_action(agi, REMOVE);

  rotate_counter(ct);
  if (collision_check(agi->game_info.field, ct)) {
    rotate_clockwise(ct);
  }

  tetro_field_action(agi, ADD);
}

void rotate_clockwise(CurrentTetromino_t* tetro) {
  if (tetro->type == I) {
    toggle_rotation_I(tetro);
  } else if (tetro->type == Z || tetro->type == S) {
    toggle_rotation_ZS(tetro);
  } else {
    int temp[3][3] = {0};
    for (int x = 0; x < 3; ++x)
      for (int y = 0; y < 3; ++y)
        temp[x][y] = tetro->tetromino[1 + x][1 + 2 - y];

    copy_3x3_to_tetro(tetro, temp);
  }
}

void rotate_counter(CurrentTetromino_t* tetro) {
  if (tetro->type == I) {
    toggle_rotation_I(tetro);
  } else if (tetro->type == Z || tetro->type == S) {
    toggle_rotation_ZS(tetro);
  } else {
    int temp[3][3] = {0};
    for (int x = 1; x < 4; ++x)
      for (int y = 1; y < 4; ++y)
        temp[x - 1][y - 1] = tetro->tetromino[4 - x][y];

    copy_3x3_to_tetro(tetro, temp);
  }
}

void toggle_rotation_I(CurrentTetromino_t* tetro) {
  if (tetro->tetromino[0][2]) {
    for (int i = 0; i < 4; ++i) {
      tetro->tetromino[i][2] = 0;
      tetro->tetromino[1][i] = 1;
    }
  } else {
    for (int i = 0; i < 4; ++i) tetro->tetromino[1][i] = 0;
    for (int i = 0; i < 4; ++i) tetro->tetromino[i][2] = 1;
  }
}

void toggle_rotation_ZS(CurrentTetromino_t* tetro) {
  bool north_position = false;

  for (int i = 1; i < 4 && !north_position; ++i)
    if (tetro->tetromino[i][1]) north_position = true;

  clean_tetromino(tetro);
  if (north_position && tetro->type == Z) {
    tetro->tetromino[1][2] = 1;
    tetro->tetromino[2][2] = 1;
    tetro->tetromino[2][3] = 1;
    tetro->tetromino[3][3] = 1;
  } else if (north_position && tetro->type == S) {
    tetro->tetromino[2][2] = 1;
    tetro->tetromino[3][2] = 1;
    tetro->tetromino[1][3] = 1;
    tetro->tetromino[2][3] = 1;
  } else if (!north_position && tetro->type == Z) {
    tetro->tetromino[3][1] = 1;
    tetro->tetromino[2][2] = 1;
    tetro->tetromino[3][2] = 1;
    tetro->tetromino[2][3] = 1;
  } else if (!north_position && tetro->type == S) {
    tetro->tetromino[2][1] = 1;
    tetro->tetromino[2][2] = 1;
    tetro->tetromino[3][2] = 1;
    tetro->tetromino[3][3] = 1;
  }
}

void copy_3x3_to_tetro(CurrentTetromino_t* to, int from[3][3]) {
  for (int y = 1; y < 4; ++y) {
    for (int x = 1; x < 4; ++x) {
      to->tetromino[x][y] = from[y - 1][x - 1];
    }
  }
}

void clean_tetromino(CurrentTetromino_t* tetro) {
  if (!tetro) return;

  for (int x = 0; x < 4; ++x) {
    for (int y = 0; y < 4; ++y) {
      tetro->tetromino[x][y] = 0;
    }
  }
}

int** create_field() {
  int** field = (int**)calloc(FIELD_WIDTH, sizeof(int*));

  if (field) {
    int* line = (int*)calloc(FIELD_WIDTH * FIELD_HEIGHT, sizeof(int));

    if (!line) {
      free(field);
    } else {
      for (int i = 0; i < FIELD_WIDTH; ++i) field[i] = line + i * FIELD_HEIGHT;
    }
  }

  return field;
}

void clean_field(int** field) {
  if (field) {
    for (int y = 0; y < FIELD_HEIGHT; ++y) {
      for (int x = 0; x < FIELD_WIDTH; ++x) {
        field[x][y] = 0;
      }
    }
  }
}

void free_tetromino(int** tetromino) {
  if (!tetromino) return;
  for (int i = 0; i < 4; ++i) {
    free(tetromino[i]);
  }
  free(tetromino);
}

void free_field(int** field) {
  if (!field) return;
  if (!*field) return;
  free(field[0]);
  free(field);
}

int** tetro_to_next(int** tetro, const TetrominoType_t* type) {
  int** next = (int**)calloc(4, sizeof(int*));
  for (int i = 0; i < 4; ++i) {
    next[i] = (int*)calloc(4, sizeof(int));
  }

  if (*type == I || *type == J || *type == L) {
    for (int x = 0; x < 4; ++x) {
      for (int y = 1; y < 4; ++y) {
        next[x][y] = tetro[x][y - 1];
      }
    }
  } else {
    for (int x = 0; x < 4; ++x) {
      for (int y = 0; y < 4; ++y) {
        next[x][y] = tetro[x][y];
      }
    }
  }

  return next;
}

void attaching(AllGameInfo_t* agi) {
  if (!agi) return;
  if (agi->state == GAME_OVER) return;
  if (!agi->game_info.field) return;
  if (!agi->cur_tetro.tetromino) return;
  agi->state = ATTACHING;

  int clean_rows[4] = {-1, -1, -1, -1};
  int clean_num = 0;

  // Find filled rows
  for (int y = agi->cur_tetro.y; y < agi->cur_tetro.y + 4; ++y) {
    bool delete_row = (y >= 0 || y < FIELD_HEIGHT) ? true : false;

    for (int x = 0; x < FIELD_WIDTH && delete_row; ++x) {
      if (valid_index(x, y))
        delete_row = agi->game_info.field[x][y];
      else
        delete_row = false;
    }
    if (delete_row) clean_rows[clean_num++] = y;
  }

  // Clean filled rows
  for (int y = 0; y < clean_num; ++y) {
    for (int x = 0; x < FIELD_WIDTH; ++x)
      agi->game_info.field[x][clean_rows[y]] = 0;
  }

  // Fill gasps
  for (int i = 0; i < clean_num; ++i) {
    int row = clean_rows[i];
    for (int y = row; y > 0; --y) {
      for (int x = 0; x < FIELD_WIDTH; ++x) {
        agi->game_info.field[x][y] = agi->game_info.field[x][y - 1];
      }
    }
  }

  update_score(agi, clean_num);

  // Level up
  int new_level = (agi->game_info.score / SCORES_PER_LEVEL) + 1;
  if (agi->game_info.level != new_level && agi->game_info.level <= MAX_LEVEL) {
    agi->game_info.level = new_level > MAX_LEVEL ? MAX_LEVEL : new_level;
    const double level_tick_time[MAX_LEVEL] = {1,    0.85, 0.75, 0.66, 0.58,
                                               0.53, 0.48, 0.43, 0.38, 0.35};
    agi->tick_time = level_tick_time[agi->game_info.level - 1];
  }

  spawn(agi);
}

void update_score(AllGameInfo_t* agi, const int cleaned_lines) {
  // Increase current score
  switch (cleaned_lines) {
    case 1:
      agi->game_info.score += 150;
      break;
    case 2:
      agi->game_info.score += 300;
      break;
    case 3:
      agi->game_info.score += 700;
      break;
    case 4:
      agi->game_info.score += 1500;
      break;
    default:
      break;
  }

  // Save new high score
  if (agi->game_info.score > agi->game_info.high_score) {
    agi->game_info.high_score = agi->game_info.score;

    FILE* save = fopen("save.txt", "w");
    fprintf(save, "%d", agi->game_info.high_score);
    fclose(save);
  }
}

bool collision_check(int** field, const CurrentTetromino_t* tetro) {
  bool result = 0;

  for (int y = 0; y < 4 && result == false; ++y) {
    for (int x = 0; x < 4 && result == false; ++x) {
      if (frame_collision(&x, &y, tetro) ||
          cell_collision(&x, &y, tetro, field))
        result = 1;
    }
  }

  return result;
}

bool frame_collision(const int* dx, const int* dy,
                     const CurrentTetromino_t* tetro) {
  bool width_collision = *dx + tetro->x == FIELD_WIDTH || *dx + tetro->x < 0;
  bool height_collision = *dy + tetro->y == FIELD_HEIGHT || *dy + tetro->y < 0;

  return (width_collision || height_collision) && tetro->tetromino[*dx][*dy];
}

bool cell_collision(const int* dx, const int* dy,
                    const CurrentTetromino_t* tetro, int** field) {
  bool is_valid_index = *dx + tetro->x >= 0 && *dx + tetro->x < FIELD_WIDTH &&
                        *dy + tetro->y >= 0 && *dy + tetro->y < FIELD_HEIGHT;

  return is_valid_index && field[*dx + tetro->x][*dy + tetro->y] &&
         tetro->tetromino[*dx][*dy];
}

void tetro_field_action(AllGameInfo_t* agi, TetroFieldAction action) {
  const int* dx = &agi->cur_tetro.x;
  const int* dy = &agi->cur_tetro.y;

  for (int y = 0; y < 4; ++y)
    for (int x = 0; x < 4; ++x)
      if (valid_index(x + *dx, y + *dy) && agi->cur_tetro.tetromino[x][y] == 1)
        agi->game_info.field[x + *dx][y + *dy] = action;
}

bool valid_index(const int x, const int y) {
  return x >= 0 && x < FIELD_WIDTH && y >= 0 && y < FIELD_HEIGHT;
}
