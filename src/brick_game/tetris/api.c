#include "api.h"

#include <stdlib.h>

#include "backend.h"

void userInput(UserAction_t action, bool hold) {
  if (hold) hold = false;
  AllGameInfo_t* agi = get_all_game_info(0);

  ActionFunc fsm_table[7][8] = {
      // Start, Pause, Terminate, Left, Right, Up, Down, Action
      {spawn, NULL, terminate, NULL, NULL, NULL, NULL, NULL},  // START
      {NULL, NULL, terminate, NULL, NULL, NULL, NULL, NULL},   // SPAWN
      {NULL, pause_toggle, terminate, move_left, move_right, shift, move_down,
       rotate},  // MOVING
      {NULL, pause_toggle, terminate, NULL, NULL, NULL, NULL,
       NULL},                                                 // SHIFTING
      {NULL, NULL, terminate, NULL, NULL, NULL, NULL, NULL},  // ATTACHING
      {NULL, pause_toggle, terminate, NULL, NULL, NULL, NULL, NULL},  // PAUSED
      {start_new_game, NULL, terminate, NULL, NULL, NULL, NULL,
       NULL},  // GAMEOVER
  };

  ActionFunc action_func = fsm_table[agi->state][action];
  if (action_func != NULL) {
    action_func(agi);
  }
}

GameInfo_t updateCurrentState() {
  AllGameInfo_t* agi = get_all_game_info(0);
  if (agi->state == MOVING) {
    shift(agi);
  }
  return agi->game_info;
}
