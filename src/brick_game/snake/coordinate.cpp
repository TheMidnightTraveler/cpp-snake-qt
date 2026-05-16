#include "coordinate.h"

Coordinate Coordinate::operator+(const Coordinate& other) const {
  return Coordinate(x + other.x, y + other.y);
}

bool Coordinate::operator==(const Coordinate& other) const {
  return x == other.x && y == other.y;
}
