#include <iostream>
#include <memory>
#include <string>
#include <utility>
#include <vector>
#include "ComputerAssemblyDirector.h"
#include "GamingPCBuilder.h"
#include "IncompatibleComponentsError.h"
#include "OfficePCBuilder.h"
#include "ServerHomeBuilder.h"
#ifdef _WIN32
#include <windows.h>
#endif
using namespace std;

static void tryAssemble(const string& title, ComputerAssemblyDirector& director, IPCBuilder& builder) {
    cout << "\n=== " << title << " ===\n";
    try {
        director.assemble(builder).printSpecification();
    } catch (const IncompatibleComponentsError& error) {
        cout << "Сборка прервана: " << error.what() << "\n";
    }
}

static void printMenu() {
    cout << "\n=== Сборка компьютера ===\n"
         << "1 - Офисный ПК\n"
         << "2 - Геймерская станция\n"
         << "3 - Домашний медиасервер\n"
         << "4 - Офисный ПК + RTX 4090 без замены БП (ошибка)\n"
         << "5 - Офисный ПК + RTX 4090 с БП на 850 Вт\n"
         << "6 - Офисный ПК + ECC-память на плате без ECC (ошибка)\n"
         << "7 - Показать все конфигурации\n"
         << "0 - Выход\n"
         << "Выберите пункт: ";
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    ComputerAssemblyDirector director;
    OfficePCBuilder officeBuilder;
    GamingPCBuilder gamingBuilder;
    ServerHomeBuilder serverBuilder;
    const Gpu powerfulGpu{"NVIDIA RTX 4090", 450, 100.0, 1800.0};

    int choice = -1;
    while (true) {
        printMenu();
        if (!(cin >> choice)) break;
        switch (choice) {
            case 1: tryAssemble("Офисный ПК", director, officeBuilder); break;
            case 2: tryAssemble("Геймерская станция", director, gamingBuilder); break;
            case 3: tryAssemble("Домашний медиасервер", director, serverBuilder); break;
            case 4:
                officeBuilder.installCustomGpu(powerfulGpu);
                tryAssemble("Офисный ПК + RTX 4090 без замены БП", director, officeBuilder);
                break;
            case 5:
                officeBuilder.installCustomGpu(powerfulGpu);
                officeBuilder.installCustomPowerSupply({"Seasonic Focus GX", 850, 150.0});
                tryAssemble("Офисный ПК + RTX 4090 с заменой БП на 850 Вт", director, officeBuilder);
                break;
            case 6:
                officeBuilder.installCustomRam({"Kingston Server Premier", "DDR4", 16, true, 90.0});
                tryAssemble("Офисный ПК + ECC-память на плате без поддержки ECC", director, officeBuilder);
                break;
            case 7:
                tryAssemble("Офисный ПК", director, officeBuilder);
                tryAssemble("Геймерская станция", director, gamingBuilder);
                tryAssemble("Домашний медиасервер", director, serverBuilder);
                break;
            case 0:
                return 0;
            default:
                cout << "Неверный пункт меню\n";
        }
    }
    return 0;
}
