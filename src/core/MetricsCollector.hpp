#pragma once
#include "../core/HardwareData.hpp"

class MetricsCollector {
public:
    HardwareData CollectAll();

private:
    void CollectCpu(HardwareData& data);
    void CollectGpu(HardwareData& data);
    void CollectMemory(HardwareData& data);
    void CollectStorage(HardwareData& data);

    // Cache de caminhos hwmon (muito importante!)
    std::optional<std::string> cpuTempPath;
    std::optional<std::string> ssdTempPath;
};