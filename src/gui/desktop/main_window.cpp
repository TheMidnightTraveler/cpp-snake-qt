#include "main_window.h"

#include <QHBoxLayout>
#include <QKeyEvent>

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
  QHBoxLayout* layout = new QHBoxLayout;
  layout->addWidget(&game_widget_);
  layout->addWidget(&side_panel_);
  layout->setAlignment(&side_panel_, Qt::AlignTop);
  layout->setAlignment(&game_widget_, Qt::AlignTop);
  layout->setAlignment(Qt::AlignTop | Qt::AlignLeft);
  layout->setContentsMargins(0, 0, 0, 0);
  layout->setSpacing(0);

  QWidget* central = new QWidget(this);
  central->setLayout(layout);
  setCentralWidget(central);
  connect(&tick_timer_, &QTimer::timeout, this, &MainWindow::OnTick);
  tick_timer_.start(100);

  current_game_ = &snake_game_;
}

void MainWindow::keyPressEvent(QKeyEvent* event) {
  switch (event->key()) {
    case Qt::Key_Left:
      current_game_->UserInput(Left, false);
      break;
    case Qt::Key_Right:
      current_game_->UserInput(Right, false);
      break;
    case Qt::Key_Up:
      current_game_->UserInput(Up, false);
      break;
    case Qt::Key_Down:
      current_game_->UserInput(Down, false);
      break;
    case Qt::Key_Return:
      current_game_->UserInput(Start, false);
      break;
    case Qt::Key_Escape:
      close();
      break;
    case Qt::Key_P:
      current_game_->UserInput(Pause, false);
      break;
    case Qt::Key_Space:
      current_game_->UserInput(Action, true);
      break;
    case Qt::Key_Tab:
      SwitchGame();
      break;
    default:
      break;
  }
}

void MainWindow::SwitchGame() {
  if (current_game_ && current_game_ == &snake_game_)
    current_game_ = &tetris_game_;
  else
    current_game_ = &snake_game_;
}

void MainWindow::OnTick() {
  if (current_game_ == &tetris_game_) {
    current_game_->UserInput(Up, false);
  }
  GameInfo_t info = current_game_->UpdateCurrentState();
  game_widget_.Update(info);
  side_panel_.Update(info);
}
