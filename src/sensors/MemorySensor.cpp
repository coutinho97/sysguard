// sensors/MemorySensor.cpp
#include "MemorySensor.hpp"
#include <fstream>
#include <string>

void MemorySensor::Read(MemoryData& mem) 
{
    std::ifstream file("/proc/meminfo");
    std::string line;

    long total_kb = 0;
    long available_kb = 0;

    while (std::getline(file, line)) 
    {
        if (line.find("MemTotal:") == 0) 
        {
            sscanf(line.c_str(), "MemTotal: %ld kB", &total_kb);
        } 
        else if (line.find("MemAvailable:") == 0) 
        {
            sscanf(line.c_str(), "MemAvailable: %ld kB", &available_kb);
        }
    }

    if (total_kb > 0) 
    {
        mem.total_gB = total_kb / (1024.0 * 1024.0);
        mem.available_gB = available_kb / (1024.0 * 1024.0);
        mem.used_gB = mem.total_gB - mem.available_gB;
    }
}