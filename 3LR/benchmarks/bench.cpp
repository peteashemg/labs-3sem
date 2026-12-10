#include <chrono>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

#include "array.hpp"
#include "linked_list.hpp"
#include "stack.hpp"
#include "queue.hpp"
#include "hash_table.hpp"
#include "binary_tree.hpp"

namespace {

using Clock = std::chrono::steady_clock;

template <typename Fn>
double measure_ms(Fn&& fn) {
    auto start = Clock::now();
    fn();
    auto end = Clock::now();
    return std::chrono::duration<double, std::milli>(end - start).count();
}

void print_row(const std::string& name, double ms) {
    std::cout << std::left << std::setw(28) << name
              << std::right << std::fixed << std::setprecision(3)
              << ms << " ms\n";
}

} // namespace

int main() {
    using namespace lab3;

    constexpr int N = 10000;

    std::cout << "=== Бенчмарки структур данных (N = " << N << ") ===\n\n";

    {
        Array a;
        double ms = measure_ms([&] {
            for (int i = 0; i < N; ++i) {
                a.push_back(i);
            }
        });
        print_row("Array::push_back", ms);
    }

    {
        LinkedList l;
        double ms = measure_ms([&] {
            for (int i = 0; i < N; ++i) {
                l.push_back(i);
            }
        });
        print_row("LinkedList::push_back", ms);
    }

    {
        LinkedList l;
        double ms = measure_ms([&] {
            for (int i = 0; i < N; ++i) {
                l.push_front(i);
            }
        });
        print_row("LinkedList::push_front", ms);
    }

    {
        Stack s;
        double ms = measure_ms([&] {
            for (int i = 0; i < N; ++i) {
                s.push(i);
            }
        });
        print_row("Stack::push", ms);
    }

    {
        Queue q;
        double ms = measure_ms([&] {
            for (int i = 0; i < N; ++i) {
                q.push(i);
            }
        });
        print_row("Queue::push", ms);
    }

    {
        HashTable ht;
        double ms = measure_ms([&] {
            for (int i = 0; i < N; ++i) {
                ht.insert(i, i);
            }
        });
        print_row("HashTable::insert", ms);
    }

    {
        HashTable ht;
        for (int i = 0; i < N; ++i) {
            ht.insert(i, i);
        }
        int sink = 0;
        double ms = measure_ms([&] {
            for (int i = 0; i < N; ++i) {
                int v = 0;
                if (ht.find(i, v)) {
                    sink += v;
                }
            }
        });
        print_row("HashTable::find", ms);
        (void)sink;
    }

    {
        BinaryTree t;
        std::vector<int> values(N);
        for (int i = 0; i < N; ++i) {
            values[i] = (i * 7919) % 100003;
        }
        double ms = measure_ms([&] {
            for (int v : values) {
                t.insert(v);
            }
        });
        print_row("BinaryTree::insert", ms);
    }

    {
        BinaryTree t;
        for (int i = 0; i < N; ++i) {
            t.insert((i * 7919) % 100003);
        }
        int sink = 0;
        double ms = measure_ms([&] {
            for (int i = 0; i < N; ++i) {
                if (t.contains((i * 7919) % 100003)) {
                    ++sink;
                }
            }
        });
        print_row("BinaryTree::contains", ms);
        (void)sink;
    }

    return 0;
}
