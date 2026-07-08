// sensors/MemorySensor.h
#pragma once
#include "../core/HardwareData.hpp"

struct MemoryData {
    double total_gB = 0.0;
    double used_gB = 0.0;
    double available_gB = 0.0;
};

class MemorySensor 
{
public:
    static void Read(MemoryData& data);
};