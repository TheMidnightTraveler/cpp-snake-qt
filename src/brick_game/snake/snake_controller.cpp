#include "snake_controller.h"

void s21::SnakeController::UserInput(UserAction_t action, bool hold) {
  game_model_->UserInput(action, hold);
}

GameInfo_t s21::SnakeController::UpdateCurrentState() {
  game_model_->Tick();
  return game_model_->ToGameInfo();
}
