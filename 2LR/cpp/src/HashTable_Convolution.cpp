#include "HashTable_Convolution.h"

#include <cstdio>

using namespace std;

// Плюсы метода свёртки:
//   - прост в реализации, работает для строк любой длины;
//   - хорошо "перемешивает" ключи, если части выбраны удачно;
//   - не требует специальных знаний о распределении ключей.
// Минусы метода свёртки:
//   - качество сильно зависит от размера части и модуля;
//   - возможны кластеры при неудачном выборе основания;
//   - не гарантирует равномерность для произвольных данных.

unsigned long long convolutionHash(const string& key, unsigned long long mod)
{
    // Метод свёртки: каждый символ превращаем в трёхзначный код (ASCII),
    // получаем десятичную запись ключа, режем её на части по 3 цифры
    // слева направо и складываем части. Пример: 523456795 -> 523+456+795 = 1774.
    // числовой ключ — его цифры; строковый — коды символов по 3 цифры
    string digits;
    bool numeric = !key.empty();
    for (unsigned char c : key)
        if (c < '0' || c > '9') numeric = false;
    if (numeric)
        digits = key;
    else
        for (unsigned char c : key)
        {
            char buf[4];
            snprintf(buf, sizeof buf, "%03d", (int)c);
            digits += buf;
        }
    unsigned long long sum = 0;
    for (size_t i = 0; i < digits.size(); i += 3)
    {
        unsigned long long part = 0;
        for (size_t j = i; j < i + 3 && j < digits.size(); ++j)
            part = part * 10 + (unsigned long long)(digits[j] - '0');
        sum += part;
    }
    return sum % mod;
}

HashTable::HashTable(size_t capacity, CollisionMode m)
{
    cap = capacity;
    mode = m;
    table.resize(cap);
    count = 0;
}

size_t HashTable::hash1(const string& key) const
{
    return (size_t)convolutionHash(key, cap);
}

size_t HashTable::hash2(const string& key) const
{
    // вторичный хеш в диапазоне 1..cap-1: шаг взаимно прост с простым cap
    return 1 + (size_t)(convolutionHash(key, cap - 1));
}

size_t HashTable::probe(const string& key, size_t i) const
{
    if (mode == LINEAR_PROBING)
        return (hash1(key) + i) % cap;
    // двойное хеширование
    return (hash1(key) + i * hash2(key)) % cap;
}

void HashTable::insert(const string& key, int value)
{
    if (cap == 0)
        return;
    for (size_t i = 0; i < cap; ++i)
    {
        size_t idx = probe(key, i);
        if (!table[idx].used)
        {
            table[idx].key = key;
            table[idx].value = value;
            table[idx].used = true;
            ++count;
            return;
        }
        if (table[idx].key == key)
        {
            table[idx].value = value;
            return;
        }
    }
}

bool HashTable::find(const string& key, int& out) const
{
    if (cap == 0)
        return false;
    for (size_t i = 0; i < cap; ++i)
    {
        size_t idx = probe(key, i);
        if (!table[idx].used)
            return false;
        if (table[idx].key == key)
        {
            out = table[idx].value;
            return true;
        }
    }
    return false;
}

bool HashTable::erase(const string& key)
{
    if (cap == 0)
        return false;
    for (size_t i = 0; i < cap; ++i)
    {
        size_t idx = probe(key, i);
        if (!table[idx].used)
            return false;
        if (table[idx].key == key)
        {
            table[idx].used = false;
            --count;
            return true;
        }
    }
    return false;
}
