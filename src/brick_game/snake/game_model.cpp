#include "game_model.h"

#include <fstream>
#include <vector>

s21::GameModel::GameModel()
    : state_(FSM::kStart),
      score_(0),
      level_(0),
      speed_(0),
      high_score_(0),
      desired_direction_(Direction::Up),
      won_(false),
      sped_up_(false),
      rng_(std::random_device{}()) {
  game_info_.next = nullptr;
  game_info_.field = new int*[kFieldWidth];
  for (int x = 0; x < kFieldWidth; x++) {
    game_info_.field[x] = new int[kFieldHeight];
  }

  ClearField();

  LoadHighScore();

  SpawnSnake();
  SpawnApple();

  last_tick_ = std::chrono::steady_clock::now();
}

s21::GameModel::~GameModel() {
  for (int x = 0; x < kFieldWidth; x++) {
    delete[] game_info_.field[x];
  }

  delete[] game_info_.field;
}

void s21::GameModel::Tick() {
  auto tick = std::chrono::steady_clock::now();
  auto elapsed =
      std::chrono::duration_cast<std::chrono::milliseconds>(tick - last_tick_)
          .count();
  if (elapsed < GetTickInterval()) return;
  last_tick_ = tick;

  if (state_ != FSM::kMoving) return;

  snake_.set_direction(desired_direction_);
  Coordinate next_head_pos = snake_.GetNextHeadPos();
  if (IsSnakeCollided(next_head_pos)) {
    state_ = FSM::kGameOver;
    return;
  }

  const TileType& next_tile_type = get_tile_type(next_head_pos);
  if (next_tile_type == TileType::kApple) {
    snake_.EatApple();

    ++score_;
    if (score_ > high_score_) {
      high_score_ = score_;
      SaveHighScore();
    }

    if (score_ % kPointsPerLevel == 0 && level_ < kMaxLevel) {
      level_++;
      speed_++;
    }

    if (snake_.body().size() >= kMaxSnakeLength) {
      state_ = FSM::kGameOver;
      won_ = true;
      return;
    }

    SpawnApple();
  } else {
    const Coordinate& prev_tail = snake_.Move();
    field_[prev_tail.x][prev_tail.y] = TileType::kEmpty;
  }

  field_[next_head_pos.x][next_head_pos.y] = TileType::kSnake;
  if (sped_up_) {
    sped_up_ = false;
    speed_ -= kSpeedBoost;
  }
}

void s21::GameModel::SpawnSnake() {
  const std::deque<Coordinate>& snake_body = snake_.body();
  for (size_t i = 0; i < snake_body.size(); i++) {
    field_[snake_body[i].x][snake_body[i].y] = TileType::kSnake;
  }
}

void s21::GameModel::SpawnApple() {
  std::vector<Coordinate> empty_tiles;
  for (int x = 0; x < kFieldWidth; x++) {
    for (int y = 0; y < kFieldHeight; y++) {
      if (field_[x][y] == TileType::kEmpty)
        empty_tiles.push_back(Coordinate(x, y));
    }
  }

  if (empty_tiles.empty()) return;

  std::uniform_int_distribution<> dist(0, empty_tiles.size() - 1);
  int spawn_tile_idx = dist(rng_);
  Coordinate spawn_tile = empty_tiles[spawn_tile_idx];

  field_[spawn_tile.x][spawn_tile.y] = TileType::kApple;
}

bool s21::GameModel::IsSnakeCollided(const Coordinate& head_pos) {
  return IsCoordinateInvalid(head_pos) ||
         (field_[head_pos.x][head_pos.y] == TileType::kSnake &&
          head_pos != snake_.body().back());
}

const GameInfo_t& s21::GameModel::ToGameInfo() {
  for (int x = 0; x < kFieldWidth; x++) {
    for (int y = 0; y < kFieldHeight; y++) {
      game_info_.field[x][y] = static_cast<int>(field_[x][y]);
    }
  }

  game_info_.pause = state_ == FSM::kPaused             ? kPausePaused
                     : state_ == FSM::kGameOver && won_ ? kPauseWin
                     : state_ == FSM::kGameOver         ? kPauseGameOver
                                                        : 0;
  game_info_.score = score_;
  game_info_.high_score = high_score_;
  game_info_.level = level_;
  game_info_.speed = speed_;

  return game_info_;
}

void s21::GameModel::UserInput(UserAction_t action, bool hold) {
  switch (action) {
    case Start:
      if (state_ == FSM::kStart) {
        state_ = FSM::kMoving;
      }

      if (state_ == FSM::kGameOver) {
        Restart();
      }
      break;
    case Pause:
      if (state_ == FSM::kPaused) {
        state_ = FSM::kMoving;
      } else if (state_ == FSM::kMoving) {
        state_ = FSM::kPaused;
      }
      break;
    case Left:
    case Right:
    case Up:
    case Down:
      if (state_ == FSM::kMoving) {
        desired_direction_ = ActionToDirection(action);
      }
      break;
    case Action:
      if (!sped_up_ && hold) {
        sped_up_ = true;
        speed_ += kSpeedBoost;
      }
      break;
    default:
      break;
  }

  if (sped_up_ && action != Action) {
    sped_up_ = false;
    speed_ -= kSpeedBoost;
  }
}

bool s21::GameModel::IsCoordinateInvalid(const Coordinate& pos) {
  return pos.x < 0 || pos.x >= kFieldWidth || pos.y < 0 ||
         pos.y >= kFieldHeight;
}

const s21::TileType& s21::GameModel::get_tile_type(const Coordinate& pos) {
  return field_[pos.x][pos.y];
}

s21::Direction s21::GameModel::ActionToDirection(const UserAction_t& action) {
  switch (action) {
    case Left:
      return Direction::Left;
    case Right:
      return Direction::Right;
    case Up:
      return Direction::Up;
    case Down:
      return Direction::Down;
    default:
      return snake_.direction();
  }
}

void s21::GameModel::SaveHighScore() {
  std::ofstream save_file(kSaveFile);

  save_file << high_score_;
}

void s21::GameModel::LoadHighScore() {
  std::ifstream save_file(kSaveFile);

  save_file >> high_score_;
}

void s21::GameModel::Restart() {
  snake_.Reset();
  ClearField();
  state_ = FSM::kStart;
  score_ = 0;
  level_ = 0;
  speed_ = 0;
  sped_up_ = false;
  won_ = false;
  desired_direction_ = Direction::Up;

  SpawnSnake();
  SpawnApple();
}

void s21::GameModel::ClearField() {
  for (int x = 0; x < kFieldWidth; x++) {
    for (int y = 0; y < kFieldHeight; y++) {
      field_[x][y] = TileType::kEmpty;
    }
  }
}

int s21::GameModel::GetTickInterval() {
  return std::max(kMinTickIntervalMs,
                  kBaseTickIntervalMs - speed_ * kTickIntervalStepMs);
}
