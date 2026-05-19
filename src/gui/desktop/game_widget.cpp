#include "game_widget.h"

#include <QPainter>
#include <QPicture>

GameWidget::GameWidget(QWidget* parent) : QWidget(parent) {
  game_info_.field = nullptr;
  setFixedSize(10 * 30, 20 * 30);
}

void GameWidget::paintEvent(QPaintEvent* event) {
  if (!game_info_.field) return;
  QPainter painter(this);
  painter.setBrush(Qt::black);
  painter.setPen(Qt::PenStyle::SolidLine);
  for (int x = 0; x < kFieldWidth; x++) {
    for (int y = 0; y < kFieldHeight; y++) {
      if (game_info_.field[x][y] == 0) {
        painter.setBrush(Qt::black);
      } else if (game_info_.field[x][y] == 1) {
        painter.setBrush(Qt::green);
      } else {
        painter.setBrush(Qt::red);
      }
      painter.drawRect(x * 30, y * 30, 28, 28);
    }
  }

  if (game_info_.pause != 0) {
    QString text;
    painter.setPen(Qt::black);
    if (game_info_.pause == 1)
      text = "PAUSED";
    else if (game_info_.pause == 2)
      text = "GAME OVER";
    else if (game_info_.pause == 3)
      text = "YOU WON!";

    painter.setBrush(QColor(0, 0, 0, 180));
    painter.setPen(Qt::NoPen);
    painter.drawRect(0, 0, width(), height());

    painter.setPen(Qt::gray);
    painter.setFont(QFont("Monospace", 20, QFont::Bold));
    painter.drawText(rect(), Qt::AlignCenter, text);
  }
}

void GameWidget::Update(const GameInfo_t& info) {
  game_info_ = info;
  update();
}
