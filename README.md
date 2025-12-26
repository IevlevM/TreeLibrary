# TreeLibrary

Библиотека для работы с деревьями и циклическими буферами на C++.

## Структура проекта
- `treelib.hpp` — реализация классов Tree и CircularBuffer
- `example.cpp` — пример использования
- `test.cpp` — тесты
- `CMakeLists.txt` — конфигурация сборки

## Сборка и запуск

### Linux/macOS:
```bash
git clone https://github.com/ваш-логин/TreeLibrary.git
cd TreeLibrary
mkdir build && cd build
cmake .. && make
./example      # запуск примера
./run_tests    # запуск тестов