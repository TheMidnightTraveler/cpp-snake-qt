#ifndef GAME_INTERFACE_H
#define GAME_INTERFACE_H

#include "../../include/game_types.h"

class IGame {
 public:
  virtual ~IGame() = default;
  virtual void UserInput(UserAction_t action, bool hold) = 0;
  virtual GameInfo_t UpdateCurrentState() = 0;
};

#endif  // GAME_INTERFACE_H