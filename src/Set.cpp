#include "Set.h"
#include <istream>
#include <ostream>
#include <stdexcept>
#include <utility>
#include <vector>

Set::Set(value_type max_element) : field_(max_element) {}
Set::Set(const BitField& field) : field_(field) {}
Set::Set(BitField&& field) noexcept : field_(std::move(field)) {}
Set::Set(const Set& other) = default;
Set::Set(Set&& other) noexcept = default;
Set& Set::operator=(const Set& other) = default;
Set& Set::operator=(Set&& other) noexcept = default;
Set::value_type Set::max_element() const noexcept { return field_.size(); }
void Set::check_element(value_type element) const {
    if (element == 0 || element > max_element())
        throw std::out_of_range("set element is outside the universe [1, N]");
}
void Set::check_compatible(const Set& rhs) const {
    if (max_element() != rhs.max_element()) throw std::invalid_argument("sets have different universes");
}
void Set::insert(value_type element) { check_element(element); field_.set(element - 1); }
void Set::erase(value_type element) { check_element(element); field_.reset(element - 1); }
bool Set::is_member(value_type element) const { check_element(element); return field_.get(element - 1); }
Set& Set::operator+=(value_type element) { insert(element); return *this; }
Set& Set::operator-=(value_type element) { erase(element); return *this; }
Set& Set::operator*=(value_type element) {
    check_element(element);
    const bool keep = is_member(element);
    field_ = BitField(max_element());
    if (keep) insert(element);
    return *this;
}
Set& Set::operator+=(const Set& rhs) { check_compatible(rhs); field_ |= rhs.field_; return *this; }
Set& Set::operator-=(const Set& rhs) { check_compatible(rhs); field_ &= ~rhs.field_; return *this; }
Set& Set::operator*=(const Set& rhs) { check_compatible(rhs); field_ &= rhs.field_; return *this; }
Set Set::operator-() const { return Set(~field_); }
Set::operator BitField() const { return field_; }
Set operator+(Set lhs, Set::value_type element) { return lhs += element; }
Set operator-(Set lhs, Set::value_type element) { return lhs -= element; }
Set operator*(Set lhs, Set::value_type element) { return lhs *= element; }
Set operator+(Set lhs, const Set& rhs) { return lhs += rhs; }
Set operator-(Set lhs, const Set& rhs) { return lhs -= rhs; }
Set operator*(Set lhs, const Set& rhs) { return lhs *= rhs; }
bool operator==(const Set& lhs, const Set& rhs) noexcept { return lhs.field_ == rhs.field_; }
bool operator!=(const Set& lhs, const Set& rhs) noexcept { return !(lhs == rhs); }
std::ostream& operator<<(std::ostream& out, const Set& set) {
    out << "{ ";
    bool first = true;
    for (Set::value_type element = 1; element <= set.max_element(); ++element) {
        if (set.is_member(element)) {
            if (!first) out << ", ";
            out << element;
            first = false;
        }
    }
    return out << " }";
}
std::istream& operator>>(std::istream& in, Set& set) {
    char ch = 0;
    if (!(in >> ch) || ch != '{') { in.setstate(std::ios::failbit); return in; }
    std::vector<Set::value_type> elements;
    in >> std::ws;
    if (in.peek() == '}') {
        in.get();
    } else {
        while (in) {
            Set::value_type element = 0;
            if (!(in >> element)) return in;
            elements.push_back(element);
            in >> std::ws;
            if (!in.get(ch)) return in;
            if (ch == '}') break;
            if (ch != ',') { in.setstate(std::ios::failbit); return in; }
        }
    }
    Set::value_type universe = set.max_element();
    if (universe == 0) for (const auto element : elements) if (element > universe) universe = element;
    Set parsed(universe);
    try {
        for (const auto element : elements) parsed.insert(element);
    } catch (const std::out_of_range&) {
        in.setstate(std::ios::failbit);
        return in;
    }
    set = std::move(parsed);
    return in;
}
