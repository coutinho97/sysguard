// sensors/MemorySensor.hpp
#pragma once
#include "../core/HardwareData.hpp"
#include "../core/MetricsCollector.hpp"

class SystemMonitor 
{
public:
    SystemMonitor();
    
    void StartMonitoring();                    // loop principal
    const HardwareData& getchar() const;

private:
    MetricsCollector collector;
    HardwareData latestData;
    std::chrono::milliseconds interval{1000};
};