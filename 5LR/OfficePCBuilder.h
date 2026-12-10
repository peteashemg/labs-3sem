#pragma once
#include "IPCBuilder.h"

class OfficePCBuilder : public IPCBuilder {
public:
    void setProcessor() override;
    void setMotherboard() override;
    void setRAM() override;
    void setGPU() override;
    void setPowerSupply() override;
    void setStorage() override;
    Computer getResult() override;
    const Computer& getCurrentState() const override;

    // ручная замена комплектующих (применяется при следующей сборке после стандартных шагов)
    void installCustomGpu(const Gpu& gpu);
    void installCustomPowerSupply(const PowerSupply& powerSupply);
    void installCustomRam(const Ram& ram);
private:
    Computer computer_;
    bool hasCustomGpu_ = false;
    bool hasCustomPowerSupply_ = false;
    bool hasCustomRam_ = false;
    Gpu customGpu_;
    PowerSupply customPowerSupply_;
    Ram customRam_;
};
