#pragma once
#include <cstddef>
#include <iosfwd>
#include <vector>

class BitField {
public:
    using word_type = unsigned int;
    explicit BitField(std::size_t bit_count = 0);
    BitField(const BitField& other);
    BitField(BitField&& other) noexcept;
    BitField& operator=(const BitField& other);
    BitField& operator=(BitField&& other) noexcept;
    ~BitField() = default;
    [[nodiscard]] std::size_t size() const noexcept;
    void set(std::size_t index);
    void reset(std::size_t index);
    [[nodiscard]] bool get(std::size_t index) const;
    BitField& operator&=(const BitField& rhs);
    BitField& operator|=(const BitField& rhs);
    [[nodiscard]] BitField operator~() const;
    friend BitField operator&(BitField lhs, const BitField& rhs);
    friend BitField operator|(BitField lhs, const BitField& rhs);
    friend bool operator==(const BitField& lhs, const BitField& rhs) noexcept;
    friend bool operator!=(const BitField& lhs, const BitField& rhs) noexcept;
    friend std::ostream& operator<<(std::ostream& out, const BitField& field);
    friend std::istream& operator>>(std::istream& in, BitField& field);
private:
    static constexpr std::size_t bits_per_word = sizeof(word_type) * 8;
    std::size_t bit_count_{};
    std::vector<word_type> words_;
    void check_index(std::size_t index) const;
    void check_compatible(const BitField& rhs) const;
    void clear_unused_bits() noexcept;
};
