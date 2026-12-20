// Задание 1: сравнение примитивов синхронизации.
// Использование: ./part1 [потоки] [символов_на_поток] [замеров]
#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>

#include "../common/utils.hpp"
#include "workload.hpp"

using namespace std;

int main(int argc, char** argv) {
    enableUtf8Console();
    const int T = argc > 1 ? atoi(argv[1]) : 4;
    const int K = argc > 2 ? atoi(argv[2]) : 3000000;
    const int R = argc > 3 ? atoi(argv[3]) : 3;

    auto chars = makeRandomChars(T, K, 19);

    printf("Потоков T = %d, символов на поток K = %d, всего записей = %d\n", T, K, T * K);
    printf("Измерение: 1 прогрев + %d замеров, steady_clock (аналог StopWatch)\n\n", R);
    printf("%-30s %10s %10s %10s %10s %14s\n", "Примитив", "Среднее,мс", "Ст.откл.",
           "Мин, мс", "Макс, мс", "Заполнено");

    const Mode modes[] = {Mode::Race, Mode::Mutex, Mode::Semaphore, Mode::Barrier,
                          Mode::SpinLock, Mode::SpinWait, Mode::Monitor};
    string raceSample, mutexSample;
    for (Mode m : modes) {
        runOnce(m, T, K, chars);  // прогрев
        vector<double> times;
        RunResult last{};
        for (int r = 0; r < R; ++r) {
            last = runOnce(m, T, K, chars);
            times.push_back(last.ms);
        }
        if (m == Mode::Race) raceSample = last.sample;
        if (m == Mode::Mutex) mutexSample = last.sample;
        Stats s = computeStats(times);
        printf("%-30s %10.3f %10.3f %10.3f %10.3f %7zu/%-7d\n", modeName(m), s.mean, s.sd,
               s.min, s.max, last.filled, T * K);
    }

    printf("\nФрагмент буфера без синхронизации (. = пустая ячейка, потеря записи):\n%s\n",
           raceSample.c_str());
    printf("\nФрагмент буфера с Mutex (записи не теряются):\n%s\n", mutexSample.c_str());
    return 0;
}
