#include "LRU_Cache.h"

using namespace std;

LRUCache::LRUCache(int cap)
{
    capacity = cap;
}

LRUCache::~LRUCache()
{
    LRUNode* cur = head;
    while (cur != nullptr)
    {
        LRUNode* tmp = cur;
        cur = cur->next;
        delete tmp;
    }
    head = nullptr;
    tail = nullptr;
    count = 0;
    map.clear();
}

void LRUCache::removeNode(LRUNode* node)
{
    if (node->prev != nullptr)
        node->prev->next = node->next;
    else
        head = node->next;

    if (node->next != nullptr)
        node->next->prev = node->prev;
    else
        tail = node->prev;

    node->prev = nullptr;
    node->next = nullptr;
}

void LRUCache::pushFront(LRUNode* node)
{
    node->prev = nullptr;
    node->next = head;
    if (head != nullptr)
        head->prev = node;
    head = node;
    if (tail == nullptr)
        tail = node;
}

void LRUCache::moveToFront(LRUNode* node)
{
    if (node == head)
        return;
    removeNode(node);
    pushFront(node);
}

void LRUCache::set(int key, int value)
{
    auto it = map.find(key);
    if (it != map.end())
    {
        LRUNode* node = it->second;
        node->value = value;
        moveToFront(node);
        return;
    }

    if (capacity <= 0)
        return;

    if (count == capacity)
    {
        // удаляем самый старый (tail)
        LRUNode* old = tail;
        map.erase(old->key);
        removeNode(old);
        delete old;
        --count;
    }

    LRUNode* node = new LRUNode;
    node->key = key;
    node->value = value;
    pushFront(node);
    map[key] = node;
    ++count;
}

bool LRUCache::get(int key, int& out)
{
    auto it = map.find(key);
    if (it == map.end())
        return false;
    LRUNode* node = it->second;
    out = node->value;
    moveToFront(node);
    return true;
}
