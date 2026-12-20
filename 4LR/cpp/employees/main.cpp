// Задание 2: сравнение последовательной и многопоточной обработки.
#include <algorithm>
#include <chrono>
#include <cstdio>
#include <fstream>
#include <thread>

#include "../common/utils.hpp"
#include "employee.hpp"

using namespace std;

int main() {
    enableUtf8Console();
    const size_t N = 2000000;
    const int T = max(2u, thread::hardware_concurrency());

    auto staff = generateEmployees(N, 19);

    auto t0 = chrono::steady_clock::now();
    auto seq = findAboveAverageSequential(staff);
    auto t1 = chrono::steady_clock::now();
    auto par = findAboveAverageParallel(staff, T);
    auto t2 = chrono::steady_clock::now();

    const double seqMs = chrono::duration<double, milli>(t1 - t0).count();
    const double parMs = chrono::duration<double, milli>(t2 - t1).count();

    printf("Записей о сотрудниках: %zu, отделов: %d\n", N, kDepartments);
    printf("Потоков (многопоточный режим): %d\n\n", T);
    printf("Время без многопоточности:   %10.3f мс\n", seqMs);
    printf("Время с многопоточностью:    %10.3f мс\n", parMs);
    printf("Ускорение:                   %10.2f раза\n\n", seqMs / parMs);
    printf("Найдено сотрудников (последовательно): %zu\n", seq.size());
    printf("Найдено сотрудников (параллельно):     %zu\n", par.size());
    printf("Результаты совпадают: %s\n\n", seq == par ? "да" : "нет");

    ofstream out("result_variant19.txt");
    out << "Сотрудники, зарплата которых выше средней по отделу\n";
    for (size_t i : par) {
        const auto& x = staff[i];
        out << x.fullName << "; " << x.position << "; Отдел " << x.department
            << "; зарплата " << x.salary << "\n";
    }
    printf("Полный список записан в файл result_variant19.txt\n\nПервые 10 записей:\n");
    for (size_t k = 0; k < min<size_t>(10, par.size()); ++k) {
        const auto& x = staff[par[k]];
        printf("%-30s %-12s Отдел %2d  зарплата %7lld\n", x.fullName.c_str(), x.position.c_str(),
               x.department, x.salary);
    }
    return 0;
}
