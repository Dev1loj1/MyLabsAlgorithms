#include "BitField.h"
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <utility>

namespace { int failures = 0; void check(bool c, const char* m) { if (!c) { std::cerr << "FAILED: " << m << '\n'; ++failures; } } }

int main() {
    BitField field(35); field.set(0); field.set(31); field.set(34);
    check(field.get(0) && field.get(31) && field.get(34), "set/get across words");
    field.reset(31); check(!field.get(31), "reset");
    bool range_error = false; try { field.set(35); } catch (const std::out_of_range&) { range_error = true; }
    check(range_error, "bounds check");
    std::istringstream input("01110101010011000010010101000010101111");
    BitField sample; input >> sample; std::ostringstream output; output << sample;
    check(output.str() == "01110101010011000010010101000010101111", "stream round trip");
    BitField left(5), right(5); left.set(0); left.set(2); right.set(2); right.set(3);
    check((left & right).get(2) && !(left & right).get(0), "intersection");
    check((left | right).get(0) && (left | right).get(3), "union");
    check((~left).get(1) && !(~left).get(0), "complement");
    BitField copy = left; check(copy == left, "copy constructor");
    BitField moved = std::move(copy); check(moved == left, "move constructor");
    BitField assigned; assigned = moved; check(assigned == left, "copy assignment");
    bool size_error = false; try { left |= BitField(6); } catch (const std::invalid_argument&) { size_error = true; }
    check(size_error, "different sizes rejected");
    return failures == 0 ? 0 : 1;
}
