#include "banker.hpp"

#include <cstdio>

using namespace std;

string toString(RequestResult r) {
    switch (r) {
        case RequestResult::Granted:           return "ВЫДАНО (состояние безопасно)";
        case RequestResult::ExceedsNeed:       return "ОТКАЗ: запрос превышает потребность процесса";
        case RequestResult::WaitsForResources: return "ОЖИДАНИЕ: ресурсов сейчас недостаточно";
        case RequestResult::Unsafe:            return "ОТКАЗ: выдача привела бы к небезопасному состоянию";
    }
    return "";
}

Banker::Banker(Vec available, Mat max, Mat allocation)
    : available_(move(available)), max_(move(max)), alloc_(move(allocation)) {
    n_ = static_cast<int>(max_.size());
    m_ = static_cast<int>(available_.size());
    need_.assign(n_, Vec(m_, 0));
    for (int i = 0; i < n_; ++i)
        for (int j = 0; j < m_; ++j) need_[i][j] = max_[i][j] - alloc_[i][j];
}

bool Banker::isSafe(Vec* order) const {
    Vec work = available_;
    vector<bool> finish(n_, false);
    Vec seq;
    bool progress = true;
    while (progress && static_cast<int>(seq.size()) < n_) {
        progress = false;
        for (int i = 0; i < n_; ++i) {
            if (finish[i]) continue;
            bool canRun = true;
            for (int j = 0; j < m_; ++j)
                if (need_[i][j] > work[j]) {
                    canRun = false;
                    break;
                }
            if (canRun) {
                for (int j = 0; j < m_; ++j) work[j] += alloc_[i][j];
                finish[i] = true;
                seq.push_back(i);
                progress = true;
            }
        }
    }
    if (order) *order = seq;
    return static_cast<int>(seq.size()) == n_;
}

RequestResult Banker::request(int p, const Vec& req) {
    for (int j = 0; j < m_; ++j)
        if (req[j] > need_[p][j]) return RequestResult::ExceedsNeed;
    for (int j = 0; j < m_; ++j)
        if (req[j] > available_[j]) return RequestResult::WaitsForResources;

    for (int j = 0; j < m_; ++j) {
        available_[j] -= req[j];
        alloc_[p][j] += req[j];
        need_[p][j] -= req[j];
    }
    if (isSafe()) return RequestResult::Granted;

    for (int j = 0; j < m_; ++j) {  // откат
        available_[j] += req[j];
        alloc_[p][j] -= req[j];
        need_[p][j] += req[j];
    }
    return RequestResult::Unsafe;
}

string Banker::formatVec(const Vec& v) {
    string s = "(";
    for (size_t j = 0; j < v.size(); ++j) {
        if (j) s += ",";
        s += to_string(v[j]);
    }
    return s + ")";
}

string Banker::formatSeq(const Vec& seq) {
    string s;
    for (size_t k = 0; k < seq.size(); ++k) {
        if (k) s += " -> ";
        s += "P" + to_string(seq[k]);
    }
    return s;
}

void Banker::print(const string& title) const {
    printf("%s\n", title.c_str());
    printf("  Процесс   Выделено     Максимум     Потребность\n");
    for (int i = 0; i < n_; ++i)
        printf("  P%-7d%-12s %-12s %s\n", i, formatVec(alloc_[i]).c_str(),
               formatVec(max_[i]).c_str(), formatVec(need_[i]).c_str());
    printf("  Свободно: %s\n", formatVec(available_).c_str());
}

Banker makeInitialBanker() {
    return Banker({3, 3, 2},
                  {{7, 5, 3}, {3, 2, 2}, {9, 0, 2}, {2, 2, 2}, {4, 3, 3}},
                  {{0, 1, 0}, {2, 0, 0}, {3, 0, 2}, {2, 1, 1}, {0, 0, 2}});
}
