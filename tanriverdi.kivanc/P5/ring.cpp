#include "ring.hpp"
#include <cmath>
#include <stdexcept>

namespace {
  const double pi = 3.14159265358979323846;
}

tanriverdikivanc::Ring::Ring(const point_t& center, double outerRadius, double innerRadius):
  center_(center),
  outerRadius_(outerRadius),
  innerRadius_(innerRadius)
{
  if (!std::isfinite(center.x) || !std::isfinite(center.y)) {
    throw std::invalid_argument("invalid ring center");
  }
  if (!std::isfinite(outerRadius) || !std::isfinite(innerRadius)
      || innerRadius <= 0.0 || outerRadius <= innerRadius) {
    throw std::invalid_argument("invalid ring radius");
  }
}

double tanriverdikivanc::Ring::getArea() const
{
  return pi * (outerRadius_ * outerRadius_ - innerRadius_ * innerRadius_);
}

tanriverdikivanc::rectangle_t tanriverdikivanc::Ring::getFrameRect() const
{
  return { 2.0 * outerRadius_, 2.0 * outerRadius_, center_ };
}

void tanriverdikivanc::Ring::move(const point_t& point)
{
  center_ = point;
}

void tanriverdikivanc::Ring::move(double dx, double dy)
{
  center_.x += dx;
  center_.y += dy;
}

void tanriverdikivanc::Ring::scale(double factor)
{
  if (!std::isfinite(factor) || factor <= 0.0) {
    throw std::invalid_argument("invalid scale factor");
  }
  outerRadius_ *= factor;
  innerRadius_ *= factor;
}
