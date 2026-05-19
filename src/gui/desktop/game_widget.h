#ifndef GAME_WIDGET_H
#define GAME_WIDGET_H

#include <QWidget>

#include "../../include/game_types.h"

class GameWidget : public QWidget {
  Q_OBJECT
 public:
  explicit GameWidget(QWidget* parent = 0);

  void paintEvent(QPaintEvent* event) override;
  void Update(const GameInfo_t& info);
 private:
 GameInfo_t game_info_;
 static constexpr int kFieldHeight = 20;
 static constexpr int kFieldWidth = 10;
};

#endif  // GAME_WIDGET_H