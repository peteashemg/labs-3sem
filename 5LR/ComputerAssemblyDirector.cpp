#include "ComputerAssemblyDirector.h"
#include "IncompatibleComponentsError.h"
using namespace std;

Computer ComputerAssemblyDirector::assemble(IPCBuilder& builder) const {
    try {
        builder.setProcessor();
        checkCompatibility(builder.getCurrentState());
        builder.setMotherboard();
        checkCompatibility(builder.getCurrentState());
        builder.setRAM();
        checkCompatibility(builder.getCurrentState());
        builder.setGPU();
        checkCompatibility(builder.getCurrentState());
        builder.setPowerSupply();
        checkCompatibility(builder.getCurrentState());
        builder.setStorage();
        checkCompatibility(builder.getCurrentState());
        checkCompleteness(builder.getCurrentState());
    } catch (const IncompatibleComponentsError&) {
        builder.getResult();  // сброс недособранного компьютера
        throw;
    }
    return builder.getResult();
}

void ComputerAssemblyDirector::checkCompatibility(const Computer& computer) const {
    if (computer.hasProcessor() && computer.hasMotherboard() &&
        computer.getProcessor().socket != computer.getMotherboard().socket)
        throw IncompatibleComponentsError("сокет процессора (" + computer.getProcessor().socket +
                                          ") не совпадает с сокетом платы (" +
                                          computer.getMotherboard().socket + ")");
    if (computer.hasRam() && computer.hasMotherboard()) {
        const Ram& ram = computer.getRam();
        const Motherboard& board = computer.getMotherboard();
        if (ram.type != board.ramType)
            throw IncompatibleComponentsError("память " + ram.type + " не поддерживается платой (" +
                                              board.ramType + ")");
        if (ram.capacityGb > board.maxRamGb)
            throw IncompatibleComponentsError("объем ОЗУ " + to_string(ram.capacityGb) +
                                              " ГБ превышает максимум платы (" +
                                              to_string(board.maxRamGb) + " ГБ)");
        if (ram.isEcc && !board.supportsEcc)
            throw IncompatibleComponentsError("плата не поддерживает ECC-память");
    }
    if (computer.hasStorage() && computer.hasMotherboard() &&
        computer.getStorage().driveCount > computer.getMotherboard().storageSlots)
        throw IncompatibleComponentsError("накопителей (" + to_string(computer.getStorage().driveCount) +
                                          ") больше, чем разъемов на плате (" +
                                          to_string(computer.getMotherboard().storageSlots) + ")");
    if (computer.hasPowerSupply() && computer.getTotalPowerDraw() > computer.getPowerSupply().watts)
        throw IncompatibleComponentsError("энергопотребление CPU+GPU (" +
                                          to_string(computer.getTotalPowerDraw()) +
                                          " Вт) превышает мощность БП (" +
                                          to_string(computer.getPowerSupply().watts) + " Вт)");
}

void ComputerAssemblyDirector::checkCompleteness(const Computer& computer) const {
    if (!computer.hasProcessor() || !computer.hasMotherboard() || !computer.hasRam() ||
        !computer.hasPowerSupply() || !computer.hasStorage())
        throw IncompatibleComponentsError("не установлены все обязательные компоненты");
    if (!computer.getProcessor().hasIntegratedGraphics && !computer.hasDiscreteGpu())
        throw IncompatibleComponentsError("нет видеовыхода: у процессора нет видеоядра, нужна видеокарта");
}
