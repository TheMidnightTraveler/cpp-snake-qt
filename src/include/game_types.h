#ifndef GAME_TYPES_H
#define GAME_TYPES_H

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    Start,
    Pause,
    Terminate,
    Left,
    Right,
    Up,
    Down,
    Action
} UserAction_t;

typedef struct {
    int **field;
    int **next;
    int score;
    int high_score;
    int level;
    int speed;
    int pause;
} GameInfo_t;

#ifdef __cplusplus
}
#endif

#endif // GAME_TYPES_H