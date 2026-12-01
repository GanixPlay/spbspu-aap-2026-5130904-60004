#include "rectangle.hpp"

Rectangle::Rectangle(double w, double h, point_t p):
  Shape(), rect{w, h, p}
  {}

double Rectangle::getArea(){
  return rect.width * rect.height;
}

rectangle_t Rectangle::getFrameRect(){
  return rect;
}

void Rectangle::move(point_t target){
  rect.pos.x = target.x;
  rect.pos.y = target.y;
}

void Rectangle::move(double dx, double dy){
  rect.pos.x += dx;
  rect.pos.y += dy;
}

void Rectangle::scale(double coeff){
  rect.width *= coeff;
  rect.height *= coeff;
}
