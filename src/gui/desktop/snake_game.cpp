#include "snake_game.h"

#include "snake_api.h"

void SnakeGame::UserInput(UserAction_t action, bool hold) {
  controller_.UserInput(action, hold);
}

GameInfo_t SnakeGame::UpdateCurrentState() {
  return controller_.UpdateCurrentState();
}
