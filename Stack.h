#pragma once

#include <cstddef>
#include <utility>

#include "list.h"

// Interface adapted from Dev1loj1/stack; storage is the singly linked List.
template <typename T>
class Stack {
 public:
  void push(const T& value) { items_.push_front(value); }
  void push(T&& value) { items_.push_front(std::move(value)); }

  void pop() { items_.pop_front(); }

  const T& top() const { return items_.front(); }

  bool empty() const noexcept { return items_.empty(); }
  std::size_t size() const noexcept { return items_.size(); }

 private:
  List<T> items_;
};
