#include "DLinkedList.h"
#include <iostream>

int main() {
    DLinkedList<int> numbers;
    numbers.push_back(10);
    numbers.push_back(20);
    numbers.push_front(5);

    auto it = numbers.begin() + 1;
    *it = 15;

    for (int value : numbers) std::cout << value << ' ';
    std::cout << '\n';
}
