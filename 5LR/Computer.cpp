#include "Computer.h"

#include <algorithm>

#include <iomanip>

#include <iostream>

using namespace std;

const Processor& Computer::getProcessor() const { return processor_; }

const Motherboard& Computer::getMotherboard() const { return motherboard_; }

const Ram& Computer::getRam() const { return ram_; }

const Gpu& Computer::getGpu() const { return gpu_; }

const PowerSupply& Computer::getPowerSupply() const { return powerSupply_; }

const Storage& Computer::getStorage() const { return storage_; }

bool Computer::hasProcessor() const { return hasProcessor_; }

bool Computer::hasMotherboard() const { return hasMotherboard_; }

bool Computer::hasRam() const { return hasRam_; }

bool Computer::hasDiscreteGpu() const { return hasGpu_; }

bool Computer::hasPowerSupply() const { return hasPowerSupply_; }

bool Computer::hasStorage() const { return hasStorage_; }

void Computer::setProcessor(const Processor& value) { processor_ = value; hasProcessor_ = true; }

void Computer::setMotherboard(const Motherboard& value) { motherboard_ = value; hasMotherboard_ = true; }

void Computer::setRam(const Ram& value) { ram_ = value; hasRam_ = true; }

void Computer::setGpu(const Gpu& value) { gpu_ = value; hasGpu_ = true; }

void Computer::setPowerSupply(const PowerSupply& value) { powerSupply_ = value; hasPowerSupply_ = true; }

void Computer::setStorage(const Storage& value) { storage_ = value; hasStorage_ = true; }

int Computer::getTotalPowerDraw() const {

    int total = hasProcessor_ ? processor_.powerWatts : 0;

    if (hasGpu_) total += gpu_.powerWatts;

    return total;

}

double Computer::getTotalPrice() const {

    double total = 0.0;

    if (hasProcessor_) total += processor_.price;

    if (hasMotherboard_) total += motherboard_.price;

    if (hasRam_) total += ram_.price;

    if (hasGpu_) total += gpu_.price;

    if (hasPowerSupply_) total += powerSupply_.price;

    if (hasStorage_) total += storage_.price;

    return total;

}

double Computer::getPerformanceCoefficient() const {

    const double cpuPart = hasProcessor_ ? processor_.performanceScore : 0.0;

    const double gpuPart = hasGpu_ ? gpu_.performanceScore : 0.0;

    const double ramPart = hasRam_ ? min(ram_.capacityGb, 64) * 0.5 : 0.0;

    const double storagePart = hasStorage_ && storage_.type == "NVMe SSD" ? 5.0

                             : hasStorage_ && storage_.type == "SSD" ? 3.0 : 1.0;

    return cpuPart * 0.4 + gpuPart * 0.4 + ramPart * 0.15 + storagePart * 0.05;

}

void Computer::printSpecification() const {

    cout << fixed << setprecision(2);

    cout << "Процессор:      " << processor_.name << " (" << processor_.cores << " ядер, "

              << processor_.powerWatts << " Вт) - " << processor_.price << "\n";

    cout << "Мат. плата:     " << motherboard_.name << " [" << motherboard_.socket << ", "

              << motherboard_.ramType << "] - " << motherboard_.price << "\n";

    cout << "ОЗУ:            " << ram_.name << " " << ram_.capacityGb << " ГБ "

              << ram_.type << (ram_.isEcc ? " ECC" : "") << " - " << ram_.price << "\n";

    if (hasGpu_)

        cout << "Видеокарта:     " << gpu_.name << " (" << gpu_.powerWatts << " Вт) - " << gpu_.price << "\n";

    else

        cout << "Видеокарта:     встроенное видеоядро\n";

    cout << "Блок питания:   " << powerSupply_.name << " " << powerSupply_.watts << " Вт - "

              << powerSupply_.price << "\n";

    cout << "Накопитель:     " << storage_.name << " " << storage_.type << " "

              << storage_.capacityGb << " ГБ x" << storage_.driveCount

              << (storage_.isRaid ? " (RAID)" : "") << " - " << storage_.price << "\n";

    cout << "Потребление CPU+GPU: " << getTotalPowerDraw() << " Вт\n";

    cout << "Коэффициент производительности: " << getPerformanceCoefficient() << "\n";

    cout << "ИТОГО: " << getTotalPrice() << "\n";

}
