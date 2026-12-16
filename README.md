# MultiStack

`MultiStack<T>` хранит несколько стеков в общем массиве фиксированной ёмкости. Если сегмент стека заполняется, свободные ячейки перераспределяются с сохранением порядка элементов.

В CLion откройте проект и запустите цель `MultyStackPolin`, чтобы увидеть пример работы со стеками. Запустите отдельную цель `MultyStackPolinTests`, чтобы выполнить тесты Google Test из `tests/multistack_test.cpp`.

Сборка из командной строки требует CMake 3.16 и компилятор с поддержкой C++17.

```sh
cmake -S . -B build
cmake --build build
cd build
ctest --output-on-failure
```

Для сборки только приложения укажите `-DBUILD_TESTING=OFF` при конфигурации CMake.
