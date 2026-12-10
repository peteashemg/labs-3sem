#pragma once

#include "Components.h"

class Computer {

public:

    void setProcessor(const Processor& value);

    void setMotherboard(const Motherboard& value);

    void setRam(const Ram& value);

    void setGpu(const Gpu& value);

    void setPowerSupply(const PowerSupply& value);

    void setStorage(const Storage& value);

    const Processor& getProcessor() const;

    const Motherboard& getMotherboard() const;

    const Ram& getRam() const;

    const Gpu& getGpu() const;

    const PowerSupply& getPowerSupply() const;

    const Storage& getStorage() const;

    bool hasProcessor() const;

    bool hasMotherboard() const;

    bool hasRam() const;

    bool hasDiscreteGpu() const;

    bool hasPowerSupply() const;

    bool hasStorage() const;

    int getTotalPowerDraw() const;

    double getTotalPrice() const;

    double getPerformanceCoefficient() const;

    void printSpecification() const;

private:

    Processor processor_;

    Motherboard motherboard_;

    Ram ram_;

    Gpu gpu_;

    PowerSupply powerSupply_;

    Storage storage_;

    bool hasProcessor_ = false;

    bool hasMotherboard_ = false;

    bool hasRam_ = false;

    bool hasGpu_ = false;

    bool hasPowerSupply_ = false;

    bool hasStorage_ = false;

};
