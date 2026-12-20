#include "workload.hpp"
#include "sync_primitives.hpp"

#include <algorithm>
#include <chrono>
#include <random>
#include <thread>

using namespace std;

const char* modeName(Mode m) {
    switch (m) {
        case Mode::Race:      return "Без синхронизации (гонка)";
        case Mode::Mutex:     return "Mutex (std::mutex)";
        case Mode::Semaphore: return "Semaphore (счётный, 1)";
        case Mode::Barrier:   return "Barrier (собственный)";
        case Mode::SpinLock:  return "SpinLock";
        case Mode::SpinWait:  return "SpinWait";
        case Mode::Monitor:   return "Monitor (mutex + cond. var.)";
    }
    return "";
}

Buffer::Buffer(size_t n) : cells(n), pos(0) {
    for (auto& c : cells) c.store(0, memory_order_relaxed);
}

vector<vector<char>> makeRandomChars(int threads, int perThread, unsigned seed) {
    mt19937 rng(seed);
    uniform_int_distribution<int> dist(33, 126);
    vector<vector<char>> chars(threads, vector<char>(perThread));
    for (auto& v : chars)
        for (auto& c : v) c = static_cast<char>(dist(rng));
    return chars;
}

namespace {

// Гонка: чтение позиции, запись символа и сохранение позиции + 1 не атомарны вместе.
void raceWorker(Buffer& b, const vector<char>& chars) {
    for (char c : chars) {
        size_t p = b.pos.load(memory_order_relaxed);
        if (p < b.cells.size()) b.cells[p].store(c, memory_order_relaxed);
        b.pos.store(p + 1, memory_order_relaxed);
    }
}

// Запись под блокировкой любого типа с методами lock() и unlock().
template <class Lock>
void lockedWorker(Lock& lk, Buffer& b, const vector<char>& chars) {
    for (char c : chars) {
        lk.lock();
        size_t p = b.pos.load(memory_order_relaxed);
        b.cells[p].store(c, memory_order_relaxed);
        b.pos.store(p + 1, memory_order_relaxed);
        lk.unlock();
    }
}

}  // namespace

RunResult runOnce(Mode mode, int threads, int perThread, const vector<vector<char>>& chars) {
    const size_t total = static_cast<size_t>(threads) * perThread;
    Buffer buf(total);
    mutex mtx;
    SpinLock spin;
    SpinWaitLock spinWait;
    Monitor mon;
    SemaphoreLock sem;
    Barrier bar(threads);

    vector<thread> workers;
    workers.reserve(threads);
    // Все потоки стартуют одновременно по общему сигналу.
    atomic<bool> go(false);

    for (int t = 0; t < threads; ++t) {
        workers.emplace_back([&, t] {
            while (!go.load(memory_order_acquire)) this_thread::yield();
            switch (mode) {
                case Mode::Race:      raceWorker(buf, chars[t]); break;
                case Mode::Mutex:     lockedWorker(mtx, buf, chars[t]); break;
                case Mode::Semaphore: lockedWorker(sem, buf, chars[t]); break;
                case Mode::SpinLock:  lockedWorker(spin, buf, chars[t]); break;
                case Mode::SpinWait:  lockedWorker(spinWait, buf, chars[t]); break;
                case Mode::Monitor:   lockedWorker(mon, buf, chars[t]); break;
                case Mode::Barrier:
                    // Раунд r: каждый поток пишет в свой слот, затем все ждут друг друга.
                    for (int r = 0; r < perThread; ++r) {
                        buf.cells[static_cast<size_t>(r) * threads + t].store(
                            chars[t][r], memory_order_relaxed);
                        bar.arriveAndWait();
                    }
                    break;
            }
        });
    }

    auto t0 = chrono::steady_clock::now();
    go.store(true, memory_order_release);
    for (auto& w : workers) w.join();
    auto t1 = chrono::steady_clock::now();

    RunResult res;
    res.ms = chrono::duration<double, milli>(t1 - t0).count();
    res.filled = 0;
    for (auto& c : buf.cells)
        if (c.load(memory_order_relaxed) != 0) ++res.filled;
    for (size_t i = 0; i < min<size_t>(total, 60); ++i) {
        char c = buf.cells[i].load(memory_order_relaxed);
        res.sample.push_back(c ? c : '.');
    }
    return res;
}
