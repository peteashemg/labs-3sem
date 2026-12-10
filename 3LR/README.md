# Лабораторная работа №3 — ООП и юнит-тестирование

- `cpp/` — реализация на C++ (CMake, Google Test / Boost.Test, бенчмарки)
- `go/` — реализация на Go (пакет `ds`, тесты, бенчмарки, покрытие)

## Сборка и тесты

C++:
```
cd cpp && cmake -B build && cmake --build build && ctest --test-dir build
```

Go:
```
cd go && go test ./... && bash scripts/coverage.sh
```
