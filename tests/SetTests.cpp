#include "Set.h"
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <utility>

namespace { int failures = 0; void check(bool c, const char* m) { if (!c) { std::cerr << "FAILED: " << m << '\n'; ++failures; } } }

int main() {
    Set a(10); a.insert(2); a += 3; a += 5;
    check(a.is_member(2) && a.is_member(3) && a.is_member(5), "insert and membership");
    a.erase(3); check(!a.is_member(3), "erase");
    Set b(10); b += 5; b += 7;
    check((a + b).is_member(2) && (a + b).is_member(7), "set union");
    check((a * b) == (Set(10) + 5), "set intersection");
    check((a - b) == (Set(10) + 2), "set difference");
    check((a * 5) == (Set(10) + 5) && (a * 4) == Set(10), "single-element intersection");
    check((-a).is_member(1) && !(-a).is_member(2), "complement");
    BitField bits = static_cast<BitField>(a); Set restored(bits);
    check(restored == a, "conversion to and from BitField");
    std::istringstream input("{ 2, 3, 4, 6, 8, 10 }"); Set parsed(10); input >> parsed;
    std::ostringstream output; output << parsed;
    check(output.str() == "{ 2, 3, 4, 6, 8, 10 }", "stream round trip");
    std::istringstream inferred_input("{ 2, 7 }"); Set inferred; inferred_input >> inferred;
    check(inferred.max_element() == 7 && inferred.is_member(7), "input infers universe");
    std::istringstream bit_input("01110101010011000010010101000010101111");
    BitField sample_field; bit_input >> sample_field; Set sample(sample_field);
    std::ostringstream sample_output; sample_output << sample;
    check(sample_output.str() == "{ 2, 3, 4, 6, 8, 10, 13, 14, 19, 22, 24, 26, 31, 33, 35, 36, 37, 38 }", "assignment sample mapping");
    Set copy = a; Set moved = std::move(copy); check(moved == a, "copy and move");
    bool range_error = false; try { a.insert(0); } catch (const std::out_of_range&) { range_error = true; }
    check(range_error, "element zero rejected");
    return failures == 0 ? 0 : 1;
}
