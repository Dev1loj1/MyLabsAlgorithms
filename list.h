#ifndef LISTPOLIN_LIST_H_
#define LISTPOLIN_LIST_H_

#include <cstddef>
#include <initializer_list>
#include <iterator>
#include <stdexcept>
#include <utility>

template <class T>
struct TNode {
  T data;
  TNode* next = nullptr;

  explicit TNode(const T& value) : data(value) {}
  explicit TNode(T&& value) : data(std::move(value)) {}
};

template <class T>
class List {
 public:
  class Iterator {
   public:
    using iterator_category = std::forward_iterator_tag;
    using value_type = T;
    using difference_type = std::ptrdiff_t;
    using pointer = T*;
    using reference = T&;

    Iterator() = default;

    reference operator*() const { return current_->data; }
    pointer operator->() const { return &current_->data; }

    Iterator& operator++() {
      current_ = current_->next;
      return *this;
    }

    Iterator operator++(int) {
      Iterator previous = *this;
      ++*this;
      return previous;
    }

    Iterator& operator+=(std::size_t steps) {
      while (steps > 0) {
        if (current_ == nullptr) {
          throw std::out_of_range("Iterator moved past end");
        }
        ++*this;
        --steps;
      }
      return *this;
    }

    Iterator operator+(std::size_t steps) const {
      Iterator result = *this;
      result += steps;
      return result;
    }

    bool operator==(const Iterator& other) const {
      return current_ == other.current_;
    }

    bool operator!=(const Iterator& other) const { return !(*this == other); }

   private:
    explicit Iterator(TNode<T>* node) : current_(node) {}

    TNode<T>* current_ = nullptr;
    friend class List;
  };

  List() = default;

  List(std::initializer_list<T> values) {
    try {
      for (const T& value : values) {
        push_back(value);
      }
    } catch (...) {
      clear();
      throw;
    }
  }

  List(const List& other) {
    try {
      for (TNode<T>* node = other.head_; node != nullptr; node = node->next) {
        push_back(node->data);
      }
    } catch (...) {
      clear();
      throw;
    }
  }

  List(List&& other) noexcept { swap(other); }

  List& operator=(List other) {
    swap(other);
    return *this;
  }

  ~List() { clear(); }

  void swap(List& other) noexcept {
    std::swap(head_, other.head_);
    std::swap(tail_, other.tail_);
    std::swap(size_, other.size_);
  }

  void push_front(const T& value) { push_front_node(new TNode<T>(value)); }
  void push_front(T&& value) {
    push_front_node(new TNode<T>(std::move(value)));
  }

  void push_back(const T& value) { push_back_node(new TNode<T>(value)); }
  void push_back(T&& value) { push_back_node(new TNode<T>(std::move(value))); }

  void pop_front() {
    if (empty()) {
      throw std::out_of_range("List is empty");
    }
    TNode<T>* old_head = head_;
    head_ = head_->next;
    delete old_head;
    --size_;
    if (head_ == nullptr) {
      tail_ = nullptr;
    }
  }

  T& front() {
    if (empty()) {
      throw std::out_of_range("List is empty");
    }
    return head_->data;
  }

  const T& front() const {
    if (empty()) {
      throw std::out_of_range("List is empty");
    }
    return head_->data;
  }

  T& back() {
    if (empty()) {
      throw std::out_of_range("List is empty");
    }
    return tail_->data;
  }

  const T& back() const {
    if (empty()) {
      throw std::out_of_range("List is empty");
    }
    return tail_->data;
  }

  void clear() noexcept {
    while (head_ != nullptr) {
      TNode<T>* next = head_->next;
      delete head_;
      head_ = next;
    }
    tail_ = nullptr;
    size_ = 0;
  }

  bool empty() const noexcept { return size_ == 0; }
  std::size_t size() const noexcept { return size_; }

  Iterator begin() noexcept { return Iterator(head_); }
  Iterator end() noexcept { return Iterator(nullptr); }

 private:
  void push_front_node(TNode<T>* node) noexcept {
    node->next = head_;
    head_ = node;
    if (tail_ == nullptr) {
      tail_ = node;
    }
    ++size_;
  }

  void push_back_node(TNode<T>* node) noexcept {
    if (tail_ == nullptr) {
      head_ = node;
    } else {
      tail_->next = node;
    }
    tail_ = node;
    ++size_;
  }

  TNode<T>* head_ = nullptr;
  TNode<T>* tail_ = nullptr;
  std::size_t size_ = 0;
};

#endif  // LISTPOLIN_LIST_H_
