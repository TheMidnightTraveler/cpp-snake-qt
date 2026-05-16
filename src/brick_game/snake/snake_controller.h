#ifndef SNAKE_CONTROLLER_H
#define SNAKE_CONTROLLER_H

#include "game_model.h"

namespace s21 {
class SnakeController {
 private:
  GameModel* game_model_;

 public:
  SnakeController(GameModel* model) : game_model_(model) {}

  void UserInput(UserAction_t action, bool hold);
  GameInfo_t UpdateCurrentState();
};
}  // namespace s21

#endif  // SNAKE_CONTROLLER_H