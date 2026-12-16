# Dlist-Algorithms

Шаблонный двусвязный список `DLinkedList<T>` на C++20. Поддерживает вставку и удаление элементов, двунаправленный обход и смещения итераторов.

## Сборка и тесты

Требуются CMake 4.3 и компилятор с поддержкой C++20. Если GoogleTest не установлен, CMake загрузит его при настройке проекта.

```sh
cmake -S . -B build
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```
