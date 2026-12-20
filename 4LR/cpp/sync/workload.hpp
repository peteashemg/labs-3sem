// Задание 1: запуск потоков, записывающих символы в общий буфер.
#pragma once

#include <atomic>
#include <cstddef>
#include <string>
#include <vector>

using namespace std;

enum class Mode { Race, Mutex, Semaphore, Barrier, SpinLock, SpinWait, Monitor };

const char* modeName(Mode m);

// Общий буфер: cells хранит записанные символы (0 = пустая ячейка), pos - позиция записи.
struct Buffer {
    explicit Buffer(size_t n);
    vector<atomic<char>> cells;
    atomic<size_t> pos;
};

struct RunResult {
    double ms;           // время выполнения, мс
    size_t filled;       // заполненных ячеек
    string sample;       // первые символы буфера
};

// Случайные символы печатаемой части ASCII (коды 33..126), по K штук на поток.
vector<vector<char>> makeRandomChars(int threads, int perThread, unsigned seed);

// Один запуск: T потоков, K символов на поток, режим синхронизации.
RunResult runOnce(Mode mode, int threads, int perThread, const vector<vector<char>>& chars);
