#include "side_panel.h"

#include <QPainter>
SidePanel::SidePanel(QWidget* parent) : QWidget(parent) {
  game_info_ = {};
  setFixedSize(100, 600);
}

void SidePanel::Update(const GameInfo_t& info) {
  game_info_ = info;
  update();
}

void SidePanel::paintEvent(QPaintEvent*) {
  QPainter painter(this);
  painter.setPen(Qt::green);
  painter.drawText(10, 30, QString("Score %1").arg(game_info_.score));
  painter.drawText(10, 60, QString("Level %1").arg(game_info_.level));
  painter.drawText(10, 90, QString("Best: %1").arg(game_info_.high_score));

  painter.drawText(10, 120, QString("Speed %1").arg(game_info_.speed));

  if (game_info_.next) {
    painter.drawText(10, 150, "Next:");
    for (int y = 0; y < 4; y++) {
      for (int x = 0; x < 4; x++) {
        if (game_info_.next[x][y]) {
          painter.fillRect(10 + x * 15, 160 + y * 15, 13, 13, Qt::green);
        }
      }
    }
  }
}
