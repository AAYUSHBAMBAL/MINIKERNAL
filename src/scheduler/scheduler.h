#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <iostream>
#include <vector>
#include "Ready_queue.h"
#include "../process/process.h"

struct scheduleResult {
    int pid;
    int starttime;
    int endtime;
};

class scheduler {
private:
    // All processes added to the scheduler
    std::vector<process> processes;

    // Ready queue for scheduling
    Ready_queue rqueue;

    // Current CPU time clock
    int time;

    // Execution results tracking
    std::vector<scheduleResult> results;

public:
    scheduler();

    void addprocess(const process& p);
    void runFCFS();
    void reset();

    int get_current_time() const;
    const std::vector<process>& getProcesses() const;
    const std::vector<scheduleResult>& getResults() const;
    bool isEmpty() const;
    int size() const;
};

#endif
