#include "employee.hpp"

#include <random>
#include <thread>
#include <utility>

using namespace std;

vector<Employee> generateEmployees(size_t n, unsigned seed) {
    static const char* surnames[] = {"Иванов", "Петров", "Сидоров", "Смирнов", "Кузнецов",
                                     "Попов", "Васильев", "Новиков", "Морозов", "Волков"};
    static const char* names[] = {"Петр", "Иван", "Алексей", "Сергей",
                                  "Ольга", "Анна", "Мария", "Дмитрий"};
    static const char* positions[] = {"инженер", "аналитик", "менеджер", "разработчик", "бухгалтер"};
    mt19937 rng(seed);
    uniform_int_distribution<int> sur(0, 9), nam(0, 7), pos(0, 4), dep(0, kDepartments - 1);
    uniform_int_distribution<long long> sal(30000, 250000);

    vector<Employee> staff;
    staff.reserve(n);
    for (size_t i = 0; i < n; ++i) {
        staff.push_back({string(surnames[sur(rng)]) + " " + names[nam(rng)] + " #" + to_string(i),
                         positions[pos(rng)], dep(rng), sal(rng)});
    }
    return staff;
}

// Зарплата выше средней <=> salary * count > sum (без дробей и погрешности).
vector<size_t> findAboveAverageSequential(const vector<Employee>& staff) {
    vector<long long> sum(kDepartments, 0), cnt(kDepartments, 0);
    for (const auto& x : staff) {
        sum[x.department] += x.salary;
        cnt[x.department] += 1;
    }
    vector<size_t> res;
    for (size_t i = 0; i < staff.size(); ++i) {
        const auto& x = staff[i];
        if (x.salary * cnt[x.department] > sum[x.department]) res.push_back(i);
    }
    return res;
}

vector<size_t> findAboveAverageParallel(const vector<Employee>& staff, int threads) {
    const size_t n = staff.size();
    auto lo = [&](int t) { return n * t / threads; };
    auto hi = [&](int t) { return n * (t + 1) / threads; };

    // Фаза 1: локальные суммы и количества по отделам в каждом потоке (без общих счётчиков).
    vector<vector<long long>> lsum(threads, vector<long long>(kDepartments, 0));
    vector<vector<long long>> lcnt(threads, vector<long long>(kDepartments, 0));
    {
        vector<thread> pool;
        for (int t = 0; t < threads; ++t) {
            pool.emplace_back([&, t] {
                for (size_t i = lo(t); i < hi(t); ++i) {
                    lsum[t][staff[i].department] += staff[i].salary;
                    lcnt[t][staff[i].department] += 1;
                }
            });
        }
        for (auto& th : pool) th.join();
    }

    // Объединение локальных результатов.
    vector<long long> sum(kDepartments, 0), cnt(kDepartments, 0);
    for (int t = 0; t < threads; ++t)
        for (int d = 0; d < kDepartments; ++d) {
            sum[d] += lsum[t][d];
            cnt[d] += lcnt[t][d];
        }

    // Фаза 2: фильтрация диапазонов параллельно, каждый поток пишет в свой вектор.
    vector<vector<size_t>> part(threads);
    {
        vector<thread> pool;
        for (int t = 0; t < threads; ++t) {
            pool.emplace_back([&, t] {
                for (size_t i = lo(t); i < hi(t); ++i) {
                    const auto& x = staff[i];
                    if (x.salary * cnt[x.department] > sum[x.department]) part[t].push_back(i);
                }
            });
        }
        for (auto& th : pool) th.join();
    }

    vector<size_t> res;
    for (const auto& p : part) res.insert(res.end(), p.begin(), p.end());  // порядок сохраняется
    return res;
}
