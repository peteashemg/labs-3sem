// Задание 3, вариант 1: алгоритм банкира (Дейкстра).
#pragma once

#include <string>
#include <vector>

using namespace std;

using Vec = vector<int>;
using Mat = vector<Vec>;

enum class RequestResult { Granted, ExceedsNeed, WaitsForResources, Unsafe };

string toString(RequestResult r);

class Banker {
public:
    Banker(Vec available, Mat max, Mat allocation);

    // Проверка безопасности; при успехе order получает безопасную последовательность.
    bool isSafe(Vec* order = nullptr) const;

    // Запрос процесса p. Пробная выдача с откатом, если состояние становится небезопасным.
    RequestResult request(int p, const Vec& req);

    void print(const string& title) const;

    static string formatVec(const Vec& v);
    static string formatSeq(const Vec& seq);

private:
    int n_;
    int m_;
    Vec available_;
    Mat max_;
    Mat alloc_;
    Mat need_;
};

// Классический пример: 5 процессов, 3 типа ресурсов.
Banker makeInitialBanker();
