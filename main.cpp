#include "queue.h"

#include <iostream>

int main() {
    Queue queue;
    queue.push(10);
    queue.push(20);
    queue.push(30);

    while (!queue.empty()) {
        std::cout << queue.front() << '\n';
        queue.pop();
    }
}
