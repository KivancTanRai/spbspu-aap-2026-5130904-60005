#include <algorithm>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <stdexcept>
#include "bubble.hpp"
#include "rectangle.hpp"
#include "ring.hpp"

namespace tanriverdikivanc {
  const int input_error = 1;
  const int runtime_error = 2;

  void checkShapes(const Shape* const* shapes, std::size_t count)
  {
    if (shapes == nullptr || count == 0) {
      throw std::invalid_argument("empty shape array");
    }
    for (std::size_t i = 0; i < count; ++i) {
      if (shapes[i] == nullptr) {
        throw std::invalid_argument("null shape pointer");
      }
    }
  }

  void checkValue(double value)
  {
    if (!std::isfinite(value)) {
      throw std::overflow_error("floating-point overflow");
    }
  }

  void printRect(const rectangle_t& rect)
  {
    checkValue(rect.width);
    checkValue(rect.height);
    checkValue(rect.pos.x);
    checkValue(rect.pos.y);
    if (rect.width <= 0.0 || rect.height <= 0.0) {
      throw std::underflow_error("shape size is too small");
    }
    std::cout << "center (" << rect.pos.x << ", " << rect.pos.y << "), width "
        << rect.width << ", height " << rect.height << '\n';
  }

  void printInfo(const Shape* const* shapes, std::size_t count)
  {
    checkShapes(shapes, count);

    double totalArea = 0.0;
    double minX = 0.0;
    double maxX = 0.0;
    double minY = 0.0;
    double maxY = 0.0;

    for (std::size_t i = 0; i < count; ++i) {
      const double area = shapes[i]->getArea();
      checkValue(area);
      if (area <= 0.0) {
        throw std::underflow_error("shape area is too small");
      }
      totalArea += area;
      checkValue(totalArea);

      const rectangle_t rect = shapes[i]->getFrameRect();
      std::cout << "Shape " << i + 1 << ": area " << area << "\n  frame: ";
      printRect(rect);

      const double left = rect.pos.x - rect.width / 2.0;
      const double right = rect.pos.x + rect.width / 2.0;
      const double bottom = rect.pos.y - rect.height / 2.0;
      const double top = rect.pos.y + rect.height / 2.0;

      minX = (i == 0) ? left : std::min(minX, left);
      maxX = (i == 0) ? right : std::max(maxX, right);
      minY = (i == 0) ? bottom : std::min(minY, bottom);
      maxY = (i == 0) ? top : std::max(maxY, top);
    }

    std::cout << "Total area: " << totalArea << "\nTotal frame: ";
    const point_t center{ minX / 2.0 + maxX / 2.0, minY / 2.0 + maxY / 2.0 };
    printRect({ maxX - minX, maxY - minY, center });
  }

  void scaleAll(Shape* const* shapes, std::size_t count, const point_t& point, double factor)
  {
    checkShapes(shapes, count);
    if (!std::isfinite(factor) || factor <= 0.0) {
      throw std::invalid_argument("invalid scale factor");
    }

    for (std::size_t i = 0; i < count; ++i) {
      const point_t before = shapes[i]->getFrameRect().pos;
      shapes[i]->move(point);
      const point_t after = shapes[i]->getFrameRect().pos;
      shapes[i]->scale(factor);
      shapes[i]->move((before.x - after.x) * factor, (before.y - after.y) * factor);
    }
  }
}

int main()
{
  using namespace tanriverdikivanc;

  try {
    Rectangle rectangle(4.0, 2.0, { 1.0, 1.0 });
    Ring ring({ -3.0, 2.0 }, 3.0, 1.0);
    Bubble bubble({ 5.0, -1.0 }, 2.0, { 6.0, -1.0 });

    Shape* shapes[] = { &rectangle, &ring, &bubble };
    const std::size_t count = sizeof(shapes) / sizeof(shapes[0]);

    std::cout << "Before scaling:\n";
    printInfo(shapes, count);

    point_t point{ 0.0, 0.0 };
    double factor = 0.0;
    std::cout << "Enter point x, y and scale factor: ";
    if (!(std::cin >> point.x >> point.y >> factor) || factor <= 0.0) {
      std::cerr << "Error: invalid scaling parameters\n";
      return input_error;
    }

    scaleAll(shapes, count, point, factor);

    std::cout << "After scaling:\n";
    printInfo(shapes, count);
  } catch (const std::exception& e) {
    std::cerr << "Error: " << e.what() << '\n';
    return runtime_error;
  }

  return 0;
}
