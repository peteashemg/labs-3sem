#ifndef SET_PARTITION_H
#define SET_PARTITION_H

#include <cstddef>
#include <vector>

// АТД Множество на хеш-таблице с цепочками (без дубликатов).
// add / del / contains — O(1) в среднем.
class Set {
public:
    Set() = default;
    Set(const Set&) = delete;
    Set& operator=(const Set&) = delete;

    void add(int value);          // SETADD
    bool del(int value);          // SETDEL
    bool contains(int value) const; // SET_AT
    void print() const;
    long long sum() const;
    size_t size() const;
    std::vector<int> elements() const;

private:
    std::vector<std::vector<int>> buckets_ = std::vector<std::vector<int>>(8);
    size_t count_ = 0;
    size_t bucketOf(int value, size_t nb) const;
    void rehash(size_t nb);
};

// разбиение множества на k непересекающихся подмножеств с равной суммой;
// возвращает true и заполняет parts, если разбиение возможно
bool partitionIntoEqualSums(const Set& s, int k, std::vector<std::vector<int>>& parts);

#endif
