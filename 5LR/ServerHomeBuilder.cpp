#include "ServerHomeBuilder.h"
using namespace std;

void ServerHomeBuilder::setProcessor() {
    computer_.setProcessor({"AMD Ryzen 7 PRO 5750GE", "AM4", 8, 35, true, 55.0, 330.0});
}
void ServerHomeBuilder::setMotherboard() {
    computer_.setMotherboard({"ASRock Rack X570D4U", "AM4", "DDR4", 128, true, 6, 320.0});
}
void ServerHomeBuilder::setRAM() {
    computer_.setRam({"Kingston Server Premier", "DDR4", 64, true, 260.0});
}
void ServerHomeBuilder::setGPU() {
    // дискретная видеокарта не нужна
}
void ServerHomeBuilder::setPowerSupply() {
    computer_.setPowerSupply({"Corsair RM550x", 550, 110.0});
}
void ServerHomeBuilder::setStorage() {
    computer_.setStorage({"WD Red Plus RAID 5", "HDD", 4000, 4, true, 440.0});
}
const Computer& ServerHomeBuilder::getCurrentState() const {
    return computer_;
}

Computer ServerHomeBuilder::getResult() {
    Computer result = computer_;
    computer_ = Computer();
    return result;
}
