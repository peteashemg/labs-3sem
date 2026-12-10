#include "hash_table.hpp"

#include <stdexcept>

namespace lab3 {

namespace {
constexpr std::size_t kMinCapacity = 8;
}

HashTable::HashTable(std::size_t capacity, CollisionMode mode)
    : buckets_(nullptr),
      slots_(nullptr),
      capacity_(capacity < kMinCapacity ? kMinCapacity : capacity),
      count_(0),
      mode_(mode) {
    if (mode_ == CollisionMode::Chaining) {
        buckets_ = new ChainNodePtr[capacity_]();
    } else {
        slots_ = new Entry[capacity_];
    }
}

HashTable::HashTable(std::initializer_list<std::pair<int, int>> lst,
                     std::size_t capacity,
                     CollisionMode mode)
    : HashTable(capacity, mode) {
    for (const auto& kv : lst) {
        insert(kv.first, kv.second);
    }
}

HashTable::HashTable(const HashTable& other)
    : buckets_(nullptr),
      slots_(nullptr),
      capacity_(other.capacity_),
      count_(0),
      mode_(other.mode_) {
    if (mode_ == CollisionMode::Chaining) {
        buckets_ = new ChainNodePtr[capacity_]();
        for (std::size_t i = 0; i < capacity_; ++i) {
            for (ChainNode* cur = other.buckets_[i]; cur != nullptr;
                 cur = cur->next) {
                insert(cur->key, cur->value);
            }
        }
    } else {
        slots_ = new Entry[capacity_];
        for (std::size_t i = 0; i < capacity_; ++i) {
            if (other.slots_[i].occupied) {
                insert(other.slots_[i].key, other.slots_[i].value);
            }
        }
    }
}

HashTable::HashTable(HashTable&& other) noexcept
    : buckets_(other.buckets_),
      slots_(other.slots_),
      capacity_(other.capacity_),
      count_(other.count_),
      mode_(other.mode_) {
    other.buckets_ = nullptr;
    other.slots_ = nullptr;
    other.capacity_ = 0;
    other.count_ = 0;
}

HashTable& HashTable::operator=(const HashTable& other) {
    if (this != &other) {
        HashTable tmp(other);
        std::swap(buckets_, tmp.buckets_);
        std::swap(slots_, tmp.slots_);
        std::swap(capacity_, tmp.capacity_);
        std::swap(count_, tmp.count_);
        std::swap(mode_, tmp.mode_);
    }
    return *this;
}

HashTable& HashTable::operator=(HashTable&& other) noexcept {
    if (this != &other) {
        clear();
        delete[] buckets_;
        delete[] slots_;
        buckets_ = other.buckets_;
        slots_ = other.slots_;
        capacity_ = other.capacity_;
        count_ = other.count_;
        mode_ = other.mode_;
        other.buckets_ = nullptr;
        other.slots_ = nullptr;
        other.capacity_ = 0;
        other.count_ = 0;
    }
    return *this;
}

HashTable::~HashTable() {
    clear();
    delete[] buckets_;
    delete[] slots_;
}

std::uint64_t HashTable::hash(int key) const {
    // MurmurHash3 finalizer
    std::uint64_t x = static_cast<std::uint64_t>(key);
    x ^= x >> 33;
    x *= 0xff51afd7ed558ccdULL;
    x ^= x >> 33;
    return x % capacity_;
}

void HashTable::rehash() {
    std::size_t new_capacity = capacity_ * 2;
    if (mode_ == CollisionMode::Chaining) {
        ChainNode** old = buckets_;
        std::size_t old_cap = capacity_;
        buckets_ = new ChainNodePtr[new_capacity]();
        capacity_ = new_capacity;
        count_ = 0;
        for (std::size_t i = 0; i < old_cap; ++i) {
            ChainNode* cur = old[i];
            while (cur != nullptr) {
                ChainNode* next = cur->next;
                insert(cur->key, cur->value);
                delete cur;
                cur = next;
            }
        }
        delete[] old;
    } else {
        Entry* old = slots_;
        std::size_t old_cap = capacity_;
        slots_ = new Entry[new_capacity];
        capacity_ = new_capacity;
        count_ = 0;
        for (std::size_t i = 0; i < old_cap; ++i) {
            if (old[i].occupied) {
                insert(old[i].key, old[i].value);
            }
        }
        delete[] old;
    }
}

void HashTable::insert(int key, int value) {
    if ((count_ + 1) * 4 > capacity_ * 3) {
        rehash();
    }
    std::uint64_t idx = hash(key);
    if (mode_ == CollisionMode::Chaining) {
        for (ChainNode* cur = buckets_[idx]; cur != nullptr; cur = cur->next) {
            if (cur->key == key) {
                cur->value = value;
                return;
            }
        }
        buckets_[idx] = new ChainNode(key, value, buckets_[idx]);
        ++count_;
    } else {
        std::size_t i = static_cast<std::size_t>(idx);
        for (std::size_t step = 0; step < capacity_; ++step) {
            std::size_t pos = (i + step) % capacity_;
            if (!slots_[pos].occupied) {
                slots_[pos] = Entry(key, value);
                ++count_;
                return;
            }
            if (slots_[pos].key == key) {
                slots_[pos].value = value;
                return;
            }
        }
    }
}

bool HashTable::find(int key, int& out_value) const {
    std::uint64_t idx = hash(key);
    if (mode_ == CollisionMode::Chaining) {
        for (ChainNode* cur = buckets_[idx]; cur != nullptr; cur = cur->next) {
            if (cur->key == key) {
                out_value = cur->value;
                return true;
            }
        }
        return false;
    }
    std::size_t i = static_cast<std::size_t>(idx);
    for (std::size_t step = 0; step < capacity_; ++step) {
        std::size_t pos = (i + step) % capacity_;
        if (!slots_[pos].occupied) {
            return false;
        }
        if (slots_[pos].key == key) {
            out_value = slots_[pos].value;
            return true;
        }
    }
    return false;
}

bool HashTable::erase(int key) {
    std::uint64_t idx = hash(key);
    if (mode_ == CollisionMode::Chaining) {
        ChainNode* prev = nullptr;
        ChainNode* cur = buckets_[idx];
        while (cur != nullptr) {
            if (cur->key == key) {
                if (prev == nullptr) {
                    buckets_[idx] = cur->next;
                } else {
                    prev->next = cur->next;
                }
                delete cur;
                --count_;
                return true;
            }
            prev = cur;
            cur = cur->next;
        }
        return false;
    }
    std::size_t i = static_cast<std::size_t>(idx);
    for (std::size_t step = 0; step < capacity_; ++step) {
        std::size_t pos = (i + step) % capacity_;
        if (!slots_[pos].occupied) {
            return false;
        }
        if (slots_[pos].key == key) {
            slots_[pos].occupied = false;
            --count_;
            return true;
        }
    }
    return false;
}

void HashTable::clear() {
    if (mode_ == CollisionMode::Chaining && buckets_ != nullptr) {
        for (std::size_t i = 0; i < capacity_; ++i) {
            ChainNode* cur = buckets_[i];
            while (cur != nullptr) {
                ChainNode* next = cur->next;
                delete cur;
                cur = next;
            }
            buckets_[i] = nullptr;
        }
    } else if (mode_ == CollisionMode::LinearProbing && slots_ != nullptr) {
        for (std::size_t i = 0; i < capacity_; ++i) {
            slots_[i].occupied = false;
        }
    }
    count_ = 0;
}

void HashTable::write_text(std::ostream& os) const {
    os << count_ << '\n';
    if (mode_ == CollisionMode::Chaining) {
        for (std::size_t i = 0; i < capacity_; ++i) {
            for (ChainNode* cur = buckets_[i]; cur != nullptr;
                 cur = cur->next) {
                os << cur->key << ' ' << cur->value << '\n';
            }
        }
    } else {
        for (std::size_t i = 0; i < capacity_; ++i) {
            if (slots_[i].occupied) {
                os << slots_[i].key << ' ' << slots_[i].value << '\n';
            }
        }
    }
}

void HashTable::read_text(std::istream& is) {
    std::size_t n = 0;
    if (!(is >> n)) {
        return;
    }
    clear();
    for (std::size_t i = 0; i < n; ++i) {
        int k = 0, v = 0;
        is >> k >> v;
        insert(k, v);
    }
}

void HashTable::write_binary(std::ostream& os) const {
    os.write(reinterpret_cast<const char*>(&count_), sizeof(count_));
    if (mode_ == CollisionMode::Chaining) {
        for (std::size_t i = 0; i < capacity_; ++i) {
            for (ChainNode* cur = buckets_[i]; cur != nullptr;
                 cur = cur->next) {
                os.write(reinterpret_cast<const char*>(&cur->key), sizeof(int));
                os.write(reinterpret_cast<const char*>(&cur->value),
                         sizeof(int));
            }
        }
    } else {
        for (std::size_t i = 0; i < capacity_; ++i) {
            if (slots_[i].occupied) {
                os.write(reinterpret_cast<const char*>(&slots_[i].key),
                         sizeof(int));
                os.write(reinterpret_cast<const char*>(&slots_[i].value),
                         sizeof(int));
            }
        }
    }
}

void HashTable::read_binary(std::istream& is) {
    std::size_t n = 0;
    if (!is.read(reinterpret_cast<char*>(&n), sizeof(n))) {
        return;
    }
    clear();
    for (std::size_t i = 0; i < n; ++i) {
        int k = 0, v = 0;
        is.read(reinterpret_cast<char*>(&k), sizeof(int));
        is.read(reinterpret_cast<char*>(&v), sizeof(int));
        insert(k, v);
    }
}

std::ostream& operator<<(std::ostream& os, const HashTable& ht) {
    ht.write_text(os);
    return os;
}

std::istream& operator>>(std::istream& is, HashTable& ht) {
    ht.read_text(is);
    return is;
}

} // namespace lab3
