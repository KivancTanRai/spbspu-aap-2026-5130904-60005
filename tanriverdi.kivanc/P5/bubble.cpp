#include "bubble.hpp"
#include <cmath>
#include <stdexcept>

namespace {
  const double pi = 3.14159265358979323846;
}

tanriverdikivanc::Bubble::Bubble(const point_t& circleCenter, double radius, const point_t& anchor):
  circleCenter_(circleCenter),
  radius_(radius),
  anchor_(anchor)
{
  if (!std::isfinite(circleCenter.x) || !std::isfinite(circleCenter.y)
      || !std::isfinite(anchor.x) || !std::isfinite(anchor.y)) {
    throw std::invalid_argument("invalid bubble point");
  }
  if (!std::isfinite(radius) || radius <= 0.0) {
    throw std::invalid_argument("invalid bubble radius");
  }
  const double distance = std::hypot(anchor.x - circleCenter.x, anchor.y - circleCenter.y);
  if (distance <= 0.0 || distance >= radius) {
    throw std::invalid_argument("bubble anchor must be inside circle and differ from its center");
  }
}

double tanriverdikivanc::Bubble::getArea() const
{
  return pi * radius_ * radius_;
}

tanriverdikivanc::rectangle_t tanriverdikivanc::Bubble::getFrameRect() const
{
  return { 2.0 * radius_, 2.0 * radius_, circleCenter_ };
}

void tanriverdikivanc::Bubble::move(const point_t& point)
{
  move(point.x - anchor_.x, point.y - anchor_.y);
}

void tanriverdikivanc::Bubble::move(double dx, double dy)
{
  circleCenter_.x += dx;
  circleCenter_.y += dy;
  anchor_.x += dx;
  anchor_.y += dy;
}

void tanriverdikivanc::Bubble::scale(double factor)
{
  if (!std::isfinite(factor) || factor <= 0.0) {
    throw std::invalid_argument("invalid scale factor");
  }
  circleCenter_.x = anchor_.x + (circleCenter_.x - anchor_.x) * factor;
  circleCenter_.y = anchor_.y + (circleCenter_.y - anchor_.y) * factor;
  radius_ *= factor;
}
