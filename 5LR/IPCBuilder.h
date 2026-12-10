#pragma once
#include "Computer.h"

class IPCBuilder {
public:
    virtual ~IPCBuilder() = default;
    virtual void setProcessor() = 0;
    virtual void setMotherboard() = 0;
    virtual void setRAM() = 0;
    virtual void setGPU() = 0;
    virtual void setPowerSupply() = 0;
    virtual void setStorage() = 0;
    virtual const Computer& getCurrentState() const = 0;  // промежуточное состояние для проверок
    virtual Computer getResult() = 0;                     // выдает сборку и сбрасывает строитель
};
