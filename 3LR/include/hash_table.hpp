#pragma once

#include <cstddef>
#include <cstdint>
#include <initializer_list>
#include <ostream>
#include <istream>
#include <utility>

namespace lab3 {

class HashTable {
public:
    enum class CollisionMode { Chaining, LinearProbing };

    explicit HashTable(std::size_t capacity = 16,
                       CollisionMode mode = CollisionMode::Chaining);
    HashTable(std::initializer_list<std::pair<int, int>> lst,
              std::size_t capacity = 16,
              CollisionMode mode = CollisionMode::Chaining);
    HashTable(const HashTable& other);
    HashTable(HashTable&& other) noexcept;
    HashTable& operator=(const HashTable& other);
    HashTable& operator=(HashTable&& other) noexcept;
    ~HashTable();

    void insert(int key, int value);
    bool find(int key, int& out_value) const;
    bool erase(int key);
    void clear();

    std::size_t size() const noexcept { return count_; }
    std::size_t capacity() const noexcept { return capacity_; }
    bool empty() const noexcept { return count_ == 0; }

    void write_text(std::ostream& os) const;
    void read_text(std::istream& is);
    void write_binary(std::ostream& os) const;
    void read_binary(std::istream& is);

    friend std::ostream& operator<<(std::ostream& os, const HashTable& ht);
    friend std::istream& operator>>(std::istream& is, HashTable& ht);

    struct Entry {
        int key;
        int value;
        bool occupied;
        Entry() : key(0), value(0), occupied(false) {}
        Entry(int k, int v) : key(k), value(v), occupied(true) {}
    };

    struct ChainNode {
        int key;
        int value;
        ChainNode* next;
        ChainNode(int k, int v, ChainNode* n = nullptr)
            : key(k), value(v), next(n) {}
    };

    using ChainNodePtr = ChainNode*;

private:
    std::uint64_t hash(int key) const;
    void rehash();

    ChainNode** buckets_;
    Entry* slots_;
    std::size_t capacity_;
    std::size_t count_;
    CollisionMode mode_;
};

} // namespace lab3
