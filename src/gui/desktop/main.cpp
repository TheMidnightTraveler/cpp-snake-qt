#include <QApplication>
#include <QLabel>
#include <QMainWindow>
#include <QPushButton>
#include "game_widget.h"
#include "main_window.h"

int main(int argc, char* argv[]) {
  QApplication app(argc, argv);
  MainWindow window;
  GameWidget game_widget(&window);
  window.setFixedSize(700, 1000);
  window.setWindowTitle("BrickGame");
  window.show();
  return app.exec();
}
