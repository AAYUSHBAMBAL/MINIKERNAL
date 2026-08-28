#ifndef PROCESS_MANAGER_H
#define PROCESS_MANAGER_H

#include <vector>
#include "process.h"
#include "process_table.h"

class ProcessManager {
private:
    ProcessTable processTable;
    int nextPid;

public:
    ProcessManager();

    // Process creation
    process* createProcess(int arrival, int burst, int priority = 0, int parent = 0);
    process* createProcessWithPid(int pid, int arrival, int burst, int priority = 0, int parent = 0);

    // Process termination and removal
    bool terminateProcess(int pid);
    bool removeProcess(int pid);

    // Process state transitions
    bool setProcessState(int pid, Process_State newState);
    bool blockProcess(int pid);
    bool unblockProcess(int pid);

    // Process lookup & info
    process* getProcess(int pid);
    const process* getProcess(int pid) const;
    bool containsProcess(int pid) const;
    int getProcessCount() const;
    std::vector<process> getProcessList() const;
    std::vector<int> getChildren(int parentPid) const;

    // Process table access
    ProcessTable& getProcessTable();
    const ProcessTable& getProcessTable() const;

    // Reset
    void clear();
};

#endif
