#include "snake_model.h"

s21::SnakeModel::SnakeModel() { Init(); }

void s21::SnakeModel::Init() {
  for (int dy = 0; dy < 4; dy++) {
    body_.push_back(Coordinate(kStartPos.x, kStartPos.y + dy));
  }
  direction_ = Direction::Up;
}

Coordinate s21::SnakeModel::Move() {
  body_.push_front(GetNextHeadPos());

  Coordinate tail = body_.back();
  body_.pop_back();

  return tail;
}

void s21::SnakeModel::EatApple() { body_.push_front(GetNextHeadPos()); }

const Coordinate& s21::SnakeModel::GetNextHeadPos() {
  return body_.front() + kDirDelta[static_cast<int>(direction_)];
}

void s21::SnakeModel::set_direction(Direction new_dir) {
  const Coordinate curr_delta = kDirDelta[static_cast<int>(direction_)];
  const Coordinate new_delta = kDirDelta[static_cast<int>(new_dir)];
  if (curr_delta + new_delta == Coordinate()) return;

  direction_ = new_dir;
}

void s21::SnakeModel::Reset() {
  body_.clear();
  Init();
}
