#pragma once

#include <iomanip>
#include <optional>
#include <ostream>
#include <stdexcept>
#include <utility>
#include <vector>

template <typename T>
class MultiStack {
public:
    MultiStack(int stackCount, int capacity) : capacity_(capacity) {
        if (stackCount <= 0 || capacity < 0) {
            throw std::invalid_argument("Invalid stack count or capacity");
        }

        cells_.resize(capacity);
        stacks_.resize(stackCount);
        int left = 0;
        for (int i = 0; i < stackCount; ++i) {
            const int length = capacity / stackCount + (i < capacity % stackCount);
            stacks_[i] = {left, left + length - 1, left - 1};
            left += length;
        }
    }

    void push(int index, T value) {
        Segment& stack = at(index);
        if (used_ == capacity_) {
            throw std::overflow_error("Shared storage is full");
        }

        if (stack.top == stack.right) {
            repack(index, value);
        } else {
            cells_[stack.top + 1].emplace(std::move_if_noexcept(value));
            ++stack.top;
        }
        ++used_;
    }

    T pop(int index) {
        Segment& stack = at(index);
        checkNotEmpty(stack);
        T value(std::move_if_noexcept(*cells_[stack.top]));
        cells_[stack.top].reset();
        --stack.top;
        --used_;
        return std::move_if_noexcept(value);
    }

    const T& top(int index) const {
        const Segment& stack = at(index);
        checkNotEmpty(stack);
        return *cells_[stack.top];
    }

    bool empty(int index) const {
        return at(index).size() == 0;
    }

    void print(std::ostream& out) const {
        out << "Index:";
        for (int i = 0; i < capacity_; ++i) {
            out << std::setw(5) << i;
        }
        out << "\nValue:";
        for (const auto& cell : cells_) {
            out << std::setw(5);
            if (cell) {
                out << *cell;
            } else {
                out << '.';
            }
        }
        out << "\nStack     L     R     T\n";
        for (std::size_t i = 0; i < stacks_.size(); ++i) {
            const Segment& stack = stacks_[i];
            out << std::setw(5) << i << std::setw(6) << stack.left
                << std::setw(6) << stack.right << std::setw(6) << stack.top << '\n';
        }
    }

private:
    struct Segment {
        int left;
        int right;
        int top;

        int size() const {
            return top - left + 1;
        }
    };

    int capacity_;
    int used_ = 0;
    std::vector<std::optional<T>> cells_;
    std::vector<Segment> stacks_;

    Segment& at(int index) {
        return stacks_.at(index);
    }

    const Segment& at(int index) const {
        return stacks_.at(index);
    }

    static void checkNotEmpty(const Segment& stack) {
        if (stack.size() == 0) {
            throw std::underflow_error("Stack is empty");
        }
    }

    void repack(int index, T& value) {
        const int occupied = used_ + 1;
        const int free = capacity_ - occupied;
        const int count = static_cast<int>(stacks_.size());
        // Half the free space is shared equally, the rest by stack size.
        const int equalShare = free / 2 / count;
        const int proportionalSpace = free - equalShare * count;
        std::vector<int> lengths(count);
        int remaining = free;
        for (int i = 0; i < count; ++i) {
            const int size = stacks_[i].size() + (i == index);
            const int share = equalShare +
                static_cast<long long>(proportionalSpace) * size / occupied;
            lengths[i] = size + share;
            remaining -= share;
        }
        lengths[index] += remaining;

        std::vector<Segment> newStacks(count);
        int left = 0;
        for (int i = 0; i < count; ++i) {
            const int size = stacks_[i].size() + (i == index);
            newStacks[i] = {left, left + lengths[i] - 1, left + size - 1};
            left += lengths[i];
        }

        std::vector<std::optional<T>> newCells(capacity_);
        newCells[newStacks[index].top].emplace(std::move_if_noexcept(value));
        for (int i = 0; i < count; ++i) {
            const Segment& oldStack = stacks_[i];
            for (int offset = 0; offset < oldStack.size(); ++offset) {
                auto& cell = cells_[oldStack.left + offset];
                newCells[newStacks[i].left + offset].emplace(std::move_if_noexcept(*cell));
            }
        }

        cells_.swap(newCells);
        stacks_.swap(newStacks);
    }
};
