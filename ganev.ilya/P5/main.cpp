#include <iostream>
#include "base-types.hpp"
#include "shape.hpp"
#include "rectangle.hpp"
#include "xquare.hpp"
#include "diamond.hpp"

namespace ganev
{
  void printShapes(Shape* shapes[], int count);
  void scaleAll(Shape* shapes[], int count, const point_t& pivot, double coefficient);
}

int main()
{
  try
  {
      Rectangle rect (4.0, 6.0, {2.0, 3.0});
      Xquare xq (4.0, {-3.0, 2.0});
      Diamond diam(6.0, 4.0, {5.0, -2.0});

    Shape* shapes[] = {&rect, &xq, &diam};

    const int count = 3;

    std::cout << "Before scaling:\n";
    ganev::printShapes(shapes, count);
    std::cout << "\n";

    point_t pivot{0.0, 0.0};
    double coeff = 0.0;

    if (!(std::cin >> pivot.x >> pivot.y))
    {
      throw std::invalid_argument("Invalid coordinates");
    }
    if (!(std::cin >> coeff))
    {
      throw std::invalid_argument("Invalid coefficient");
    }
    ganev::scaleAll(shapes, count, pivot, coeff);

    std::cout << "After scaling\n";
    ganev::printShapes(shapes, count);
  }
  catch(const std::exception& e)
  {
    std::cerr << e.what() << '\n';
    return 1;
  }
  return 0;
}

void ganev::printShapes(Shape* shapes[], int count)
{
  double totalArea = 0.0;

  double minX = 0.0;
  double maxX = 0.0;
  double minY = 0.0;
  double maxY = 0.0;

  for (int i = 0; i < count; i++)
  {
    const rectangle_t frame = shapes[i]->getFrameRect();

    std::cout << i << "Area: " << shapes[i]->getArea() << "\n";
    std::cout << "Frame width " << frame.width << "\n";
    std::cout << "Frame height " << frame.height << "\n";
    std::cout << "Center " << frame.pos.x << " " << frame.pos.y << "\n";
    totalArea += shapes[i]->getArea();

    const double left = frame.pos.x - frame.width / 2.0;
    const double right = frame.pos.x + frame.width / 2.0;
    const double bottom = frame.pos.y - frame.height / 2.0;
    const double top = frame.pos.y + frame.height / 2.0;

    if (i == 0)
    {
        minX = left;
        maxX = right;
        minY = bottom;
        maxY = top;
    }
    else
    {
        if (left < minX) minX = left;
        if (right > maxX) maxX = right;
        if (bottom < minY) minY = bottom;
        if (top > maxY) maxY = top;
    }
  }

  std::cout << "Total area: " << totalArea << "\n";
  std::cout << "Total frame rectangle width: " << maxX - minX << "\n";
  std::cout << "Total frame rectangle height: " << maxY - minY << "\n";
  std::cout << "Center: " << (minX + maxX) / 2.0 << " " << (minY + maxY) / 2.0 << "\n";
}

void ganev::scaleAll(Shape* shapes[], int count, const point_t& pivot, double coefficient)
{
  if (coefficient <= 0)
  {
    throw std::invalid_argument("Invalid scaling argument");
  }

  for (int i = 0; i < count; i++)
  {
    const point_t center = shapes[i]->getFrameRect().pos;
    shapes[i]->move(pivot);
    shapes[i]->scale(coefficient);
    shapes[i]->move((center.x - pivot.x) * coefficient, (center.y - pivot.y) * coefficient);
  }
}
