#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include <cstddef>
#include "../common/shape.hpp"

namespace tanriverdikivanc
{
  // Owns a dynamic array of shapes. Every shape passed to the insertion methods is cloned,
  // so the composite never shares ownership with the caller.
  class CompositeShape
  {
  public:
    CompositeShape();
    CompositeShape(const CompositeShape& other);
    CompositeShape(CompositeShape&& other) noexcept;
    CompositeShape& operator=(const CompositeShape& other);
    CompositeShape& operator=(CompositeShape&& other) noexcept;
    ~CompositeShape();

    // Insertion (strong exception guarantee).
    void preappend(const Shape& shape);
    void append(const Shape& shape);
    // Inserts before the shape at index; index == size() is the same as append.
    // Throws std::out_of_range if index > size().
    void add(std::size_t index, const Shape& shape);

    // Throw std::out_of_range if the composite is empty.
    Shape& first();
    const Shape& first() const;
    Shape& last();
    const Shape& last() const;

    // at throws std::out_of_range if index >= size(); get does not check (undefined behavior).
    Shape& at(std::size_t index);
    const Shape& at(std::size_t index) const;
    Shape& get(std::size_t index);
    const Shape& get(std::size_t index) const;

    // Throws std::out_of_range if index >= size().
    void remove(std::size_t index);
    // Throw std::out_of_range if the composite is empty.
    void dropFirst();
    void dropLast();
    void clear() noexcept;

    std::size_t size() const noexcept;
    bool empty() const noexcept;
    void swap(CompositeShape& other) noexcept;

  private:
    Shape** shapes_;
    std::size_t size_;

    Shape& item(std::size_t index) const;
  };
}

#endif
