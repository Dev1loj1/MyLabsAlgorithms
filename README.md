# StackOnList-Algorithms

Шаблонный стек `Stack<T>` на односвязном списке `List<T>`. Операции `push`, `pop`, `top`, `size` и `empty` выполняются за O(1). Вызов `pop` или `top` для пустого стека выбрасывает `std::out_of_range`.

## Сборка и тесты

Нужны CMake 3.20+ и компилятор с поддержкой C++20. Если GoogleTest не установлен, CMake загрузит его при настройке проекта.

```bash
cmake -S . -B build
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```
