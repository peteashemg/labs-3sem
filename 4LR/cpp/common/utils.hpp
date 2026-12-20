// Общие утилиты: статистика замеров и настройка консоли.
#pragma once

#include <string>
#include <vector>

using namespace std;

struct Stats {
    double mean;
    double sd;
    double min;
    double max;
};

// Среднее, стандартное отклонение, минимум и максимум.
Stats computeStats(const vector<double>& values);

// Включает UTF-8 в консоли Windows (на macOS не нужно).
void enableUtf8Console();
