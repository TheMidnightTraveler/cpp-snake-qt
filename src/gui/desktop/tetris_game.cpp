#include "tetris_game.h"

extern "C" {
#include "../../brick_game/tetris/api.h"
}
void TetrisGame::UserInput(UserAction_t action, bool hold) {
  userInput(action, hold);
}

GameInfo_t TetrisGame::UpdateCurrentState() { return updateCurrentState(); }
