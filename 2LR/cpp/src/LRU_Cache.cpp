#include "LRU_Cache.h"

using namespace std;

LRUCache::LRUCache(int cap)
{
    capacity_ = cap;
}

LRUCache::~LRUCache()
{
    LRUNode* cur = head_;
    while (cur != nullptr)
    {
        LRUNode* tmp = cur;
        cur = cur->next;
        delete tmp;
    }
    head_ = nullptr;
    tail_ = nullptr;
    count_ = 0;
    map_.clear();
}

void LRUCache::removeNode(LRUNode* node)
{
    if (node->prev != nullptr)
        node->prev->next = node->next;
    else
        head_ = node->next;

    if (node->next != nullptr)
        node->next->prev = node->prev;
    else
        tail_ = node->prev;

    node->prev = nullptr;
    node->next = nullptr;
}

void LRUCache::pushFront(LRUNode* node)
{
    node->prev = nullptr;
    node->next = head_;
    if (head_ != nullptr)
        head_->prev = node;
    head_ = node;
    if (tail_ == nullptr)
        tail_ = node;
}

void LRUCache::moveToFront(LRUNode* node)
{
    if (node == head_)
        return;
    removeNode(node);
    pushFront(node);
}

void LRUCache::set(int key, int value)
{
    auto it = map_.find(key);
    if (it != map_.end())
    {
        LRUNode* node = it->second;
        node->value = value;
        moveToFront(node);
        return;
    }

    if (capacity_ <= 0)
        return;

    if (count_ == capacity_)
    {
        // удаляем самый старый (tail_)
        LRUNode* old = tail_;
        map_.erase(old->key);
        removeNode(old);
        delete old;
        --count_;
    }

    LRUNode* node = new LRUNode;
    node->key = key;
    node->value = value;
    pushFront(node);
    map_[key] = node;
    ++count_;
}

bool LRUCache::get(int key, int& out)
{
    auto it = map_.find(key);
    if (it == map_.end())
        return false;
    LRUNode* node = it->second;
    out = node->value;
    moveToFront(node);
    return true;
}
