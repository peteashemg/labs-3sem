#pragma once
#include "IPCBuilder.h"

class ServerHomeBuilder : public IPCBuilder {
public:
    void setProcessor() override;
    void setMotherboard() override;
    void setRAM() override;
    void setGPU() override;
    void setPowerSupply() override;
    void setStorage() override;
    Computer getResult() override;
    const Computer& getCurrentState() const override;
private:
    Computer computer_;
};
