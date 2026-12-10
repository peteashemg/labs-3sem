// Эмпирический анализ открытой адресации: среднее число проб.
// Таблица 1009 ячеек, хеш — метод свёртки, 2000 запросов на уровень заполнения.
#include "HashTable_Convolution.h"
#include <cstdio>
#include <random>
#include <string>
#include <vector>

static const size_t M = 1009;

static size_t h1(const std::string& k) { return convolutionHash(k, M); }
static size_t h2(const std::string& k) { return 1 + convolutionHash(k, M - 1); }

// вставка: возвращает true, если ячейка занята (для формирования таблицы)
static void insertKey(std::vector<int>& t, std::vector<std::string>& keys, const std::string& k, bool dbl)
{
    for (size_t i = 0; i < M; ++i)
    {
        size_t idx = dbl ? (h1(k) + i * h2(k)) % M : (h1(k) + i) % M;
        if (t[idx] == -1) { t[idx] = (int)keys.size(); keys.push_back(k); return; }
    }
}

// число проб до нахождения ключа (успешный) или до пустой ячейки (неуспешный)
static size_t probesFind(const std::vector<int>& t, const std::string& k, bool dbl, bool& found)
{
    for (size_t i = 0; i < M; ++i)
    {
        size_t idx = dbl ? (h1(k) + i * h2(k)) % M : (h1(k) + i) % M;
        if (t[idx] == -1) { found = false; return i + 1; }
        found = true; // ключ сравнивается по индексу в массиве keys
        return i + 1;
    }
    found = false;
    return M;
}

int main()
{
    std::mt19937 gen(12345);
    // ключи — 9-значные числа (как в примере метода свёртки)
    auto randKey = [&](void) {
        std::string k(9, '0');
        for (auto& c : k) c = (char)('0' + gen() % 10);
        k[0] = (char)('1' + gen() % 9);
        return k;
    };
    std::printf("заполнение  lin_успешный  lin_неуспешный  dbl_успешный  dbl_неуспешный\n");
    for (int pct = 10; pct <= 90; pct += 10)
    {
        size_t n = M * pct / 100;
        double out[2][2] = {{0, 0}, {0, 0}};
        for (int mode = 0; mode < 2; ++mode)
        {
            bool dbl = (mode == 1);
            std::vector<int> t(M, -1);
            std::vector<std::string> keys;
            for (size_t i = 0; i < n; ++i) insertKey(t, keys, randKey(), dbl);
            double sSucc = 0, sFail = 0;
            for (int q = 0; q < 2000; ++q)
            {
                // успешный: случайный из вставленных, сколько проб до его ячейки
                const std::string& k = keys[gen() % keys.size()];
                size_t steps = 0;
                for (size_t i = 0; i < M; ++i)
                {
                    size_t idx = dbl ? (h1(k) + i * h2(k)) % M : (h1(k) + i) % M;
                    ++steps;
                    if (t[idx] == -1) break;
                    if (keys[t[idx]] == k) break;
                }
                sSucc += steps;
                // неуспешный: новый ключ
                std::string nk = randKey();
                steps = 0;
                for (size_t i = 0; i < M; ++i)
                {
                    size_t idx = dbl ? (h1(nk) + i * h2(nk)) % M : (h1(nk) + i) % M;
                    ++steps;
                    if (t[idx] == -1) break;
                }
                sFail += steps;
            }
            out[mode][0] = sSucc / 2000.0;
            out[mode][1] = sFail / 2000.0;
        }
        std::printf("%5d%%        %8.2f        %8.2f        %8.2f        %8.2f\n",
                    pct, out[0][0], out[0][1], out[1][0], out[1][1]);
    }
    return 0;
}
