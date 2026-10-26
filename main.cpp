#include "Set.h"
#include <iostream>

Set eratosthenes(Set::value_type limit) {
    Set primes(limit);
    for (Set::value_type number = 2; number <= limit; ++number) primes.insert(number);
    for (Set::value_type divisor = 2; divisor <= limit / divisor; ++divisor) {
        if (!primes.is_member(divisor)) continue;
        for (Set::value_type composite = divisor * divisor;
             composite <= limit; composite += divisor) {
            primes.erase(composite);
            if (composite > limit - divisor) break;
        }
    }
    return primes;
}

int main() {
    std::cout << "Enter the upper limit: ";
    Set::value_type limit = 0;
    if (!(std::cin >> limit) || limit < 2) {
        std::cerr << "The upper limit must be an integer not less than 2.\n";
        return 1;
    }
    std::cout << "Prime numbers not greater than " << limit << ":\n"
              << eratosthenes(limit) << '\n';
    return 0;
}
