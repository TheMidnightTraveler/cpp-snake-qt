#ifndef GAME_MODEL_H
#define GAME_MODEL_H

#include <chrono>
#include <random>

#include "../include/game_types.h"
#include "snake_model.h"

class GameModelTest;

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

  FSM state() const { return state_; }

 private:
  static constexpr int kFieldWidth = 10;
  static constexpr int kFieldHeight = 20;

  static constexpr int kMaxSnakeLength = 200;
  static constexpr int kPointsPerLevel = 5;
  static constexpr int kMaxLevel = 10;
  static constexpr int kSpeedBoost = 5;

  static constexpr int kBaseTickIntervalMs = 500;
  static constexpr int kMinTickIntervalMs = 100;
  static constexpr int kTickIntervalStepMs = 40;

  static constexpr int kPausePaused = 1;
  static constexpr int kPauseGameOver = 2;
  static constexpr int kPauseWin = 3;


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

  friend class ::GameModelTest;
};
}  // namespace s21

#endif // GAME_MODEL_H