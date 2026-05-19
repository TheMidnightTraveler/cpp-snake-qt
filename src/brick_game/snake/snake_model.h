#ifndef SNAKE_MODEL_H
#define SNAKE_MODEL_H

#include <deque>

#include "coordinate.h"

namespace s21 {
enum class Direction { Up, Down, Right, Left };

class SnakeModel {
 private:
  std::deque<Coordinate> body_;
  Direction direction_;

  static constexpr Coordinate kDirDelta[4] = {
      {0, -1},  // Up
      {0, 1},   // Down
      {1, 0},   // Right
      {-1, 0}   // Left
  };

  static constexpr Coordinate kStartPos = {5, 10};
  static constexpr int kInitialLength = 4;

 public:
  SnakeModel();

  void Init();

  Coordinate Move();
  void EatApple();
  Coordinate GetNextHeadPos();
  void set_direction(Direction new_dir);
  const Direction& direction() const { return direction_; }
  const std::deque<Coordinate>& body() { return body_; }
  void Reset();
};
}  // namespace s21

#endif // SNAKE_MODEL_H