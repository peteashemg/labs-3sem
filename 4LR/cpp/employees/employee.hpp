// Задание 2, вариант 19: сотрудники, зарплата которых выше средней по отделу.
#pragma once

#include <cstddef>
#include <string>
#include <vector>

using namespace std;

constexpr int kDepartments = 50;

struct Employee {
    string fullName;
    string position;
    int department;    // номер отдела, 0..kDepartments-1
    long long salary;  // зарплата, руб.
};

// Тестовые данные: n сотрудников, генератор с зерном seed.
vector<Employee> generateEmployees(size_t n, unsigned seed);

// Последовательная обработка: возвращает индексы подходящих сотрудников.
vector<size_t> findAboveAverageSequential(const vector<Employee>& staff);

// Многопоточная обработка с T потоками. Порядок результата совпадает с последовательным.
vector<size_t> findAboveAverageParallel(const vector<Employee>& staff, int threads);
