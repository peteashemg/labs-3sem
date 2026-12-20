// Задание 3: алгоритм банкира на классическом примере.
#include <cstdio>
#include <vector>

#include "../common/utils.hpp"
#include "banker.hpp"

using namespace std;

int main() {
    enableUtf8Console();
    Banker b = makeInitialBanker();
    b.print("Исходное состояние:");

    Vec order;
    if (b.isSafe(&order)) {
        printf("\nСистема в безопасном состоянии. Безопасная последовательность: %s\n",
               Banker::formatSeq(order).c_str());
    } else {
        printf("\nСистема в небезопасном состоянии (тупик возможен).\n");
    }

    struct Request {
        int p;
        Vec v;
    };
    const vector<Request> requests = {{1, {1, 0, 2}}, {4, {3, 3, 0}}, {0, {0, 2, 0}}};
    for (const auto& r : requests) {
        printf("\nЗапрос процесса P%d на ресурсы %s:\n", r.p, Banker::formatVec(r.v).c_str());
        printf("  %s\n", toString(b.request(r.p, r.v)).c_str());
        Vec seq;
        if (b.isSafe(&seq)) printf("  Безопасная последовательность: %s\n", Banker::formatSeq(seq).c_str());
    }
    printf("\n");
    b.print("Состояние после обработки запросов:");
    return 0;
}
