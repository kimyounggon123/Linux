#include "ComStates.hpp"
CPUState::CPUState(): total(0), idle(0){}
CPUState::CPUState(const CPUState& other): total(other.total), idle(other.idle) {}
CPUState& CPUState::operator=(const CPUState& other)
{
    total = other.total; idle = other.idle;
    return *this;
}

CPUManager::CPUManager() {}
CPUManager::~CPUManager() {}
    
void CPUManager::RecordCPUState()
{
    prev = curr;

    std::ifstream file("/proc/stat"); // 전체 cpu 사용률
    //std::ifstream file("/proc/self/stat"); // 해당 프로세스의 cpu 사용률
    if (!file.is_open()) return;
    std::string label;

    unsigned long long user, nice, system;
    unsigned long long idle, iowait, irq, softirq, steal;

    file >> label
         >> user >> nice >> system
         >> idle >> iowait >> irq
         >> softirq >> steal;

    curr.total = user + nice + system + idle + iowait + irq + softirq + steal;
    curr.idle = idle + iowait;   
}
double CPUManager::GetCPUUsage()
{
    unsigned long long totalDiff = curr.total - prev.total;
    unsigned long long idleDiff = curr.idle - prev.idle;

    double cpuUsage = 0.0;
    if (totalDiff > 0) cpuUsage = 100.0 * (totalDiff - idleDiff) / totalDiff;

    return cpuUsage;
}



MemoryState::MemoryState(): virtualMemory(0), residentMemory(0), peakResidentMemory(0) {}
MemoryState::MemoryState(const MemoryState& other): virtualMemory(other.virtualMemory), residentMemory(other.residentMemory), peakResidentMemory(other.peakResidentMemory) {}
MemoryState& MemoryState::operator=(const MemoryState& other)
{
    virtualMemory = other.virtualMemory; residentMemory = other.residentMemory; peakResidentMemory = other.peakResidentMemory;
    return *this;
}
MemoryManager::MemoryManager() {}
MemoryManager::~MemoryManager() {}

void MemoryManager::RecordMemory()
{
    // std::ifstream file("/proc/status");  
    std::ifstream file("/proc/self/status"); // 해당 프로세스의 cpu 사용률    
    if (!file.is_open()) return;
    std::string line;

    std::string key;
    size_t value;
    std::string unit;
    while (std::getline(file, line))
    {
        std::istringstream iss(line);

        if (!(iss >> key >> value >> unit)) continue;

        if (key == "VmSize:") memoryState.virtualMemory = value;
        else if (key == "VmRSS:") memoryState.residentMemory = value;
        else if (key == "VmHWM:") memoryState.peakResidentMemory = value;
    }
}
MemoryState MemoryManager::GetState() const {return memoryState;}

double ChangeKBToMB(size_t kbState) { return kbState / 1024.0; }