#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <chrono>
#include <thread>
#include <optional>
#include <filesystem>

constexpr int UPDATE_INTERVAL_MS = 2000;  // 500 a 1000 ms

// CPU Temperature (°C) - Ryzen 4000 (k10temp)
std::optional<double> getCpuTemp() 
{
    // Procura comum em Ryzen
    for (int i = 0; i < 10; ++i) 
    {
        std::string path = "/sys/class/hwmon/hwmon" + std::to_string(i) + "/temp1_input";
        std::ifstream file(path);
    
        if (file.is_open()) 
        {
            long temp;
        
            if (file >> temp) 
            {
                return temp / 1000.0;
            }
        }
    }

    // Fallback: thermal_zone
    std::ifstream file("/sys/class/thermal/thermal_zone0/temp");
    if (file.is_open()) 
    {
        long temp;
        if (file >> temp) return temp / 1000.0;
    }
    
    return std::nullopt;
}

// GPU Temperature (°C) - GTX 1650 via nvidia-smi
std::optional<double> getGpuTemp() 
{
    FILE* pipe = popen("nvidia-smi --query-gpu=temperature.gpu --format=csv,noheader,nounits 2>/dev/null", "r");

    if (!pipe) return std::nullopt;

    char buffer[16];
    
    if (fgets(buffer, sizeof(buffer), pipe)) 
    {
        pclose(pipe);
        return std::stod(buffer);
    }
    
    pclose(pipe);
    
    return std::nullopt;
}

// CPU Usage (%) - Calculado com delta
double getCpuUsage() 
{
    static unsigned long long prev_idle = 0, prev_total = 0;

    std::ifstream file("/proc/stat");
    std::string line;
    std::getline(file, line);

    unsigned long long user, nice, system, idle, iowait, irq, softirq, steal;
    sscanf(line.c_str(), "cpu %llu %llu %llu %llu %llu %llu %llu %llu",
           &user, &nice, &system, &idle, &iowait, &irq, &softirq, &steal);

    unsigned long long total = user + nice + system + idle + iowait + irq + softirq + steal;
    unsigned long long idle_time = idle + iowait;

    // Primeira leitura
    if (prev_total == 0) 
    {
        prev_idle = idle_time;
        prev_total = total;
        return 0.0;
    }

    unsigned long long delta_idle = idle_time - prev_idle;
    unsigned long long delta_total = total - prev_total;

    prev_idle = idle_time;
    prev_total = total;

    if (delta_total == 0) return 0.0;

    return 100.0 * (delta_total - delta_idle) / delta_total;
}

// GPU Usage (%) - GTX 1650
std::optional<double> getGpuUsage() 
{
    FILE* pipe = popen("nvidia-smi --query-gpu=utilization.gpu --format=csv,noheader,nounits 2>/dev/null", "r");
    if (!pipe) return std::nullopt;

    char buffer[16];
    if (fgets(buffer, sizeof(buffer), pipe)) 
    {
        pclose(pipe);
        return std::stod(buffer);
    }
    
    pclose(pipe);
    return std::nullopt;
}

// RAM (GB) - Retorna used GB
std::optional<double> getRamUsedGB() 
{
    std::ifstream file("/proc/meminfo");
    std::string line;
    long mem_total = 0, mem_available = 0;

    while (std::getline(file, line)) 
    {
        if (line.find("MemTotal:") == 0) 
        {
            sscanf(line.c_str(), "MemTotal: %ld kB", &mem_total);
        } 
        else if (line.find("MemAvailable:") == 0) 
        {
            sscanf(line.c_str(), "MemAvailable: %ld kB", &mem_available);
        }
    }

    if (mem_total == 0) return std::nullopt;

    double used_kb = mem_total - mem_available;

    return used_kb / (1024.0 * 1024.0);  // para GB
}

// SSD Temperature (°C) - NVMe
std::optional<double> getSsdTemp() 
{
    for (int i = 0; i < 15; ++i) 
    {
        std::string path = "/sys/class/hwmon/hwmon" + std::to_string(i) + "/temp1_input";
        std::ifstream file(path);
        
        if (file.is_open()) 
        {
            std::string name_path = "/sys/class/hwmon/hwmon" + std::to_string(i) + "/name";
            std::ifstream name_file(name_path);
            std::string name;
        
            if (name_file >> name && (name.find("nvme") != std::string::npos)) 
            {
                long temp;
            
                if (file >> temp) 
                {
                    return temp / 1000.0;
                }
            }
        }
    }
    return std::nullopt;
}



#include "core/SystemMonitor.hpp"

int main() 
{
    SystemMonitor monitor;

    monitor.StartMonitoring();  

    return 0;
}