#include "diamond.hpp"

Diamond::Diamond(double d1, double d2, point_t p):
  d1(d1), d2(d2), center(p)
  {}

double Diamond::getArea(){
  return (d1 * d2) / 2.0;
}

rectangle_t Diamond::getFrameRect(){
  return {d1, d2, center};
}

void Diamond::move(point_t target){
  center = target;
}

void Diamond::move(double dx, double dy){
  center.x += dx;
  center.y += dy;
}

void Diamond::scale(double coeff){
  d1 *= coeff;
  d2 *= coeff;
}

