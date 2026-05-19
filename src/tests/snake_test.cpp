#include <gtest/gtest.h>

#include <filesystem>
#include <vector>

#include "game_model.h"
#include "snake_controller.h"

class GameModelTest : public ::testing::Test {
 protected:
  s21::GameModel model_;

  void SaveHighScore(int new_high_score) {
    model_.high_score_ = new_high_score;
    model_.SaveHighScore();
  }
  void LoadHighScore() { model_.LoadHighScore(); }
  void PlaceApple(int x, int y) { model_.field_[x][y] = s21::TileType::kApple; }
  void PlaceSnakeTile(int x, int y) {
    model_.field_[x][y] = s21::TileType::kSnake;
  }
  void SetTileType(int x, int y, s21::TileType type) {
    model_.field_[x][y] = type;
  }
  void SetSpeed(int speed) { model_.speed_ = speed; }
  void SetDirection(const s21::Direction dir) {
    model_.snake_.set_direction(dir);
  }
  void SetScore(int score) { model_.score_ = score; }
  int GetScore() { return model_.score_; }
  int GetHighScore() { return model_.high_score_; }
  int GetSpeed() { return model_.speed_; }
  int GetLevel() { return model_.level_; }
  bool GetSpedUp() { return model_.sped_up_; }
  std::string GetSaveName() { return model_.kSaveFile; }
  s21::Direction GetDirection() { return model_.snake_.direction(); }
  s21::Direction GetDesiredDirection() { return model_.desired_direction_; }
  size_t SnakeLength() { return model_.snake_.body().size(); }
  s21::Coordinate SnakeHead() { return model_.snake_.body().front(); }
  s21::FSM State() { return model_.state_; }

  bool Won() { return model_.won_; }
  s21::Coordinate GrowToAlmostWin() {
    using s21::Direction;
    auto delta = [](Direction d) -> s21::Coordinate {
      switch (d) {
        case Direction::Up:
          return {0, -1};
        case Direction::Down:
          return {0, 1};
        case Direction::Right:
          return {1, 0};
        default:
          return {-1, 0};
      }
    };
    auto valid = [](s21::Coordinate c) {
      return c.x >= 0 && c.x < 10 && c.y >= 0 && c.y < 20;
    };
    auto grow = [&](Direction d, s21::Coordinate& head) {
      model_.snake_.set_direction(d);
      model_.snake_.EatApple();
      head = head + delta(d);
    };

    s21::Coordinate head = model_.snake_.body().front();
    Direction vdir = Direction::Up;
    Direction hdir = Direction::Right;
    while (model_.snake_.body().size() < 199) {
      if (valid(head + delta(vdir))) {
        grow(vdir, head);
      } else {
        if (!valid(head + delta(hdir)))
          hdir =
              (hdir == Direction::Right) ? Direction::Left : Direction::Right;
        grow(hdir, head);
        vdir = (vdir == Direction::Up) ? Direction::Down : Direction::Up;
      }
    }
    Direction final_dir = valid(head + delta(vdir)) ? vdir : hdir;
    model_.desired_direction_ = final_dir;
    return head + delta(final_dir);
  }
};

TEST_F(GameModelTest, StartsInStartState) {
  EXPECT_EQ(model_.state(), s21::FSM::kStart);
}

TEST_F(GameModelTest, FromStartToMovingState) {
  model_.UserInput(Start, false);
  EXPECT_EQ(model_.state(), s21::FSM::kMoving);
}

TEST_F(GameModelTest, FromMovingToPausedState) {
  model_.UserInput(Start, false);
  EXPECT_EQ(model_.ToGameInfo().pause, 0);
  model_.UserInput(Pause, false);
  EXPECT_EQ(model_.state(), s21::FSM::kPaused);
  EXPECT_EQ(model_.ToGameInfo().pause, 1);
}

TEST_F(GameModelTest, FromPausedToMovingState) {
  model_.UserInput(Start, false);
  model_.UserInput(Pause, false);
  model_.UserInput(Pause, false);
  EXPECT_EQ(model_.ToGameInfo().pause, 0);
  EXPECT_EQ(model_.state(), s21::FSM::kMoving);
}

TEST_F(GameModelTest, FromMovingToGameOver) {
  model_.UserInput(Start, false);
  SetSpeed(100);
  s21::Coordinate snake_head = SnakeHead();
  PlaceSnakeTile(snake_head.x, snake_head.y - 1);
  while (model_.state() != s21::FSM::kGameOver) {
    model_.Tick();
  }
  EXPECT_EQ(model_.ToGameInfo().pause, 2);
  EXPECT_EQ(model_.state(), s21::FSM::kGameOver);
}

TEST_F(GameModelTest, FromGameOverToStart) {
  model_.UserInput(Start, false);
  SetSpeed(100);
  s21::Coordinate snake_head = SnakeHead();
  PlaceSnakeTile(snake_head.x, snake_head.y - 1);
  while (model_.state() != s21::FSM::kGameOver) {
    model_.Tick();
  }
  model_.UserInput(Start, false);
  EXPECT_EQ(model_.state(), s21::FSM::kStart);
}

TEST_F(GameModelTest, SnakeCollision) {
  model_.UserInput(Start, false);
  SetSpeed(100);
  s21::Coordinate snake_head = SnakeHead();
  PlaceSnakeTile(snake_head.x, snake_head.y - 1);
  while (model_.state() != s21::FSM::kGameOver) {
    model_.Tick();
  }
  EXPECT_EQ(model_.ToGameInfo().pause, 2);
  EXPECT_EQ(model_.state(), s21::FSM::kGameOver);
}

TEST_F(GameModelTest, WallCollision) {
  model_.UserInput(Start, false);
  SetSpeed(100);
  while (model_.state() != s21::FSM::kGameOver) {
    model_.Tick();
  }
  EXPECT_EQ(model_.ToGameInfo().pause, 2);
  EXPECT_EQ(model_.state(), s21::FSM::kGameOver);
}

TEST_F(GameModelTest, ChangeDirection90Degree) {
  model_.UserInput(Start, false);
  SetSpeed(100);
  EXPECT_EQ(GetDirection(), s21::Direction::Up);

  model_.UserInput(Left, false);

  s21::Coordinate head = SnakeHead();
  SetSpeed(100);

  while (SnakeHead() == head) {
    model_.Tick();
  }

  EXPECT_EQ(GetDirection(), s21::Direction::Left);
}

TEST_F(GameModelTest, ChangeDirection180Degree) {
  model_.UserInput(Start, false);
  SetSpeed(100);
  EXPECT_EQ(GetDirection(), s21::Direction::Up);

  SetDirection(s21::Direction::Down);
  EXPECT_EQ(GetDirection(), s21::Direction::Up);
}

TEST_F(GameModelTest, TurnRight) {
  model_.UserInput(Start, false);
  model_.UserInput(Right, false);

  EXPECT_EQ(GetDesiredDirection(), s21::Direction::Right);
}

TEST_F(GameModelTest, TurnDown) {
  model_.UserInput(Start, false);
  model_.UserInput(Down, false);

  EXPECT_EQ(GetDesiredDirection(), s21::Direction::Down);
}

TEST_F(GameModelTest, TurnUp) {
  model_.UserInput(Start, false);
  model_.UserInput(Up, false);

  EXPECT_EQ(GetDesiredDirection(), s21::Direction::Up);
}

TEST_F(GameModelTest, SaveHighScore) {
  SaveHighScore(0);
  model_.UserInput(Start, false);
  EXPECT_EQ(GetScore(), 0);
  EXPECT_EQ(GetHighScore(), 0);

  s21::Coordinate head = SnakeHead();
  PlaceApple(head.x, head.y - 1);
  SetSpeed(100);

  while (SnakeHead().y == head.y) {
    model_.Tick();
  }

  EXPECT_EQ(GetScore(), 1);
  EXPECT_EQ(GetHighScore(), 1);
}

TEST_F(GameModelTest, DifferentHighAndCurrentScore) {
  SaveHighScore(1);
  model_.UserInput(Start, false);
  EXPECT_EQ(GetScore(), 0);
  EXPECT_EQ(GetHighScore(), 1);
}

TEST_F(GameModelTest, UpdateHighScore) {
  SaveHighScore(2);
  EXPECT_EQ(GetScore(), 0);
  EXPECT_EQ(GetHighScore(), 2);
  model_.UserInput(Start, false);

  SetSpeed(100);
  s21::Coordinate head = SnakeHead();
  PlaceApple(head.x, head.y - 1);
  PlaceApple(head.x, head.y - 2);
  PlaceApple(head.x, head.y - 3);

  while (GetScore() != 1) {
    model_.Tick();
  }

  EXPECT_EQ(GetScore(), 1);
  EXPECT_EQ(GetHighScore(), 2);

  while (GetScore() != 2) {
    model_.Tick();
  }

  EXPECT_EQ(GetScore(), 2);
  EXPECT_EQ(GetHighScore(), 2);

  while (GetScore() != 3) {
    model_.Tick();
  }

  EXPECT_EQ(GetScore(), 3);
  EXPECT_EQ(GetHighScore(), 3);
}

TEST_F(GameModelTest, SpeedUp) {
  model_.UserInput(Start, false);
  model_.UserInput(Action, true);

  EXPECT_TRUE(GetSpedUp());
}

TEST_F(GameModelTest, ReleaseAction) {
  model_.UserInput(Start, false);
  model_.UserInput(Action, true);

  EXPECT_TRUE(GetSpedUp());

  model_.UserInput(Left, false);

  EXPECT_FALSE(GetSpedUp());
}

TEST_F(GameModelTest, LevelUp) {
  model_.UserInput(Start, false);
  SetScore(4);

  EXPECT_EQ(GetSpeed(), 0);
  EXPECT_EQ(GetLevel(), 0);

  s21::Coordinate head = SnakeHead();
  PlaceApple(head.x, head.y - 1);
  while (SnakeHead() == head) {
    model_.Tick();
  }

  EXPECT_EQ(GetSpeed(), 1);
  EXPECT_EQ(GetLevel(), 1);
}
TEST_F(GameModelTest, WinWhenFieldIsFull) {
  model_.UserInput(Start, false);
  SetSpeed(100);
  s21::Coordinate apple = GrowToAlmostWin();
  PlaceApple(apple.x, apple.y);

  while (model_.state() == s21::FSM::kMoving) model_.Tick();

  EXPECT_EQ(model_.state(), s21::FSM::kGameOver);
  EXPECT_TRUE(Won());
  EXPECT_EQ(model_.ToGameInfo().pause, 3);
}

TEST_F(GameModelTest, ControllerReportsInitialState) {
  s21::SnakeController controller(&model_);
  GameInfo_t info = controller.UpdateCurrentState();
  EXPECT_EQ(info.pause, 0);
  EXPECT_EQ(info.score, 0);
}

TEST_F(GameModelTest, ControllerUserInputDelegatesToModel) {
  s21::SnakeController controller(&model_);
  controller.UserInput(Start, false);
  EXPECT_EQ(model_.state(), s21::FSM::kMoving);
  controller.UserInput(Pause, false);
  EXPECT_EQ(controller.UpdateCurrentState().pause, 1);
}

TEST_F(GameModelTest, ControllerUpdateAdvancesGame) {
  s21::SnakeController controller(&model_);
  controller.UserInput(Start, false);
  SetSpeed(100);
  s21::Coordinate head = SnakeHead();
  PlaceSnakeTile(head.x, head.y - 1);
  GameInfo_t info;
  do {
    info = controller.UpdateCurrentState();
  } while (model_.state() == s21::FSM::kMoving);
  EXPECT_EQ(model_.state(), s21::FSM::kGameOver);
  EXPECT_EQ(info.pause, 2);
}

int main(int argc, char** argv) {
  testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
