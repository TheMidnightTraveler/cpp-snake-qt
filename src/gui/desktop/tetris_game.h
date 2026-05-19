#ifndef TETRIS_GAME_H
#define TETRIS_GAME_H

#include "game_interface.h"

class TetrisGame : public IGame {
 public:
  void UserInput(UserAction_t action, bool hold) override;
  GameInfo_t UpdateCurrentState() override;
};

#endif  // TETRIS_GAME_H