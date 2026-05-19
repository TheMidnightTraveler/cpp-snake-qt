#ifndef SNAKE_GAME_H
#define SNAKE_GAME_H

#include "game_interface.h"
#include "game_model.h"
#include "snake_controller.h"

class SnakeGame : public IGame {
 private:
  s21::GameModel model_;
  s21::SnakeController controller_;

 public:
  SnakeGame() : controller_(&model_) {}
  void UserInput(UserAction_t action, bool hold) override;
  GameInfo_t UpdateCurrentState() override;
};

#endif  // SNAKE_GAME_H