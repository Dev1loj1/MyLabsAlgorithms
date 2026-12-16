#pragma once

#include <cstddef>
#include <stdexcept>
#include <utility>

template <typename T>
class DLinkedList {
    struct Node {
        T value;
        Node* prev = nullptr;
        Node* next = nullptr;
        explicit Node(T value) : value(std::move(value)) {}
    };

    Node* head_ = nullptr;
    Node* tail_ = nullptr;
    std::size_t size_ = 0;

public:
    class Iterator {
        Node* node_ = nullptr;
        DLinkedList* list_ = nullptr;
        Iterator(Node* node, DLinkedList* list) : node_(node), list_(list) {}
        friend class DLinkedList;

    public:
        Iterator() = default;
        Iterator& operator=(const Iterator&) = default;

        T& operator*() const {
            if (list_ == nullptr || node_ == nullptr)
                throw std::out_of_range("Cannot dereference end iterator");
            return node_->value;
        }
        T* operator->() const { return &**this; }
        bool operator==(const Iterator& other) const {
            return node_ == other.node_ && list_ == other.list_;
        }
        bool operator!=(const Iterator& other) const { return !(*this == other); }

        Iterator& operator++() {
            if (list_ == nullptr || node_ == nullptr)
                throw std::out_of_range("Cannot increment end iterator");
            node_ = node_->next;
            return *this;
        }
        Iterator operator++(int) {
            Iterator old = *this;
            ++*this;
            return old;
        }
        Iterator& operator--() {
            if (list_ == nullptr || node_ == list_->head_)
                throw std::out_of_range("Cannot decrement begin iterator");
            node_ = node_ == nullptr ? list_->tail_ : node_->prev;
            return *this;
        }
        Iterator operator--(int) {
            Iterator old = *this;
            --*this;
            return old;
        }

        Iterator& operator+=(std::ptrdiff_t offset) {
            while (offset > 0) { ++*this; --offset; }
            while (offset < 0) { --*this; ++offset; }
            return *this;
        }
        Iterator operator+(std::ptrdiff_t offset) const {
            Iterator result = *this;
            result += offset;
            return result;
        }
        Iterator& operator-=(std::ptrdiff_t offset) {
            while (offset > 0) { --*this; --offset; }
            while (offset < 0) { ++*this; ++offset; }
            return *this;
        }
        Iterator operator-(std::ptrdiff_t offset) const {
            Iterator result = *this;
            result -= offset;
            return result;
        }
        std::ptrdiff_t operator-(const Iterator& other) const {
            if (list_ != other.list_)
                throw std::invalid_argument("Iterators belong to different lists");
            if (list_ == nullptr) return 0;

            std::ptrdiff_t distance = 0;
            for (Node* node = other.node_; node != nullptr; node = node->next) {
                if (node == node_) return distance;
                ++distance;
            }
            if (node_ == nullptr) return distance;

            distance = -1;
            for (Node* node = other.node_ == nullptr ? list_->tail_ : other.node_->prev;
                 node != nullptr; node = node->prev, --distance) {
                if (node == node_) return distance;
            }
            throw std::invalid_argument("Invalid iterator");
        }
    };

    using iterator = Iterator;

    DLinkedList() = default;
    DLinkedList(const DLinkedList& other) {
        try {
            for (const Node* node = other.head_; node != nullptr; node = node->next)
                push_back(node->value);
        } catch (...) {
            clear();
            throw;
        }
    }
    DLinkedList(DLinkedList&& other) noexcept { swap(other); }
    DLinkedList& operator=(const DLinkedList& other) {
        if (this != &other) {
            DLinkedList copy(other);
            swap(copy);
        }
        return *this;
    }
    DLinkedList& operator=(DLinkedList&& other) noexcept {
        if (this != &other) {
            clear();
            swap(other);
        }
        return *this;
    }
    ~DLinkedList() { clear(); }

    void swap(DLinkedList& other) noexcept {
        std::swap(head_, other.head_);
        std::swap(tail_, other.tail_);
        std::swap(size_, other.size_);
    }
    bool empty() const { return size_ == 0; }
    std::size_t size() const { return size_; }
    iterator begin() { return iterator(head_, this); }
    iterator end() { return iterator(nullptr, this); }

    void push_back(T value) {
        Node* node = new Node(std::move(value));
        node->prev = tail_;
        if (tail_ != nullptr) tail_->next = node;
        else head_ = node;
        tail_ = node;
        ++size_;
    }
    void push_front(T value) {
        Node* node = new Node(std::move(value));
        node->next = head_;
        if (head_ != nullptr) head_->prev = node;
        else tail_ = node;
        head_ = node;
        ++size_;
    }
    iterator insert(iterator pos, T value) {
        if (pos.list_ != this) throw std::invalid_argument("Foreign iterator");
        if (pos.node_ == nullptr) {
            push_back(std::move(value));
            return iterator(tail_, this);
        }
        if (pos.node_ == head_) {
            push_front(std::move(value));
            return begin();
        }
        Node* node = new Node(std::move(value));
        node->prev = pos.node_->prev;
        node->next = pos.node_;
        node->prev->next = node;
        pos.node_->prev = node;
        ++size_;
        return iterator(node, this);
    }
    iterator erase(iterator pos) {
        if (pos.list_ != this || pos.node_ == nullptr)
            throw std::invalid_argument("Invalid erase position");
        Node* node = pos.node_;
        Node* next = node->next;
        if (node->prev != nullptr) node->prev->next = node->next;
        else head_ = node->next;
        if (node->next != nullptr) node->next->prev = node->prev;
        else tail_ = node->prev;
        delete node;
        --size_;
        return iterator(next, this);
    }
    void pop_front() {
        if (empty()) throw std::out_of_range("List is empty");
        erase(begin());
    }
    void pop_back() {
        if (empty()) throw std::out_of_range("List is empty");
        erase(iterator(tail_, this));
    }
    void clear() {
        Node* node = head_;
        while (node != nullptr) {
            Node* next = node->next;
            delete node;
            node = next;
        }
        head_ = tail_ = nullptr;
        size_ = 0;
    }
};
