#ifndef COORDINATE_H
#define COORDINATE_H

namespace s21{
struct Coordinate {
  int x, y;

  constexpr Coordinate() : x(0), y(0) {};
  constexpr Coordinate(int x, int y) : x(x), y(y) {};

  Coordinate operator+(const Coordinate& other) const;
  bool operator==(const Coordinate& other) const;
};
}

#endif  // COORDINATE_H