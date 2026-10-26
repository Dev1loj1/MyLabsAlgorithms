#pragma once
#include "BitField.h"
#include <cstddef>
#include <iosfwd>

class Set {
public:
    using value_type = std::size_t;
    explicit Set(value_type max_element = 0);
    explicit Set(const BitField& field);
    explicit Set(BitField&& field) noexcept;
    Set(const Set& other);
    Set(Set&& other) noexcept;
    Set& operator=(const Set& other);
    Set& operator=(Set&& other) noexcept;
    ~Set() = default;
    [[nodiscard]] value_type max_element() const noexcept;
    void insert(value_type element);
    void erase(value_type element);
    [[nodiscard]] bool is_member(value_type element) const;
    Set& operator+=(value_type element);
    Set& operator-=(value_type element);
    Set& operator*=(value_type element);
    Set& operator+=(const Set& rhs);
    Set& operator-=(const Set& rhs);
    Set& operator*=(const Set& rhs);
    [[nodiscard]] Set operator-() const;
    [[nodiscard]] explicit operator BitField() const;
    friend Set operator+(Set lhs, value_type element);
    friend Set operator-(Set lhs, value_type element);
    friend Set operator*(Set lhs, value_type element);
    friend Set operator+(Set lhs, const Set& rhs);
    friend Set operator-(Set lhs, const Set& rhs);
    friend Set operator*(Set lhs, const Set& rhs);
    friend bool operator==(const Set& lhs, const Set& rhs) noexcept;
    friend bool operator!=(const Set& lhs, const Set& rhs) noexcept;
    friend std::ostream& operator<<(std::ostream& out, const Set& set);
    friend std::istream& operator>>(std::istream& in, Set& set);
private:
    BitField field_;
    void check_element(value_type element) const;
    void check_compatible(const Set& rhs) const;
};
