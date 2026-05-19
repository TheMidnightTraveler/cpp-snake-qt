#ifndef SNAKE_API_H
#define SNAKE_API_H

#include "../../include/game_types.h"
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

void userInput(UserAction_t action, bool hold);
GameInfo_t updateCurrentState();

#ifdef __cplusplus
}
#endif

#endif // SNAKE_API_H
