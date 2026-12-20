#ifndef HASHTABLE_CONVOLUTION_H
#define HASHTABLE_CONVOLUTION_H

#include <cstddef>
#include <string>
#include <vector>

// хеш-функция методом свёртки: ключ (строка) разбивается на части,
// каждая часть превращается в число и все части складываются
unsigned long long convolutionHash(const std::string& key, unsigned long long mod);

// режим разрешения коллизий
enum CollisionMode {
    LINEAR_PROBING = 0,
    DOUBLE_HASHING = 1
};

// хеш-таблица со строковыми ключами и целочисленными значениями
class HashTable {
public:
    HashTable() = default;
    HashTable(size_t capacity, CollisionMode m);
    HashTable(const HashTable&) = delete;
    HashTable& operator=(const HashTable&) = delete;
    HashTable(HashTable&&) = delete;
    HashTable& operator=(HashTable&&) = delete;
    ~HashTable() = default;

    void insert(const std::string& key, int value);
    bool find(const std::string& key, int& out) const;
    bool erase(const std::string& key);

    size_t size() const { return count; }
    size_t capacity() const { return cap; }
    CollisionMode collisionMode() const { return mode; }

private:
    struct Entry {
        std::string key;
        int value = 0;
        bool used = false;
    };

    std::vector<Entry> table;
    size_t cap = 0;
    size_t count = 0;
    CollisionMode mode = LINEAR_PROBING;

    size_t hash1(const std::string& key) const;
    size_t hash2(const std::string& key) const;
    size_t probe(const std::string& key, size_t i) const;
};

#endif
