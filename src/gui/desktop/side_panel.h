#ifndef SIDE_PANEL_H
#define SIDE_PANEL_H
#include <QWidget>

#include "../../include/game_types.h"

class SidePanel : public QWidget {
  Q_OBJECT
 public:
  explicit SidePanel(QWidget* parent = nullptr);
  void Update(const GameInfo_t& info);

 protected:
  void paintEvent(QPaintEvent*) override;

 private:
  GameInfo_t game_info_;
};

#endif  // SIDE_PANEL_H