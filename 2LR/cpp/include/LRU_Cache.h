#ifndef LRU_CACHE_H
#define LRU_CACHE_H

#include <string>
#include <unordered_map>

// узел двусвязного списка для LRU
struct LRUNode {
    int key;
    int value;
    LRUNode* prev = nullptr;
    LRUNode* next = nullptr;
};

// LRU-кэш: двусвязный список + хеш-таблица, операции за O(1)
class LRUCache {
public:
    LRUCache() = default;
    explicit LRUCache(int cap);
    LRUCache(const LRUCache&) = delete;
    LRUCache& operator=(const LRUCache&) = delete;
    LRUCache(LRUCache&&) = delete;
    LRUCache& operator=(LRUCache&&) = delete;
    ~LRUCache();

    void set(int key, int value);
    bool get(int key, int& out);

    int capacity() const { return capacity_; }
    int size() const { return count_; }

private:
    int capacity_ = 0;
    int count_ = 0;
    LRUNode* head_ = nullptr; // самый свежий
    LRUNode* tail_ = nullptr; // самый старый
    std::unordered_map<int, LRUNode*> map_;

    void moveToFront(LRUNode* node);
    void removeNode(LRUNode* node);
    void pushFront(LRUNode* node);
};

#endif
