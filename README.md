# list-Algorithms

Шаблонный односвязный список `List<T>` на C++20 с итератором, добавлением элементов в начало и конец, удалением первого элемента, копированием и перемещением. Пример использования находится в `main.cpp`.

## Сборка и тесты

Требуются CMake 3.20+ и компилятор с поддержкой C++20. При первой сборке с тестами CMake загрузит GoogleTest.

```sh
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```
