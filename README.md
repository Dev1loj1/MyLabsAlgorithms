# QueueOnList-Algorithms

FIFO-очередь целых чисел на односвязном списке. Операции `push`, `pop`, `front`, `empty` и `size` выполняются за O(1). Методы `front` и `pop` для пустой очереди выбрасывают `std::out_of_range`.

## Сборка и тесты

Потребуются CMake 3.24 или новее и компилятор с поддержкой C++20. Для тестов CMake использует установленный GoogleTest или загружает его при настройке.

```sh
cmake -S . -B build
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

`QueueOnListPolin` — демонстрационная программа, `QueueTests` — тесты очереди.
