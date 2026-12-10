#include "Array_Subsets.h"

#include <algorithm>
#include <iostream>
#include <set>

using namespace std;

vector<vector<string>> allSubsets(const vector<string>& arr)
{
    // перебираем 2^n масок, отбрасываем повторы через set,
    // порядок: по размеру, затем лексикографически (как в условии)
    set<vector<string>> unique;
    size_t n = arr.size();
    size_t total = (size_t)1 << n;

    for (size_t mask = 0; mask < total; ++mask)
    {
        vector<string> subset;
        for (size_t i = 0; i < n; ++i)
        {
            if (mask & ((size_t)1 << i))
                subset.push_back(arr[i]);
        }
        sort(subset.begin(), subset.end());
        unique.insert(subset);
    }

    vector<vector<string>> result(unique.begin(), unique.end());
    stable_sort(result.begin(), result.end(),
                [](const vector<string>& x, const vector<string>& y) { return x.size() < y.size(); });
    return result;
}

void printSubset(const vector<string>& subset)
{
    cout << "{";
    for (size_t i = 0; i < subset.size(); ++i)
    {
        if (i > 0)
            cout << ", ";
        cout << subset[i];
    }
    cout << "}";
}
