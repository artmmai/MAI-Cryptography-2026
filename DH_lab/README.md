## Сборка

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/DH_tests
```

## Первообразные корни:

```bash
./build/DH_lab roots 23
./build/DH_lab roots 8
./build/DH_lab roots 2
```

Ожидаемые результаты (формат: модуль, (количество), сами корни):

```text
23 (10): 5 7 10 11 14 15 17 19 20 21
8 (0):
2 (1): 1
```