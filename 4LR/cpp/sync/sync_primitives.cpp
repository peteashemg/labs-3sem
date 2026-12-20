#include "sync_primitives.hpp"

#include <thread>

using namespace std;

void SpinLock::lock() {
    while (flag_.test_and_set(memory_order_acquire)) {
    }
}

void SpinLock::unlock() { flag_.clear(memory_order_release); }

void SpinWaitLock::lock() {
    int spins = 0;
    while (flag_.test_and_set(memory_order_acquire)) {
        if (spins < kSpinLimit) {
            for (int i = 0; i < (1 << spins); ++i) {
                atomic_signal_fence(memory_order_seq_cst);
            }
            ++spins;
        } else {
            this_thread::yield();
        }
    }
}

void SpinWaitLock::unlock() { flag_.clear(memory_order_release); }

void Monitor::lock() { mtx_.lock(); }

void Monitor::unlock() { mtx_.unlock(); }

void Monitor::wait() {
    unique_lock<mutex> lk(mtx_, adopt_lock);
    cv_.wait(lk);
    lk.release();  // монитор остаётся удержанным вызывающим потоком
}

void Monitor::pulseAll() { cv_.notify_all(); }

CountingSemaphore::CountingSemaphore(int count) : count_(count) {}

void CountingSemaphore::acquire() {
    unique_lock<mutex> lk(mtx_);
    cv_.wait(lk, [this] { return count_ > 0; });
    --count_;
}

void CountingSemaphore::release() {
    {
        lock_guard<mutex> lk(mtx_);
        ++count_;
    }
    cv_.notify_one();
}

SemaphoreLock::SemaphoreLock() : sem_(1) {}

void SemaphoreLock::lock() { sem_.acquire(); }

void SemaphoreLock::unlock() { sem_.release(); }

Barrier::Barrier(int participants)
    : total_(participants), waiting_(0), generation_(0) {}

void Barrier::arriveAndWait() {
    unique_lock<mutex> lk(mtx_);
    const long long gen = generation_;
    if (++waiting_ == total_) {
        waiting_ = 0;
        ++generation_;
        cv_.notify_all();
        return;
    }
    cv_.wait(lk, [this, gen] { return gen != generation_; });
}
