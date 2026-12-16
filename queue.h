#pragma once

#include <cstddef>

#include "list.h"

class Queue {
public:
    Queue() = default;
    Queue(const Queue&) = default;
    Queue& operator=(const Queue&) = default;

    void push(int value) { data_.push_back(value); }
    void pop() { data_.pop_front(); }
    int front() const { return data_.front(); }
    bool empty() const { return data_.empty(); }
    std::size_t size() const { return data_.size(); }

private:
    List<int> data_;
};
