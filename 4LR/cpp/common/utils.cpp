#include "utils.hpp"

#include <algorithm>
#include <cmath>
#ifdef _WIN32
#include <windows.h>
#endif

Stats computeStats(const vector<double>& values) {
    Stats s{0.0, 0.0, values.front(), values.front()};
    for (double x : values) {
        s.mean += x;
        s.min = min(s.min, x);
        s.max = max(s.max, x);
    }
    s.mean /= values.size();
    for (double x : values) s.sd += (x - s.mean) * (x - s.mean);
    s.sd = sqrt(s.sd / values.size());
    return s;
}

void enableUtf8Console() {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
#endif
}
