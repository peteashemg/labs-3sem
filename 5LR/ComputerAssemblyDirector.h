#pragma once
#include <string>
#include "Computer.h"
#include "IPCBuilder.h"

class ComputerAssemblyDirector {
public:
    // Выполняет шаги сборки, после каждого шага проверяет совместимость.
    // При ошибке бросает IncompatibleComponentsError, строитель сбрасывается.
    Computer assemble(IPCBuilder& builder) const;

private:
    void checkCompatibility(const Computer& computer) const;
    void checkCompleteness(const Computer& computer) const;
};
