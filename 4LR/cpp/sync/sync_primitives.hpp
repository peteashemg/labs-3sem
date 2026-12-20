// Задание 1: примитивы синхронизации, реализованные вручную там, где
// в C++17 нет готовых (барьер и семафор).
#pragma once

#include <atomic>
#include <condition_variable>
#include <mutex>

using namespace std;

// SpinLock: чистое активное ожидание без уступки процессора.
class SpinLock {
public:
    void lock();
    void unlock();

private:
    atomic_flag flag_ = ATOMIC_FLAG_INIT;
};

// SpinWait: активное ожидание с нарастающей паузой, затем уступка процессора.
class SpinWaitLock {
public:
    void lock();
    void unlock();

private:
    static constexpr int kSpinLimit = 10;
    atomic_flag flag_ = ATOMIC_FLAG_INIT;
};

// Monitor: мьютекс и условная переменная (аналог Monitor.Enter/Exit/Wait/Pulse из .NET).
class Monitor {
public:
    void lock();
    void unlock();
    // Вызывается при удержанном мониторе; ждёт сигнала и снова удерживает монитор.
    void wait();
    void pulseAll();

private:
    mutex mtx_;
    condition_variable cv_;
};

// Счётный семафор на condition_variable.
class CountingSemaphore {
public:
    explicit CountingSemaphore(int count);
    void acquire();
    void release();

private:
    mutex mtx_;
    condition_variable cv_;
    int count_;
};

// Семафор с одним разрешением, оформленный как блокировка.
class SemaphoreLock {
public:
    SemaphoreLock();
    void lock();
    void unlock();

private:
    CountingSemaphore sem_;
};

// Барьер: все участники ждут друг друга, затем продолжают работу вместе.
class Barrier {
public:
    explicit Barrier(int participants);
    void arriveAndWait();

private:
    mutex mtx_;
    condition_variable cv_;
    int total_;
    int waiting_;
    long long generation_;
};
