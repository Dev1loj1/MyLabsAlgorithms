#include "BitField.h"
#include <istream>
#include <ostream>
#include <stdexcept>
#include <string>
#include <utility>

BitField::BitField(std::size_t bit_count)
    : bit_count_(bit_count), words_((bit_count + bits_per_word - 1) / bits_per_word, 0U) {}
BitField::BitField(const BitField& other) = default;
BitField::BitField(BitField&& other) noexcept
    : bit_count_(std::exchange(other.bit_count_, 0)), words_(std::move(other.words_)) {}
BitField& BitField::operator=(const BitField& other) = default;
BitField& BitField::operator=(BitField&& other) noexcept {
    if (this != &other) {
        bit_count_ = std::exchange(other.bit_count_, 0);
        words_ = std::move(other.words_);
    }
    return *this;
}
std::size_t BitField::size() const noexcept { return bit_count_; }

void BitField::check_index(std::size_t index) const {
    if (index >= bit_count_) throw std::out_of_range("bit index is outside the bit field");
}
void BitField::check_compatible(const BitField& rhs) const {
    if (bit_count_ != rhs.bit_count_) throw std::invalid_argument("bit fields have different sizes");
}
void BitField::set(std::size_t index) {
    check_index(index);
    words_[index / bits_per_word] |= word_type{1} << (index % bits_per_word);
}
void BitField::reset(std::size_t index) {
    check_index(index);
    words_[index / bits_per_word] &= ~(word_type{1} << (index % bits_per_word));
}
bool BitField::get(std::size_t index) const {
    check_index(index);
    return (words_[index / bits_per_word] & (word_type{1} << (index % bits_per_word))) != 0U;
}
BitField& BitField::operator&=(const BitField& rhs) {
    check_compatible(rhs);
    for (std::size_t i = 0; i < words_.size(); ++i) words_[i] &= rhs.words_[i];
    return *this;
}
BitField& BitField::operator|=(const BitField& rhs) {
    check_compatible(rhs);
    for (std::size_t i = 0; i < words_.size(); ++i) words_[i] |= rhs.words_[i];
    return *this;
}
void BitField::clear_unused_bits() noexcept {
    if (words_.empty() || bit_count_ % bits_per_word == 0) return;
    const auto used = bit_count_ % bits_per_word;
    words_.back() &= (word_type{1} << used) - 1U;
}
BitField BitField::operator~() const {
    BitField result(*this);
    for (auto& word : result.words_) word = ~word;
    result.clear_unused_bits();
    return result;
}
BitField operator&(BitField lhs, const BitField& rhs) { return lhs &= rhs; }
BitField operator|(BitField lhs, const BitField& rhs) { return lhs |= rhs; }
bool operator==(const BitField& lhs, const BitField& rhs) noexcept {
    return lhs.bit_count_ == rhs.bit_count_ && lhs.words_ == rhs.words_;
}
bool operator!=(const BitField& lhs, const BitField& rhs) noexcept { return !(lhs == rhs); }
std::ostream& operator<<(std::ostream& out, const BitField& field) {
    for (std::size_t i = 0; i < field.bit_count_; ++i) out << (field.get(i) ? '1' : '0');
    return out;
}
std::istream& operator>>(std::istream& in, BitField& field) {
    std::string bits;
    if (!(in >> bits)) return in;
    for (const char bit : bits) {
        if (bit != '0' && bit != '1') { in.setstate(std::ios::failbit); return in; }
    }
    if (field.bit_count_ != 0 && bits.size() != field.bit_count_) {
        in.setstate(std::ios::failbit);
        return in;
    }
    BitField parsed(bits.size());
    for (std::size_t i = 0; i < bits.size(); ++i) if (bits[i] == '1') parsed.set(i);
    field = std::move(parsed);
    return in;
}
