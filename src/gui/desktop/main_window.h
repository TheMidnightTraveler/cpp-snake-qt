#ifndef MAIN_WINDOW_H
#define MAIN_WINDOW_H

#include <QMainWindow>
#include <QTimer>

#include "side_panel.h"
#include "game_widget.h"
#include "snake_game.h"
#include "tetris_game.h"

class MainWindow : public QMainWindow {
  Q_OBJECT
 public:
  MainWindow(QWidget* parent = nullptr);

  void keyPressEvent(QKeyEvent* event) override;
 private slots:
  void OnTick();

 private:
  GameWidget game_widget_;
  QTimer tick_timer_;
	SidePanel side_panel_;

	SnakeGame snake_game_;
	TetrisGame tetris_game_;
	IGame* current_game_;

	void SwitchGame();
};

#endif  // MAIN_WINDOW_H