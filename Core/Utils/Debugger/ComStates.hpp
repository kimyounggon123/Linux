#ifndef COMSTATES_H
#define COMSTATES_H


#include <string>
#include <cstring>
#include <fstream>
#include <sstream>

struct CPUState
{
    unsigned long long total;
    unsigned long long idle;
    CPUState();
    CPUState(const CPUState& other);
    CPUState& operator=(const CPUState& other);
};
class CPUManager
{

    CPUState prev;
    CPUState curr;
public:
    CPUManager();
    ~CPUManager();
    
    void RecordCPUState();
    double GetCPUUsage();
};


struct MemoryState
{
    size_t virtualMemory;
    size_t residentMemory;
    size_t peakResidentMemory;
    MemoryState();
    MemoryState(const MemoryState& other);
    MemoryState& operator=(const MemoryState& other);
};

class MemoryManager
{
    MemoryState memoryState;
public:

    MemoryManager();
    ~MemoryManager();

    void RecordMemory();
    MemoryState GetState() const; 
};

double ChangeKBToMB(size_t kbState); 

#endif
