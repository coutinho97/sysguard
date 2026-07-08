// HardwareData.hpp
#pragma once
#include <chrono>
#include <optional>

struct HardwareData 
{
    std::chrono::system_clock::time_point timestamp;

    // CPU
    double cpuTempC = 0.0;
    double cpuUsagePercent = 0.0;

    // GPU
    double gpuTempC = 0.0;
    double gpuUsagePercent = 0.0;

    // Memory
    double ramTotalGB = 0.0;
    double ramUsedGB = 0.0;
    double ramAvailableGB = 0.0;

    // Storage
    double ssdTempC = 0.0;

    // Flags de erro
    bool cpuSensorOk = false;
    bool gpuSensorOk = false;
    bool ssdSensorOk = false;

    // Métodos úteis
    bool isValid() const;
    std::string toString() const;           // Para logs/console
    std::string toJson() const;             // Futuro
};