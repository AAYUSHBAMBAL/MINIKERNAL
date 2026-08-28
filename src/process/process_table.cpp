#include "process_table.h"
#include <algorithm>

bool ProcessTable::addProcess(const process& p) {
    int pid = p.getPid();
    if (processes.find(pid) != processes.end()) {
        return false;
    }
    processes.emplace(pid, p);
    return true;
}

bool ProcessTable::removeProcess(int pid) {
    auto it = processes.find(pid);
    if (it == processes.end()) {
        return false;
    }
    processes.erase(it);
    return true;
}

process* ProcessTable::getProcess(int pid) {
    auto it = processes.find(pid);
    if (it != processes.end()) {
        return &it->second;
    }
    return nullptr;
}

const process* ProcessTable::getProcess(int pid) const {
    auto it = processes.find(pid);
    if (it != processes.end()) {
        return &it->second;
    }
    return nullptr;
}

bool ProcessTable::contains(int pid) const {
    return processes.find(pid) != processes.end();
}

int ProcessTable::size() const {
    return static_cast<int>(processes.size());
}

void ProcessTable::clear() {
    processes.clear();
}

const std::unordered_map<int, process>& ProcessTable::getAllProcesses() const {
    return processes;
}

std::vector<process> ProcessTable::getProcessList() const {
    std::vector<process> list;
    list.reserve(processes.size());
    for (const auto& pair : processes) {
        list.push_back(pair.second);
    }
    std::sort(list.begin(), list.end(), [](const process& a, const process& b) {
        return a.getPid() < b.getPid();
    });
    return list;
}