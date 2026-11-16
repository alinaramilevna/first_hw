//
//  Registry.hpp
//  task2c
//
//  Created by user on 15.11.2026.
//
//

#ifndef REGISTRY_HPP
#define REGISTRY_HPP

#include <cstddef>
#include <stdexcept>
#include <utility>
#include <vector>

template <typename T, std::size_t Cap> class Registry {
public:
  void add(T value) {
    if (items_.size() >= Cap) {
      throw std::length_error("regisrty is full");
    }

    items_.push_back(std::move(value));
  }

  std::size_t size() const { return items_.size(); }

  T &operator[](std::size_t index) { return items_[index]; }

  const T &operator[](std::size_t index) const { return items_[index]; }

  void remove(std::size_t index) { items_.erase(items_.begin() + index); }

private:
  std::vector<T> items_;
};

#endif
