#ifndef GAME_MODEL_H
#define GAME_MODEL_H

#include <chrono>
#include <random>

#include "../include/game_types.h"
#include "snake_model.h"

namespace s21 {

enum class FSM { kStart, kMoving, kGameOver, kPaused };
enum class TileType { kEmpty, kSnake, kApple };

class GameModel {
 public:
  GameModel();
  ~GameModel();

  void Tick();

  const GameInfo_t& ToGameInfo();
  void UserInput(UserAction_t action, bool hold);

 private:
  static constexpr int kFieldWidth = 10;
  static constexpr int kFieldHeight = 20;

  SnakeModel snake_;
  TileType field_[kFieldWidth][kFieldHeight];
  GameInfo_t game_info_;
  FSM state_;
  int score_;
  int level_;
  int speed_;
  int high_score_;
  Direction desired_direction_;

  bool won_;

  bool sped_up_;
  std::chrono::steady_clock::time_point last_tick_;

  std::mt19937 rng_;

  void SpawnSnake();
  void SpawnApple();

  bool IsSnakeCollided(const Coordinate&);
  bool IsCoordinateInvalid(const Coordinate& pos);

  const TileType& get_tile_type(const Coordinate&);

  Direction ActionToDirection(const UserAction_t& action);

  static constexpr const std::string kSaveFile = "snake_save.txt";
  void SaveHighScore();
  void LoadHighScore();

  void Restart();
  void ClearField();

  int GetTickInterval();
};
}  // namespace s21

#endif  // GAME_MODEL_H