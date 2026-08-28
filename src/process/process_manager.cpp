#include "process_manager.h"
#include <algorithm>

ProcessManager::ProcessManager() : nextPid(1) {}

process* ProcessManager::createProcess(int arrival, int burst, int priority, int parent) {
    while (processTable.contains(nextPid)) {
        nextPid++;
    }
    return createProcessWithPid(nextPid, arrival, burst, priority, parent);
}

process* ProcessManager::createProcessWithPid(int pid, int arrival, int burst, int priority, int parent) {
    if (processTable.contains(pid)) {
        return nullptr;
    }

    process newProcess(pid, arrival, burst, priority, parent);
    newProcess.setState(Process_State::NEW);

    if (!processTable.addProcess(newProcess)) {
        return nullptr;
    }

    if (pid >= nextPid) {
        nextPid = pid + 1;
    }

    return processTable.getProcess(pid);
}

bool ProcessManager::terminateProcess(int pid) {
    process* p = processTable.getProcess(pid);
    if (p == nullptr) {
        return false;
    }
    p->setState(Process_State::TERMINATED);
    return true;
}

bool ProcessManager::removeProcess(int pid) {
    return processTable.removeProcess(pid);
}

bool ProcessManager::setProcessState(int pid, Process_State newState) {
    process* p = processTable.getProcess(pid);
    if (p == nullptr) {
        return false;
    }
    p->setState(newState);
    return true;
}

bool ProcessManager::blockProcess(int pid) {
    process* p = processTable.getProcess(pid);
    if (p == nullptr) {
        return false;
    }
    p->setState(Process_State::WAITING);
    return true;
}

bool ProcessManager::unblockProcess(int pid) {
    process* p = processTable.getProcess(pid);
    if (p == nullptr) {
        return false;
    }
    if (p->getState() == Process_State::WAITING) {
        p->setState(Process_State::READY);
        return true;
    }
    return false;
}

process* ProcessManager::getProcess(int pid) {
    return processTable.getProcess(pid);
}

const process* ProcessManager::getProcess(int pid) const {
    return processTable.getProcess(pid);
}

bool ProcessManager::containsProcess(int pid) const {
    return processTable.contains(pid);
}

int ProcessManager::getProcessCount() const {
    return processTable.size();
}

std::vector<process> ProcessManager::getProcessList() const {
    return processTable.getProcessList();
}

std::vector<int> ProcessManager::getChildren(int parentPid) const {
    std::vector<int> children;
    for (const auto& proc : processTable.getProcessList()) {
        if (proc.getParentPid() == parentPid) {
            children.push_back(proc.getPid());
        }
    }
    return children;
}

ProcessTable& ProcessManager::getProcessTable() {
    return processTable;
}

const ProcessTable& ProcessManager::getProcessTable() const {
    return processTable;
}

void ProcessManager::clear() {
    processTable.clear();
    nextPid = 1;
}