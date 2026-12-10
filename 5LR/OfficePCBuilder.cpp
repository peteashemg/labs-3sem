#include "OfficePCBuilder.h"
using namespace std;

void OfficePCBuilder::setProcessor() {
    computer_.setProcessor({"Intel Core i3-12100", "LGA1700", 4, 60, true, 35.0, 120.0});
}
void OfficePCBuilder::setMotherboard() {
    computer_.setMotherboard({"ASUS Prime H610M", "LGA1700", "DDR4", 64, false, 2, 90.0});
}
void OfficePCBuilder::setRAM() {
    if (hasCustomRam_)
        computer_.setRam(customRam_);
    else
        computer_.setRam({"Kingston ValueRAM", "DDR4", 8, false, 25.0});
}
void OfficePCBuilder::setGPU() {
    if (hasCustomGpu_) computer_.setGpu(customGpu_);  // иначе - встроенное видеоядро
}
void OfficePCBuilder::setPowerSupply() {
    if (hasCustomPowerSupply_)
        computer_.setPowerSupply(customPowerSupply_);
    else
        computer_.setPowerSupply({"be quiet! System Power (тихий)", 400, 55.0});
}
void OfficePCBuilder::setStorage() {
    computer_.setStorage({"Samsung 870 EVO", "SSD", 512, 1, false, 60.0});
}
void OfficePCBuilder::installCustomGpu(const Gpu& gpu) { customGpu_ = gpu; hasCustomGpu_ = true; }
void OfficePCBuilder::installCustomPowerSupply(const PowerSupply& powerSupply) {
    customPowerSupply_ = powerSupply;
    hasCustomPowerSupply_ = true;
}
void OfficePCBuilder::installCustomRam(const Ram& ram) { customRam_ = ram; hasCustomRam_ = true; }

const Computer& OfficePCBuilder::getCurrentState() const {
    return computer_;
}

Computer OfficePCBuilder::getResult() {
    Computer result = computer_;
    computer_ = Computer();
    hasCustomGpu_ = hasCustomPowerSupply_ = hasCustomRam_ = false;
    return result;
}
