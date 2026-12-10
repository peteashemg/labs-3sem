#include "Set_Partition.h"

#include <algorithm>
#include <iostream>

using namespace std;

size_t Set::bucketOf(int value, size_t nb) const
{
    return (size_t)(unsigned int)value % nb;
}

void Set::rehash(size_t nb)
{
    vector<vector<int>> nbk(nb);
    for (const auto& b : buckets_)
        for (int v : b)
            nbk[bucketOf(v, nb)].push_back(v);
    buckets_.swap(nbk);
}

void Set::add(int value)
{
    if (contains(value))
        return;
    if (count_ + 1 > buckets_.size())
        rehash(buckets_.size() * 2);      // коэффициент заполнения <= 1
    buckets_[bucketOf(value, buckets_.size())].push_back(value);
    ++count_;
}

bool Set::del(int value)
{
    auto& b = buckets_[bucketOf(value, buckets_.size())];
    auto it = find(b.begin(), b.end(), value);
    if (it == b.end())
        return false;
    b.erase(it);
    --count_;
    return true;
}

bool Set::contains(int value) const
{
    const auto& b = buckets_[bucketOf(value, buckets_.size())];
    return find(b.begin(), b.end(), value) != b.end();
}

vector<int> Set::elements() const
{
    vector<int> r;
    for (const auto& b : buckets_)
        r.insert(r.end(), b.begin(), b.end());
    sort(r.begin(), r.end());
    return r;
}

void Set::print() const
{
    cout << "{";
    vector<int> e = elements();
    for (size_t i = 0; i < e.size(); ++i)
    {
        if (i > 0)
            cout << ", ";
        cout << e[i];
    }
    cout << "}";
}

long long Set::sum() const
{
    long long t = 0;
    for (int v : elements())
        t += v;
    return t;
}

size_t Set::size() const
{
    return count_;
}

// backtracking: раскладываем элементы (по убыванию) по k корзинам с суммой target
static bool place(const vector<int>& a, size_t idx, long long target,
                  vector<long long>& sums, vector<vector<int>>& parts)
{
    if (idx == a.size())
        return true;
    int x = a[idx];
    for (size_t j = 0; j < sums.size(); ++j)
    {
        if (sums[j] + x > target)
            continue;
        // пропускаем симметричные пустые корзины
        if (sums[j] == 0 && parts[j].empty())
        {
            bool dupEmpty = false;
            for (size_t p = 0; p < j; ++p)
                if (parts[p].empty()) { dupEmpty = true; break; }
            if (dupEmpty)
                continue;
        }
        sums[j] += x;
        parts[j].push_back(x);
        if (place(a, idx + 1, target, sums, parts))
            return true;
        sums[j] -= x;
        parts[j].pop_back();
    }
    return false;
}

bool partitionIntoEqualSums(const Set& s, int k, vector<vector<int>>& parts)
{
    parts.clear();
    if (k <= 0)
        return false;
    vector<int> a = s.elements();
    long long total = s.sum();
    if (total % k != 0 || (size_t)k > a.size())
        return false;
    long long target = total / k;
    sort(a.begin(), a.end(), greater<int>());
    if (a.empty() || a[0] > target)
        return false;
    vector<long long> sums(k, 0);
    parts.assign(k, {});
    if (!place(a, 0, target, sums, parts))
    {
        parts.clear();
        return false;
    }
    return true;
}
