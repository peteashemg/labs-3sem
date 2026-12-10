#pragma once

#include <string>

struct Processor {

    std::string name;

    std::string socket;

    int cores = 0;

    int powerWatts = 0;

    bool hasIntegratedGraphics = false;

    double performanceScore = 0.0;

    double price = 0.0;

};

struct Motherboard {

    std::string name;

    std::string socket;

    std::string ramType;

    int maxRamGb = 0;

    bool supportsEcc = false;

    int storageSlots = 0;

    double price = 0.0;

};

struct Ram {

    std::string name;

    std::string type;

    int capacityGb = 0;

    bool isEcc = false;

    double price = 0.0;

};

struct Gpu {

    std::string name;

    int powerWatts = 0;

    double performanceScore = 0.0;

    double price = 0.0;

};

struct PowerSupply {

    std::string name;

    int watts = 0;

    double price = 0.0;

};

struct Storage {

    std::string name;

    std::string type;

    int capacityGb = 0;

    int driveCount = 1;

    bool isRaid = false;

    double price = 0.0;

};
