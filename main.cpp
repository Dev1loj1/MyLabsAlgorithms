#include "MultiStack.h"

#include <iostream>

int main() {
    MultiStack<int> multistack(3, 14);
    multistack.push(0, 3);
    multistack.push(2, 4);
    multistack.print(std::cout);
}
