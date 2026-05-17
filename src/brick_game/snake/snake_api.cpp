#include "snake_controller.h"

namespace {
s21::SnakeController& GetController() {
  static s21::GameModel model;
  static s21::SnakeController controller(&model);
  return controller;
}
}  // namespace

extern "C" {
void userInput(UserAction_t action, bool hold) {
  GetController().UserInput(action, hold);
}

GameInfo_t updateCurrentState() { return GetController().UpdateCurrentState(); }
}