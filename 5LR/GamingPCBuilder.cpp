#include "GamingPCBuilder.h"
using namespace std;

void GamingPCBuilder::setProcessor() {
    computer_.setProcessor({"AMD Ryzen 9 7950X", "AM5", 16, 170, true, 95.0, 550.0});
}
void GamingPCBuilder::setMotherboard() {
    computer_.setMotherboard({"MSI MAG X670E", "AM5", "DDR5", 128, false, 4, 280.0});
}
void GamingPCBuilder::setRAM() {
    computer_.setRam({"Corsair Vengeance", "DDR5", 32, false, 140.0});
}
void GamingPCBuilder::setGPU() {
    computer_.setGpu({"NVIDIA RTX 4080", 320, 90.0, 1100.0});
}
void GamingPCBuilder::setPowerSupply() {
    computer_.setPowerSupply({"Seasonic Focus GX", 850, 150.0});
}
void GamingPCBuilder::setStorage() {
    computer_.setStorage({"Samsung 990 PRO", "NVMe SSD", 2000, 1, false, 180.0});
}
const Computer& GamingPCBuilder::getCurrentState() const {
    return computer_;
}

Computer GamingPCBuilder::getResult() {
    Computer result = computer_;
    computer_ = Computer();
    return result;
}
