#ifndef PROCESS_TABLE_H
#define PROCESS_TABLE_H

#include <unordered_map>
#include <vector>
#include "process.h"

class ProcessTable {
private:
    std::unordered_map<int, process> processes;

public:
    ProcessTable() = default;

    bool addProcess(const process& p);
    bool removeProcess(int pid);
    process* getProcess(int pid);
    const process* getProcess(int pid) const;
    bool contains(int pid) const;
    int size() const;
    void clear();

    const std::unordered_map<int, process>& getAllProcesses() const;
    std::vector<process> getProcessList() const;
};

#endif
