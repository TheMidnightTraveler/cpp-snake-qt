#include "snake_model.h"

s21::SnakeModel::SnakeModel() { Init(); }

void s21::SnakeModel::Init() {
  for (int dy = 0; dy < kInitialLength; dy++) {
    body_.push_back(s21::Coordinate(kStartPos.x, kStartPos.y + dy));
  }
  direction_ = Direction::Up;
}

s21::Coordinate s21::SnakeModel::Move() {
  body_.push_front(GetNextHeadPos());

  s21::Coordinate tail = body_.back();
  body_.pop_back();

  return tail;
}

void s21::SnakeModel::EatApple() { body_.push_front(GetNextHeadPos()); }

s21::Coordinate s21::SnakeModel::GetNextHeadPos() {
  return body_.front() + kDirDelta[static_cast<int>(direction_)];
}

void s21::SnakeModel::set_direction(Direction new_dir) {
  const s21::Coordinate curr_delta = kDirDelta[static_cast<int>(direction_)];
  const s21::Coordinate new_delta = kDirDelta[static_cast<int>(new_dir)];
  if (curr_delta + new_delta == s21::Coordinate()) return;

  direction_ = new_dir;
}

void s21::SnakeModel::Reset() {
  body_.clear();
  Init();
}
